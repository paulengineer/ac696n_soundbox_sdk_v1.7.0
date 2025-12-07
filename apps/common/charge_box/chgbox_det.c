#include "gpio.h"
#include "asm/adc_api.h"
#include "asm/charge.h"
#include "asm/efuse.h"
#include "asm/power/p33.h"
#include "system/event.h"
#include "app_config.h"
#include "chgbox_det.h"
#include "chgbox_box.h"
#include "chgbox_ctrl.h"
#include "system/timer.h"
#include "chargeIc_manage.h"

#if(TCFG_CHARGE_BOX_ENABLE)

#define LOG_TAG_CONST       APP_CHGBOX
#define LOG_TAG             "[IC_SELF]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

#define LOW_LEVEL     0
#define HIGHT_LEVEL   1
#define DETECT_PERIOD   20//Ms

//USB online and offline detection time configuration
#define USB_DET_ONLINE_LEVEL    (HIGHT_LEVEL)//High level means online
#define USB_DET_OFFLINE_TIME    (500/DETECT_PERIOD)
#define USB_DET_ONLINE_TIME     (200/DETECT_PERIOD)

//Hall switch detection time configuration
#define HALL_DET_OPEN_LEVEL     (HIGHT_LEVEL)//High level indicates opening the cover
#define HALL_DET_OPEN_TIME      (100/DETECT_PERIOD)
#define HALL_DET_CLOSE_TIME     (300/DETECT_PERIOD)

//Boost detection voltage and time configuration
#define LDO_SUCC_VOLTAGE        (4300)
#define LDO_DET_ON_TIME         (60/DETECT_PERIOD)
#define LDO_DET_OFF_TIME        (60/DETECT_PERIOD)

//Full power detection time
#define CHARGE_FULL_LEVEL       (HIGHT_LEVEL)//High level means full
#define STAT_FULL_POWER_TIME    (1000/DETECT_PERIOD)

//Limit the charging current of headphones
#define CURRENT_DETECT_PERIOD   (1000)
#define CHARGE_CURRENT_LIMIT    (200)//M a
#define CHARGE_CURRENT_RES      (500)//500m oh

//Charging temperature limit
#define CHARGE_TEMP_DETECT_PERIOD   (10000)//Temperature detection cycle
#define CHARGE_TEMP_ABNORMAL_LOW    (330)//Abnormally low temperature value of 33k
#define CHARGE_TEMP_NORMAL_LOW      (250)//The normal low value of temperature is 25k
#define CHARGE_TEMP_NORMAL_HIGH      (53)//The normal low value of temperature is 5.3k
#define CHARGE_TEMP_ABNORMAL_HIGH    (43)//Temperature anomaly low value 4.3k
#define CHARGE_TEMP_AVG_COUNTS       (10)//Take the average of 10 times

//Charging compartment is under voltage, no power on voltage
#define POWER_ON_SHUTDOWN_VOLT  (2800)

//Battery voltage detection, entry and exit low battery detection voltage and time configuration
#define POWER_DETECT_PERIOD     (10000)
#define LOWPOWER_ENTER_VOLTAGE  (3300)
#define LOWPOWER_EXIT_VOLTAGE   (3320)
#define BAT_AVE_COUNTS          (10) //Detect n times
#define BAT_CUT_COUNTS          (2)  //Calculate the average after removing n numbers from the beginning and the end.
static u16 battery_value_tab[BAT_AVE_COUNTS];
static volatile u16 cur_bat_volt = 0;//Current battery level of the charging box
static volatile u8 battery_detect_skip = 0;//The voltage is unstable during USB plugging and unplugging, and the voltage is not collected.
static volatile u8 detect_init_ok;
static u16 cur_ear_curr, ear_static_current;//Headphone side charging current detection static value

extern void delay_2ms(int cnt);
extern u8 get_cur_total_ad_ch(void);
extern void clr_wdt(void);

/*------------------------------------------------------------------------------------*/
/**@brief battery power detection
   @param None
   @return None
   @note is used to detect battery power and make low-battery judgments, etc.
*/
/*------------------------------------------------------------------------------------*/
static int power_det_timer;
static void power_detect_func(void *priv)
{
    static u8 bat_cnt = 0;
    u16 ad_min, bat_volt_tmp;
    u8 i, j, k, low_flag;

    if (battery_detect_skip) {
        usr_timer_del(power_det_timer);
        power_det_timer = 0;
        bat_cnt = 0;
        return;
    }

    battery_value_tab[bat_cnt++] = adc_get_voltage(TCFG_BAT_DET_AD_CH) * 4; //Pay attention to the circuit voltage division

    if (bat_cnt == BAT_AVE_COUNTS) { //Sorting after N tests
        for (i = 1; i < BAT_AVE_COUNTS; i++) {
            for (j = i; j > 0; j--) {
                if (battery_value_tab[j] < battery_value_tab[j - 1]) {
                    ad_min = battery_value_tab[j];
                    battery_value_tab[j] = battery_value_tab[j - 1];
                    battery_value_tab[j - 1] = ad_min;
                }
            }
        }
        bat_volt_tmp = 0;
        for (k = BAT_CUT_COUNTS; k < (BAT_AVE_COUNTS - BAT_CUT_COUNTS); k++) {
            bat_volt_tmp = battery_value_tab[k] + bat_volt_tmp;
        }
        bat_volt_tmp = (bat_volt_tmp / (BAT_AVE_COUNTS - (BAT_CUT_COUNTS * 2))); //mean
        //Update the battery level. It can only be increased when the USB is online. It can only be decreased when the USB is not online.
        if (sys_info.status[USB_DET] == STATUS_ONLINE) {
            if (bat_volt_tmp > cur_bat_volt) {
                cur_bat_volt = bat_volt_tmp;
            }
        } else {
            if (bat_volt_tmp < cur_bat_volt) {
                cur_bat_volt = bat_volt_tmp;
            }
        }

        low_flag = adc_check_vbat_lowpower();

        log_info("vbat power: %dmV\n", cur_bat_volt);

        //Low battery and exit low battery detection
        if (sys_info.lowpower_flag) {
            if ((cur_bat_volt > LOWPOWER_EXIT_VOLTAGE) && (low_flag == 0)) {
                sys_info.lowpower_flag = 0;
                app_chargebox_event_to_user(CHGBOX_EVENT_EXIT_LOWPOWER);
                log_info("Exit cbox lowpower\n");
            }
        } else {
            if (cur_bat_volt <= LOWPOWER_ENTER_VOLTAGE || low_flag) {
                sys_info.lowpower_flag = 1;
                app_chargebox_event_to_user(CHGBOX_EVENT_ENTER_LOWPOWER);
                log_info("Enter cbox lowpower\n");
            }
        }
        usr_timer_del(power_det_timer);
        power_det_timer = 0;
        bat_cnt = 0;//Clear to 0 and perform next statistics
    }
}

static void power_detect_start(void *priv)
{
    if (!power_det_timer) {
        adc_check_vbat_lowpower();
        power_det_timer = usr_timer_add(NULL, power_detect_func, DETECT_PERIOD, 1);
    }
}

static void power_detect_init(void)
{
    sys_timer_add(NULL, power_detect_start, POWER_DETECT_PERIOD);
    power_det_timer = usr_timer_add(NULL, power_detect_func, DETECT_PERIOD, 1);
}

/*------------------------------------------------------------------------------------*/
/**@brief usb online and offline detection
   @param None
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
static int usb_det_timer;
static void usb_detect_func(void *priv)
{
    static u16 usb_in_det_cnt = 0;
    static u16 usb_out_det_cnt = 0;
#if TCFG_CHARGE_MOUDLE_OUTSIDE
    extern void usb_det_wakeup_set_edge(u8 edge);
    u8 io_level = gpio_read(TCFG_USB_ONLE_DET_IO);
#else
    u8 io_level = get_lvcmp_det();
#endif

    battery_detect_skip = 1;
    sys_info.life_cnt = 0;//When the status changes, clear the sleep timer
    if (((USB_DET_ONLINE_LEVEL == LOW_LEVEL) && (!io_level)) || ((USB_DET_ONLINE_LEVEL == HIGHT_LEVEL) && io_level)) {//insert
        usb_in_det_cnt++;
        if (usb_in_det_cnt >= USB_DET_ONLINE_TIME) {
            usr_timer_del(usb_det_timer);
            usb_det_timer = 0;
            usb_in_det_cnt = 0;
            usb_out_det_cnt = 0;
            battery_detect_skip = 0;
            if (sys_info.status[USB_DET] == STATUS_OFFLINE) {
                sys_info.status[USB_DET] = STATUS_ONLINE;
                app_chargebox_event_to_user(CHGBOX_EVENT_USB_IN);
                log_info("usb online!");
#if (TCFG_CHARGE_MOUDLE_OUTSIDE)
                usb_det_wakeup_set_edge(io_level);
#else
                LVCMP_EDGE_SEL(1);	//Detect the situation where ldoin voltage is lower than vbat (the charging compartment will shut down after the battery is fully charged, and the voltage will drop at this time)
#endif
            }
        }
    } else {//pull out
        usb_out_det_cnt++;
        if (usb_out_det_cnt >= USB_DET_OFFLINE_TIME) {
            usr_timer_del(usb_det_timer);
            usb_det_timer = 0;
            usb_in_det_cnt = 0;
            usb_out_det_cnt = 0;
            battery_detect_skip = 0;
            if (sys_info.status[USB_DET] == STATUS_ONLINE) {
                sys_info.localfull = 0; ///Full flag cleared to 0
                sys_info.status[USB_DET] = STATUS_OFFLINE;
                app_chargebox_event_to_user(CHGBOX_EVENT_USB_OUT);
                log_info("usb offline!");
#if (TCFG_CHARGE_MOUDLE_OUTSIDE)
                usb_det_wakeup_set_edge(io_level);
#else
                LVCMP_EDGE_SEL(0);//Retest the insertion after unplugging
#endif
            }
        }
    }
}

void usb_wakeup_deal(void)
{
    if (detect_init_ok && (!usb_det_timer)) {
        usb_det_timer = usr_timer_add(NULL, usb_detect_func, DETECT_PERIOD, 1);
    }
}

static void usb_detect_init(void)
{
    usb_det_timer = usr_timer_add(NULL, usb_detect_func, DETECT_PERIOD, 1);
}

/*------------------------------------------------------------------------------------*/
/**@brief Hall sensor cover opening and closing detection
   @param None
   @return None
   @note Handles sensor online and offline, sets status, and sends related events
*/
/*------------------------------------------------------------------------------------*/
static int hall_det_timer;
extern void hall_det_wakeup_set_edge(u8 edge);
static void hall_detect_func(void *priv)
{
    static u16 hall_open_det_cnt = 0;
    static u16 hall_close_det_cnt = 0;
    u8 io_level = gpio_read(TCFG_HALL_PORT);

    sys_info.life_cnt = 0;

    if (((HALL_DET_OPEN_LEVEL == LOW_LEVEL) && (!io_level)) || ((HALL_DET_OPEN_LEVEL == HIGHT_LEVEL) && io_level)) {
        hall_open_det_cnt++;
        if (hall_open_det_cnt >= HALL_DET_OPEN_TIME) {
            usr_timer_del(hall_det_timer);
            hall_det_timer = 0;
            hall_open_det_cnt = 0;
            hall_close_det_cnt = 0;
            if (sys_info.status[LID_DET] == STATUS_OFFLINE) {
                sys_info.status[LID_DET] = STATUS_ONLINE;
                app_chargebox_event_to_user(CHGBOX_EVENT_OPEN_LID);
                hall_det_wakeup_set_edge(io_level);
                log_info("hall open!\n");
            }
        }
    } else {
        hall_close_det_cnt++;
        if (hall_close_det_cnt >= HALL_DET_CLOSE_TIME) {
            usr_timer_del(hall_det_timer);
            hall_det_timer = 0;
            hall_open_det_cnt = 0;
            hall_close_det_cnt = 0;
            if (sys_info.status[LID_DET] == STATUS_ONLINE) {
                sys_info.status[LID_DET] = STATUS_OFFLINE;
                app_chargebox_event_to_user(CHGBOX_EVENT_CLOSE_LID);
                hall_det_wakeup_set_edge(io_level);
                log_info("hall close!\n");
            }
        }
    }
}

void hall_wakeup_deal(void)
{
    if (detect_init_ok && (!hall_det_timer)) {
        hall_det_timer = usr_timer_add(NULL, hall_detect_func, DETECT_PERIOD, 1);
    }
}

static void hall_detect_init(void)
{
    hall_det_timer = usr_timer_add(NULL, hall_detect_func, DETECT_PERIOD, 1);
}

#if TCFG_LDO_DET_ENABLE
/*------------------------------------------------------------------------------------*/
/**@brief LDO boost successful detection
   @param None
   @return None
   @note Used to detect whether ldo boost is normal
*/
/*------------------------------------------------------------------------------------*/
static int ldo_det_timer;
static void ldo_detect_func(void *priv)
{
    static u16 ldo_on_detect_cnt = 0;
    static u16 ldo_off_detect_cnt = 0;
    u32 ldo_voltage = adc_get_voltage(TCFG_CHG_LDO_DET_AD_CH) * 23 / 13;
    if (ldo_voltage >= LDO_SUCC_VOLTAGE) {
        ldo_on_detect_cnt++;
        if (ldo_on_detect_cnt >= LDO_DET_ON_TIME) {
            usr_timer_del(ldo_det_timer);
            ldo_det_timer = 0;
            ldo_on_detect_cnt = 0;
            ldo_off_detect_cnt = 0;
            if (sys_info.status[LDO_DET] == STATUS_OFFLINE) {
                sys_info.status[LDO_DET] = STATUS_ONLINE;
                log_info("LDO ON\n");
            }
        }
    } else {
        if (ldo_voltage < LDO_SUCC_VOLTAGE) { //Pay attention to partial pressure
            ldo_off_detect_cnt++;
            if (ldo_off_detect_cnt >= LDO_DET_OFF_TIME) {
                usr_timer_del(ldo_det_timer);
                ldo_det_timer = 0;
                ldo_on_detect_cnt = 0;
                ldo_off_detect_cnt = 0;
                if (sys_info.status[LDO_DET] == STATUS_ONLINE) {
                    sys_info.status[LDO_DET] = STATUS_OFFLINE;
                    log_info("LDO OFF\n");
                }
            }
        }
    }
}

//Called when providing boost enable and shutdown
void ldo_wakeup_deal(void *priv)
{
    if (detect_init_ok && (!ldo_det_timer)) {
        ldo_det_timer = usr_timer_add(NULL, ldo_detect_func, DETECT_PERIOD, 1);
    }
}

static void ldo_detect_init(void)
{
    sys_timer_add(NULL, ldo_wakeup_deal, 10000);//Get up and check once every 10 seconds
    ldo_det_timer = usr_timer_add(NULL, ldo_detect_func, DETECT_PERIOD, 1);
}
#endif

/*------------------------------------------------------------------------------------*/
/**@brief cabin battery full detection
   @param None
   @return None
   @note is used to detect whether the battery is full
*/
/*------------------------------------------------------------------------------------*/
static int usb_charge_full_det_timer;
static void usb_charge_full_detect_func(void *priv)
{
    static u16 charge_full_det_cnt = 0;
    u8 io_level = 0;

    if (chargebox_get_charge_en() == 0) {
        goto __detect_del;
    }

    if ((sys_info.status[USB_DET] == STATUS_OFFLINE) || sys_info.localfull) {
        goto __detect_del;
    }

#if TCFG_CHARGE_MOUDLE_OUTSIDE
    io_level = gpio_read(TCFG_CHARGE_FULL_DET_IO);
#else
    io_level = CHARGE_FULL_FLAG_GET() && LVCMP_DET_GET();
#endif
    if (((CHARGE_FULL_LEVEL == LOW_LEVEL) && (!io_level)) || ((CHARGE_FULL_LEVEL == HIGHT_LEVEL) && io_level)) {
        charge_full_det_cnt++;
        if (charge_full_det_cnt > STAT_FULL_POWER_TIME) {
            sys_info.localfull = 1; ///Note that the clearing action is where the USB pull-out action is.
            app_chargebox_event_to_user(CHGBOX_EVENT_LOCAL_FULL);
            log_info("Usb charge is Full\n");
            goto __detect_del;
        }
    } else {
        charge_full_det_cnt = 0;
        goto __detect_del;
    }
    return;
__detect_del:
    usr_timer_del(usb_charge_full_det_timer);
    usb_charge_full_det_timer = 0;
    charge_full_det_cnt = 0;
#if (!TCFG_CHARGE_MOUDLE_OUTSIDE)
    if (sys_info.localfull == 0) {
        CHARGE_EDGE_DETECT_EN(1);
        CHARGE_LEVEL_DETECT_EN(1);
    }
#endif
}

void usb_charge_full_wakeup_deal(void)
{
    if (detect_init_ok && (!usb_charge_full_det_timer)) {
        usb_charge_full_det_timer = usr_timer_add(NULL, usb_charge_full_detect_func, DETECT_PERIOD, 1);
    }
}

static void usb_charge_full_detect_init(void)
{
    usb_charge_full_det_timer = usr_timer_add(NULL, usb_charge_full_detect_func, DETECT_PERIOD, 1);
}

/*------------------------------------------------------------------------------------*/
/**@brief Headphone charging current detection
   @param None
   @return None
   @note is used to detect whether the charging current for headphones is normal.
*/
/*------------------------------------------------------------------------------------*/
#if TCFG_CURRENT_LIMIT_ENABLE
static int current_det_slow_timer, current_det_fast_timer;
static void ear_current_detect_func(void *priv)
{
    static u8 current_cnt = 0;
    static u16 ear_current = 0;
    if (sys_info.current_limit) {
        goto __ear_current_end;
    }
    current_cnt++;
    ear_current += adc_get_voltage(TCFG_CURRENT_DET_AD_CH) * 1000 / CHARGE_CURRENT_RES;
    if (current_cnt < 5) {
        return;
    }
    ear_current = ear_current / current_cnt;
    if (ear_current > ear_static_current) {
        ear_current = ear_current - ear_static_current;
    } else {
        ear_current = 0;
    }
    cur_ear_curr = ear_current;
    if (ear_current > CHARGE_CURRENT_LIMIT) {
        sys_info.current_limit = 1;
        app_chargebox_event_to_user(CHGBOX_EVENT_ENTER_CURRENT_PROTECT);
        log_error("ear_current over limit: %d\n", ear_current);
    }
    log_info("ear_current: %d mA\n", ear_current);
__ear_current_end:
    current_cnt = 0;
    ear_current = 0;
    usr_timer_del(current_det_fast_timer);
    current_det_fast_timer = 0;
}

static void ear_current_detect_start(void *priv)
{
    if (sys_info.current_limit) {
        usr_timer_del(current_det_slow_timer);
        current_det_slow_timer = 0;
        return;
    }
    if (!current_det_fast_timer) {
        current_det_fast_timer = usr_timer_add(NULL, ear_current_detect_func, DETECT_PERIOD, 1);
    }
}

void ear_current_detect_enable(u8 en)
{
    cur_ear_curr = 0;
    if (en == 0) {
        if (current_det_slow_timer) {
            sys_timer_del(current_det_slow_timer);
            current_det_slow_timer = 0;
        }
        if (current_det_fast_timer) {
            usr_timer_del(current_det_fast_timer);
            current_det_fast_timer = 0;
        }
    } else {
        if (sys_info.current_limit) {
            return;
        }
        if (!current_det_slow_timer) {
            current_det_slow_timer = sys_timer_add(NULL, ear_current_detect_start, CURRENT_DETECT_PERIOD);
        }
        if (!current_det_fast_timer) {
            current_det_fast_timer = usr_timer_add(NULL, ear_current_detect_func, DETECT_PERIOD, 1);
        }
    }
}

#endif

/*------------------------------------------------------------------------------------*/
/**@brief temperature detection
   @param None
   @return None
   @note is used to detect whether the battery temperature is normal
*/
/*------------------------------------------------------------------------------------*/
#if TCFG_TEMPERATURE_ENABLE
static int temperature_timer;
static void charge_temperatue_detect(void *priv)
{
    static u8 detect_cnt = 0;
    static u32 adc_totle = 0;
    u32 adc_avg, ntc_res;
    adc_totle += adc_get_value(TCFG_CHARGE_TEMP_AD_CH);
    detect_cnt++;
    if (detect_cnt >= CHARGE_TEMP_AVG_COUNTS) {
        adc_avg = adc_totle / detect_cnt;
        ntc_res = TCFG_RES_UP * adc_avg / (1024 - adc_avg);
        if (adc_avg > 0x3e0) {
            detect_cnt = 0;
            adc_totle = 0;
            usr_timer_del(temperature_timer);
            temperature_timer = 0;
            return;
        }
        log_info("ntc_ad: %x, ntc_res: %d\n", adc_avg,  ntc_res);
        if (sys_info.temperature_limit == 0) {
            if ((ntc_res > CHARGE_TEMP_ABNORMAL_LOW) || (ntc_res < CHARGE_TEMP_ABNORMAL_HIGH)) {
                sys_info.temperature_limit = 1;
                app_chargebox_event_to_user(CHGBOX_EVENT_ENTER_TEMP_PROTECT);
            }
        } else {
            if ((ntc_res > CHARGE_TEMP_NORMAL_HIGH) && (ntc_res < CHARGE_TEMP_NORMAL_LOW)) {
                sys_info.temperature_limit = 0;
                app_chargebox_event_to_user(CHGBOX_EVENT_EXIT_TEMP_PROTECT);
            }
        }
        usr_timer_del(temperature_timer);
        temperature_timer = 0;
        detect_cnt = 0;
        adc_totle = 0;
    }
}

static void charge_temperatue_detect_start(void *priv)
{
    if (!temperature_timer) {
        temperature_timer = usr_timer_add(NULL, charge_temperatue_detect, DETECT_PERIOD, 1);//10ms
    }
}

static void charge_temperatue_detect_init(void)
{
    sys_timer_add(NULL, charge_temperatue_detect_start, CHARGE_TEMP_DETECT_PERIOD);
    temperature_timer = usr_timer_add(NULL, charge_temperatue_detect, DETECT_PERIOD, 1);//20ms
}
#endif

/*------------------------------------------------------------------------------------*/
/**@brief Get the battery power of the current warehouse
   @param None
   @return power
   @note
*/
/*------------------------------------------------------------------------------------*/
u16 get_vbat_voltage(void)
{
    if (cur_bat_volt > 4200) {
        return 4200;
    } else {
        return cur_bat_volt;
    }
}


/*------------------------------------------------------------------------------------*/
/**@brief Get the current charging current for charging the headset
   @param None
   @return current mA
   @note
*/
/*------------------------------------------------------------------------------------*/
u16 get_ear_current(void)
{
    return cur_ear_curr;
}


/*------------------------------------------------------------------------------------*/
/**@brief Charging cabin detection initialization
   @param None
   @return None
   @note Initialization battery power detection, 5v boost, boost detection, USB online detection, full power detection
             IO initialization. Check whether the USB is online and the initial battery level
*/
/*------------------------------------------------------------------------------------*/
void chargebox_det_init(void)
{
    //IO init
    u16 status_init_cnt = 0;
    u16 shut_down_cnt = 0;
    u16 i = 0;
    u8 io_level;
    u16 val;
    u32 volt_sum = 0;
    u32 ntc_sum = 0;
    u32 curr_sum = 0;
    u8 total_ad_ch = 0;

    sys_info.localfull = 0;
    sys_info.temperature_limit = 0;
    sys_info.status[USB_DET] = STATUS_OFFLINE;
    sys_info.status[LID_DET] = STATUS_OFFLINE;

    //Battery power detection initialization
#if (TCFG_BAT_DET_AD_CH != AD_CH_VBAT)
    gpio_set_die(TCFG_BAT_DET_IO, 0);
    gpio_set_direction(TCFG_BAT_DET_IO, 1);
    gpio_set_pull_down(TCFG_BAT_DET_IO, 0);
    gpio_set_pull_up(TCFG_BAT_DET_IO, 0);
    adc_add_sample_ch(TCFG_BAT_DET_AD_CH);
    adc_set_sample_freq(AD_CH_LDOREF, 2);
#else
    adc_set_sample_freq(AD_CH_VBAT, 2);
    adc_set_sample_freq(AD_CH_LDOREF, 2);
#endif

    //Headphone charging current detection initialization
#if TCFG_CURRENT_LIMIT_ENABLE
    gpio_set_die(TCFG_CURRENT_DET_IO, 0);
    gpio_set_direction(TCFG_CURRENT_DET_IO, 1);
    gpio_set_pull_down(TCFG_CURRENT_DET_IO, 0);
    gpio_set_pull_up(TCFG_CURRENT_DET_IO, 0);
    adc_add_sample_ch(TCFG_CURRENT_DET_AD_CH);
#endif

    //Temperature detection initialization
#if TCFG_TEMPERATURE_ENABLE
    gpio_set_pull_down(TCFG_CHARGE_TEMP_IO, 0);
    gpio_set_pull_up(TCFG_CHARGE_TEMP_IO, !TCFG_CHARGE_EXTERN_UP_ENABLE);
    gpio_direction_input(TCFG_CHARGE_TEMP_IO);
    gpio_set_die(TCFG_CHARGE_TEMP_IO, 0);
    adc_add_sample_ch(TCFG_CHARGE_TEMP_AD_CH);
#endif

    //Hall opening and closing cover detection initialization
    gpio_set_direction(TCFG_HALL_PORT, 1);
    gpio_set_die(TCFG_HALL_PORT, 1);
    gpio_set_pull_down(TCFG_HALL_PORT, 0);
    gpio_set_pull_up(TCFG_HALL_PORT, 0);

#if TCFG_LDO_DET_ENABLE
    //5v boost detection initialization
    gpio_set_die(TCFG_CHG_LDO_DET_IO, 0);
    gpio_set_direction(TCFG_CHG_LDO_DET_IO, 1);
    gpio_set_pull_down(TCFG_CHG_LDO_DET_IO, 0);
    gpio_set_pull_up(TCFG_CHG_LDO_DET_IO, 0);
    adc_add_sample_ch(TCFG_CHG_LDO_DET_AD_CH);
#endif

    //Usb online detection io initialization
#if TCFG_CHARGE_MOUDLE_OUTSIDE
    gpio_set_direction(TCFG_USB_ONLE_DET_IO, 1);
    gpio_set_die(TCFG_USB_ONLE_DET_IO, 1);
    gpio_set_pull_down(TCFG_USB_ONLE_DET_IO, 0);
    gpio_set_pull_up(TCFG_USB_ONLE_DET_IO, 0);

    //Full power detection io initialization
    gpio_set_direction(TCFG_CHARGE_FULL_DET_IO, 1);
    gpio_set_die(TCFG_CHARGE_FULL_DET_IO, 1);
    gpio_set_pull_down(TCFG_CHARGE_FULL_DET_IO, 0);
    gpio_set_pull_up(TCFG_CHARGE_FULL_DET_IO, 1);
#endif

    total_ad_ch = get_cur_total_ad_ch();//Ad total number of channels
    sys_info.init_ok = 1;

    //Check whether the hall is open or not
    status_init_cnt = 0;
    for (i = 0; i < 20; i++) {
        io_level = gpio_read(TCFG_HALL_PORT);
        if (((HALL_DET_OPEN_LEVEL == LOW_LEVEL) && (!io_level)) || ((HALL_DET_OPEN_LEVEL == HIGHT_LEVEL) && io_level)) {
            sys_info.status[LID_DET] = STATUS_ONLINE;
        } else {
            sys_info.status[LID_DET] = STATUS_OFFLINE;
            break;
        }
    }
    hall_det_wakeup_set_edge(io_level);

    //Check if USB is online
    status_init_cnt = 0;
    for (i = 0; i < 20; i++) {
#if TCFG_CHARGE_MOUDLE_OUTSIDE
        io_level = gpio_read(TCFG_USB_ONLE_DET_IO);
#else
        io_level = get_lvcmp_det();
#endif
        if (((USB_DET_ONLINE_LEVEL == LOW_LEVEL) && (!io_level)) || ((USB_DET_ONLINE_LEVEL == HIGHT_LEVEL) && io_level)) {
            status_init_cnt++;
            sys_info.status[USB_DET] = STATUS_ONLINE;
        } else {
            sys_info.status[USB_DET] = STATUS_OFFLINE;
            break;
        }
    }
#if (TCFG_CHARGE_MOUDLE_OUTSIDE)
    usb_det_wakeup_set_edge(io_level);
#else
    LVCMP_EDGE_SEL(io_level);
#endif

#if TCFG_CHARGE_MOUDLE_OUTSIDE
    //Determine whether Usb is fully charged when it is online and charging is on by default
    if ((sys_info.status[USB_DET] == STATUS_ONLINE) && chargebox_get_charge_en()) {
        status_init_cnt = 0;
        for (i = 0; i < 20; i++) {
            io_level = gpio_read(TCFG_CHARGE_FULL_DET_IO);
            if (((CHARGE_FULL_LEVEL == LOW_LEVEL) && (!io_level)) || ((CHARGE_FULL_LEVEL == HIGHT_LEVEL) && io_level)) {
                status_init_cnt++;
                sys_info.localfull = 1;
            } else {
                sys_info.localfull = 0;
                break;
            }
        }
    }
#endif

    //Detect whether it is in a low battery state
    for (i = 0; i < 5; i++) {
        clr_wdt();
        delay_2ms(total_ad_ch + 2);//Wait for all channels to be collected
        val = adc_get_voltage(TCFG_BAT_DET_AD_CH) * 4; //Pay attention to the circuit voltage division
        volt_sum += val;
        log_info("Volt:%d", val);

#if TCFG_TEMPERATURE_ENABLE
        val = adc_get_value(TCFG_CHARGE_TEMP_AD_CH);
        ntc_sum += val;
#endif

#if TCFG_CURRENT_LIMIT_ENABLE
        val = adc_get_value(TCFG_CURRENT_DET_AD_CH) * 1000 / CHARGE_CURRENT_RES;
        curr_sum += val;
#endif
    }

    cur_bat_volt = volt_sum / 5; //Initial value of battery voltage
    if (cur_bat_volt < LOWPOWER_ENTER_VOLTAGE) {//Is it less than the low power voltage?
        sys_info.lowpower_flag = 1;
        //Determine whether it is less than the shutdown voltage and shut down directly
        if ((cur_bat_volt < POWER_ON_SHUTDOWN_VOLT) && (sys_info.status[USB_DET] == STATUS_OFFLINE)) {
            if (sys_info.wireless_wakeup == 0) {
                sys_info.init_ok = 0;
            }
        }
    }

#if TCFG_CURRENT_LIMIT_ENABLE
    ear_static_current = curr_sum / 5;
    log_info("ear_static_current: %d mA\n", ear_static_current);
#endif

#if TCFG_TEMPERATURE_ENABLE
    u32 ntc_res, adc_avg;
    adc_avg = ntc_sum / 5;
    if (adc_avg < 0x3e0) {
        ntc_res = TCFG_RES_UP * adc_avg / (1024 - adc_avg);
        if ((ntc_res < CHARGE_TEMP_ABNORMAL_HIGH) || (ntc_res > CHARGE_TEMP_ABNORMAL_LOW)) {
            sys_info.temperature_limit = 1;
            if (chargebox_get_charge_en()) {
                chargebox_charge_close();
            }
        }
    } else {
        log_info("mabe NTC not connect!\n");
    }
#endif

    power_detect_init();
    usb_detect_init();
    hall_detect_init();
    usb_charge_full_detect_init();
#if TCFG_LDO_DET_ENABLE
    ldo_detect_init();
#endif
#if TCFG_TEMPERATURE_ENABLE
    charge_temperatue_detect_init();
#endif

    log_info("usb status: %d\n", sys_info.status[USB_DET]);
    log_info("lid status: %d\n", sys_info.status[LID_DET]);
    log_info("ldo status: %d\n", sys_info.status[LDO_DET]);
    log_info("localfull : %d\n", sys_info.localfull);
    log_info("lowpower_flag: %d\n", sys_info.lowpower_flag);
    log_info("sys_info.init_ok: %d\n", sys_info.init_ok);
    log_info("power_on volt: %d\n", cur_bat_volt);
    log_info("temperature status: %d\n", sys_info.temperature_limit);
    detect_init_ok = 1;
}

#endif
