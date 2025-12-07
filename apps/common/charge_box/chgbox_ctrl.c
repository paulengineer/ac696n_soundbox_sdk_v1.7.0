#include "system/includes.h"
#include "app_config.h"
#include "app_task.h"
#include "chargeIc_manage.h"
#include "chgbox_ctrl.h"
#include "chgbox_box.h"
#include "chgbox_det.h"
#include "chgbox_wireless.h"
#include "key_event_deal.h"
#include "device/chargebox.h"
#include "chgbox_ui.h"
#include "chgbox_handshake.h"
#include "asm/pwm_led.h"
#include "le_smartbox_module.h"

#if(TCFG_CHARGE_BOX_ENABLE)

#define LOG_TAG_CONST       APP_CHGBOX
#define LOG_TAG             "[CHG_CTRL]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

//The time to force the headset to charge. If it is 0, no forced charging is required.
#define CHGBOX_FORCE_CHARGE_TIMES 240 //If the headset battery is not protected, it is recommended to set it for 2 minutes.

//How long does it take for Bluetooth to turn off automatically after being turned on?
#define CHGBOX_BT_AUTO_OFF_TIMES  360 //Turn off Bluetooth if no upgrade is detected in 3 minutes

//Headphone full power detection times, full power voltage
#define CHG_EAR_FULL_DET_CNT       6 //Pay attention to the calling location and then calculate the total time
#define CHG_EAR_FULL_DET_LEVEL     100 //Voltage value
#define TEMP_PROTECT_TIMEOUT       300000 //The temperature protection timeout does not restore the shutdown time

void chargebox_set_newstatus(u8 newstatus);

SYS_INFO sys_info;
EAR_INFO ear_info;
static int temp_protect_timer;
static u32 bt_auto_off_cnt;
static int auto_shutdown_timer = 0;//timer handle
extern void chgbox_enter_soft_power_off(void);
extern void usb_key_check_entry(u32 timeout);
extern u16 get_curr_channel_state();
extern OS_MUTEX power_mutex;
/*------------------------------------------------------------------------------------*/
/**@brief Automatic shutdown count
   @param None
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
static void sys_auto_shutdown_deal(void *priv)
{
#if TCFG_APP_BT_EN
    if (bt_auto_off_cnt) {
        return;
    }
#endif
    sys_info.life_cnt++;
    if (sys_info.life_cnt > TCFG_CHARGGBOX_AUTO_SHUT_DOWN_TIME) {
        log_info("charegebox enter soft poweroff\n");
        chgbox_enter_soft_power_off();
    }
}

void sys_auto_shutdown_reset(void)
{
    sys_info.life_cnt = 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief Automatic shutdown enable
   @param None
   @return None
   @note Register the automatic shutdown processing function into the timer
*/
/*------------------------------------------------------------------------------------*/
void sys_auto_shutdown_enable(void)
{
    if (!auto_shutdown_timer) {
        sys_info.life_cnt = 0;
        auto_shutdown_timer = sys_timer_add(NULL, sys_auto_shutdown_deal, 1000);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Automatic shutdown is closed
   @param None
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
void sys_auto_shutdown_disable(void)
{
    if (auto_shutdown_timer) {
        sys_timer_del(auto_shutdown_timer);
        auto_shutdown_timer = 0;
        sys_info.life_cnt = 0;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Turn off automatic boost when timeout
   @param None
   @return None
   @note If USB is online or wireless charging is online, the timeout will be extended.
*/
/*------------------------------------------------------------------------------------*/
static void chargebox_temp_protect_timeout(void *priv)
{
    temp_protect_timer = 0;
    if (sys_info.status[USB_DET] == STATUS_ONLINE || sys_info.status[WIRELESS_DET] == STATUS_ONLINE) {
        temp_protect_timer = sys_timeout_add(NULL, chargebox_temp_protect_timeout, TEMP_PROTECT_TIMEOUT);
    } else {
        chargeIc_boost_ctrl(0);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Determine whether the output is short-circuited through the IO status
   @param None
   @return 0: No message sent, 1: Short circuit/overcurrent protection triggered for the first time to send a message
   @note Called before turning on boost output
*/
/*------------------------------------------------------------------------------------*/
u8 chargebox_check_output_short(void)
{
    if (sys_info.current_limit) {
        return 0;
    }
    gpio_set_pull_up(TCFG_CHARGEBOX_L_PORT, 1);
    gpio_set_pull_up(TCFG_CHARGEBOX_R_PORT, 1);
    gpio_direction_input(TCFG_CHARGEBOX_L_PORT);
    gpio_direction_input(TCFG_CHARGEBOX_R_PORT);
    if ((gpio_read(TCFG_CHARGEBOX_L_PORT) == 0) || (gpio_read(TCFG_CHARGEBOX_R_PORT) == 0)) {
        log_error("gpio status err, mabe short, L:%d, R:%d!\n", gpio_read(TCFG_CHARGEBOX_L_PORT), gpio_read(TCFG_CHARGEBOX_R_PORT));
        sys_info.current_limit = 1;
        app_chargebox_event_to_user(CHGBOX_EVENT_ENTER_CURRENT_PROTECT);
        return 1;
    }
    return 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief Called when the protection triggered by short circuit wakes up during charging
   @param None
   @return None
   @note Called in wake-up interrupt
*/
/*------------------------------------------------------------------------------------*/
void chargebox_set_output_short(void)
{
    if (sys_info.current_limit) {
        return;
    }
    chargeIc_boost_ctrl(0);//Turn off boost
    chargeIc_pwr_ctrl(0);//Turn off charging switch
    sys_info.current_limit = 1;
    app_chargebox_event_to_user(CHGBOX_EVENT_ENTER_CURRENT_PROTECT);
}

/*------------------------------------------------------------------------------------*/
/**@brief charging cabin public message processing interface
   @param None
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
static int chargebox_common_event_handler(struct chargebox_event *e)
{
    switch (e->event) {
#if (TCFG_WIRELESS_ENABLE)
    case CHGBOX_EVENT_WL_DATA_OVER:
        wireless_data_over_run();
        break;
    case CHGBOX_EVENT_WIRELESS_ONLINE:
        log_info("WL_ONLINE_1\n");
        wireless_api_open();
        sys_auto_shutdown_reset();
        break;
    case CHGBOX_EVENT_WIRELESS_OFFLINE:
        log_info("WL_OFF_1\n");
        wireless_api_close();
        sys_auto_shutdown_reset();
        break;
#endif
#if TCFG_TEMPERATURE_ENABLE
    case CHGBOX_EVENT_ENTER_TEMP_PROTECT:
        //Turn off charging the headphones
        if (sys_info.charge) {
            chargeIc_pwr_ctrl(0);
            chargebox_api_open_port(EAR_L);
            chargebox_api_open_port(EAR_R);
            if (temp_protect_timer) {
                sys_timer_del(temp_protect_timer);
            }
            temp_protect_timer = sys_timeout_add(NULL, chargebox_temp_protect_timeout, TEMP_PROTECT_TIMEOUT);
        }
        //Turn off charging battery
        if (sys_info.status[USB_DET] == STATUS_ONLINE) {
            chargebox_charge_close();
        }
        break;
    case CHGBOX_EVENT_EXIT_TEMP_PROTECT:
        //Resume charging the headphones
        if (sys_info.charge) {
            os_mutex_pend(&power_mutex, 0);
            u8 msg_flag = chargebox_check_output_short();
            if (sys_info.current_limit) {
                chargeIc_boost_ctrl(1);
                chargebox_api_shutdown_port(EAR_L);
                chargebox_api_shutdown_port(EAR_R);
                chargeIc_pwr_ctrl(1);
            } else if (msg_flag == 0) {
                sys_info.force_charge = 0;
                sys_info.earfull  = 1;
                app_chargebox_event_to_user(CHGBOX_EVENT_EAR_FULL);//put to sleep
            }
            os_mutex_post(&power_mutex);
            if (temp_protect_timer) {
                sys_timer_del(temp_protect_timer);
                temp_protect_timer = 0;
            }
        }
        //Resume charging the battery
        if (sys_info.status[USB_DET] == STATUS_ONLINE) {
            chargebox_charge_start();
        }
        break;
#endif
    case CHGBOX_EVENT_USB_IN:
        if (sys_info.current_limit) {
            sys_info.current_limit = 0;
            app_chargebox_event_to_user(CHGBOX_EVENT_EXIT_CURRENT_PROTECT);
        }
        //Determine whether the current wireless charger is online or not. If online, it does not respond.
        if ((sys_info.status[WIRELESS_DET] == STATUS_OFFLINE) && (app_get_curr_task() != APP_PC_TASK)) {
#if TCFG_USB_KEY_UPDATE_ENABLE
            //First check whether the usb upgrade tool is inserted
            usb_key_check_entry(3);
#endif
#if TCFG_HANDSHAKE_ENABLE
            chgbox_handshake_run_app();
            chgbox_handshake_set_repeat(2);//Shake hands more often
#else
            app_chargebox_event_to_user(CHGBOX_EVENT_HANDSHAKE_OK);
#endif
        } else {
            app_chargebox_event_to_user(CHGBOX_EVENT_HANDSHAKE_OK);
        }
        break;
    case CHGBOX_EVENT_USB_OUT:
        chargebox_charge_close();
#if TCFG_HANDSHAKE_ENABLE
        chgbox_handshake_set_repeat(0);
#endif
#if TCFG_APP_PC_EN
        if (app_get_curr_task() != APP_IDLE_TASK) {
            app_task_switch_to(APP_IDLE_TASK);
        }
#endif
        break;
    case CHGBOX_EVENT_HANDSHAKE_OK:
        if ((sys_info.status[USB_DET] == STATUS_ONLINE) && (sys_info.temperature_limit == 0)) {
            chargebox_charge_start();
        }
#if TCFG_APP_PC_EN
        if (app_get_curr_task() != APP_PC_TASK) {
            app_task_switch_to(APP_PC_TASK);
        }
#endif
        break;
    }
    return true;
}

/******************************************************************************/
/*************************Processing related to lid closing charging mode*************************************/
/******************************************************************************/
static u8 ear_power_check_time;//Headphone battery detection times

/*------------------------------------------------------------------------------------*/
/**@brief Cover closing charging mode Cover closing processing
   @param None
   @return None
   @note First send the cover command to the earphones (there will be a test to detect when the earphones are online), then turn on the boost for charging.
*/
/*------------------------------------------------------------------------------------*/
static void charge_app_lid_close_deal(void)
{
    if (sys_info.lid_cnt & BIT(7)) {
        if (sys_info.lid_cnt & (~BIT(7))) {
            sys_info.lid_cnt--;
            app_chargebox_send_mag(CHGBOX_MSG_SEND_CLOSE_LID);
        } else {
            sys_info.lid_cnt = 0;
            ear_power_check_time = 0;
            u8 msg_flag = chargebox_check_output_short();
            if (sys_info.current_limit == 0) {
                sys_info.charge = 1;//After sending the box cover command, turn on the boost
                //Turn off the IO first, then turn on the switch to output 5V
                if (sys_info.temperature_limit == 0) {
                    os_mutex_pend(&power_mutex, 0);
                    chargeIc_boost_ctrl(1);
                    chargebox_api_shutdown_port(EAR_L);
                    chargebox_api_shutdown_port(EAR_R);
                    chargeIc_pwr_ctrl(1);
                    os_mutex_post(&power_mutex);
                } else {
                    //Over-temperature protection, push the lid again message
                    app_chargebox_event_to_user(CHGBOX_EVENT_ENTER_TEMP_PROTECT);
                }
                //If both earphones can be detected as being in the warehouse, it means that the earphones are both charged and do not need to be forced to charge.
                if (ear_info.online[EAR_L] && ear_info.online[EAR_R]) {
                    sys_info.force_charge = 0;
                }
            } else if (msg_flag == 0) {
                //Abnormal current enters the headphone shutdown process
                sys_info.force_charge = 0;
                sys_info.earfull  = 1;
                app_chargebox_event_to_user(CHGBOX_EVENT_EAR_FULL);//put to sleep
            }
        }
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Close the cover charging mode to turn off the headset processing
   @param None
   @return None
   @note First issue a command to shut down the headset, then close the related IO
*/
/*------------------------------------------------------------------------------------*/
static void charge_app_shut_down_deal(void)
{
    if (sys_info.shut_cnt & BIT(7)) {
        if (sys_info.shut_cnt & (~BIT(7))) {
            sys_info.shut_cnt--;
            app_chargebox_send_mag(CHGBOX_MSG_SEND_SHUTDOWN);
        } else {
            //After the shutdown command, the power cord is disconnected
            sys_info.shut_cnt = 0;
            chargebox_api_shutdown_port(EAR_L);
            chargebox_api_shutdown_port(EAR_R);
        }
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Headphone full battery detection
   @param None
   @return None
   @note Detect the battery level of the headset and send a full charge event if it is full
*/
/*------------------------------------------------------------------------------------*/
void app_chargebox_ear_full_det(void *priv)
{
    if (sys_info.chgbox_status != CHG_STATUS_CHARGE) {
        return;
    }

    /* Log info("l:%d,f:%d,c:%d\n",ear info.online[ear l],sys info.ear l full,ear info.full cnt[ear l]); */
    if (ear_info.online[EAR_L]) { //online
        if ((ear_info.power[EAR_L] & 0x7f) == CHG_EAR_FULL_DET_LEVEL && sys_info.ear_l_full == 0) { //The highest bit of Power is the flag bit
            ear_info.full_cnt[EAR_L]++;
            if (ear_info.full_cnt[EAR_L] >= CHG_EAR_FULL_DET_CNT) {
                sys_info.ear_l_full = 1;       //full flag set
            }
        } else {
            ear_info.full_cnt[EAR_L] = 0;
        }
    } else {
        ear_info.full_cnt[EAR_L] = 0;  //Clear left count to 0
        sys_info.ear_l_full = 0;       //Left full flag cleared to 0
    }

    if (ear_info.online[EAR_R]) { //online
        if ((ear_info.power[EAR_R] & 0x7f) == CHG_EAR_FULL_DET_LEVEL && sys_info.ear_r_full == 0) { //The highest bit of Power is the flag bit
            ear_info.full_cnt[EAR_R]++;
            if (ear_info.full_cnt[EAR_R] >= CHG_EAR_FULL_DET_CNT) {
                sys_info.ear_r_full = 1;       //full flag set
            }
        } else {
            ear_info.full_cnt[EAR_R] = 0;
        }
    } else {
        ear_info.full_cnt[EAR_R] = 0;  //Clear right count to 0
        sys_info.ear_r_full = 0;       //The right full flag is cleared to 0
    }

    if (sys_info.earfull == 0) {
        //Both online lines are full at the same time, and the battery of one online line is full.
        if ((sys_info.ear_r_full && sys_info.ear_l_full)
            || (sys_info.ear_l_full && ear_info.online[EAR_R] == 0)
            || (sys_info.ear_r_full && ear_info.online[EAR_L] == 0)) {
            if (sys_info.force_charge == 0) { //Forced charging has expired
                sys_info.earfull  = 1;
                log_info("ear online full\n");
                app_chargebox_event_to_user(CHGBOX_EVENT_EAR_FULL);
            }
        }
    } else { //Not full but online
        if ((!sys_info.ear_l_full && ear_info.online[EAR_L])
            || (!sys_info.ear_r_full && ear_info.online[EAR_R])) {
            sys_info.earfull  = 0;//Total flag cleared to 0
        }
    }

    ///The mandatory charging time has passed, but both are not online. If you go to full, it will determine whether the compartment is charging.
    if (ear_info.online[EAR_L] == 0 && ear_info.online[EAR_R] == 0 && sys_info.force_charge == 0) {
        log_info("no ear and force charge end\n");
        sys_info.earfull  = 1;
        app_chargebox_event_to_user(CHGBOX_EVENT_EAR_FULL);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Get tws power
   @param None
   @return None
   @note Detect power and send command to get tws power
*/
/*------------------------------------------------------------------------------------*/
static void charge_app_send_power(void)
{
    if (sys_info.shut_cnt || sys_info.lid_cnt || sys_info.earfull || sys_info.force_charge) {
        return;
    }
    ear_power_check_time++;
    if (ear_power_check_time > 25) { //5s
        ear_power_check_time = 0;
        app_chargebox_send_mag(CHGBOX_MSG_SEND_POWER_CLOSE);
        //After sending the command, you have to wait for the other party to reply. The thread will switch and query regularly.
        sys_timeout_add(NULL, app_chargebox_ear_full_det, 200);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Automatic shutdown detection
   @param None
   @return None
   @note Determine whether to enable automatic shutdown based on conditions
*/
/*------------------------------------------------------------------------------------*/
static void charge_app_check_enable_auto_shutdown(void)
{
    //1. When charging is not online, determine whether the headset is fully charged and shut down when full.
    //2. After full charge shutdown is enabled, when the USB is online and the headset and charging compartment are full, the device will shut down.
#if TCFG_WIRELESS_ENABLE
    if ((sys_info.status[USB_DET] == STATUS_OFFLINE) && (sys_info.status[WIRELESS_DET] == STATUS_OFFLINE)) {
#else
    if (sys_info.status[USB_DET] == STATUS_OFFLINE) {
#endif
        if (sys_info.earfull) {
            sys_auto_shutdown_enable();
            return;
        }
    } else {
#if TCFG_CHARGE_FULL_ENTER_SOFTOFF
        if (sys_info.status[USB_DET] == STATUS_ONLINE) {
            if (sys_info.localfull && sys_info.earfull) {
                sys_auto_shutdown_enable();
            }
        }
#endif
    }
}

#define LDO_NOT_SUCC_TIMES  20   //times, pay attention to the time scale
static u8 ldo_not_succ_cnt = 0;  //LDO cannot boost count
/*------------------------------------------------------------------------------------*/
/**@brief Charging process takes half a second when the lid is closed
   @param None
   @return None
   @note Unsuccessful processing of charging and boosting, forced charging timeout count
*/
/*------------------------------------------------------------------------------------*/
static void charge_deal_half_second(void)
{
    //If the charging cable is not connected, the charging IC will not boost the voltage and will enter sleep mode after timeout.
#if TCFG_WIRELESS_ENABLE
    if ((sys_info.status[USB_DET] == STATUS_OFFLINE) && (sys_info.status[WIRELESS_DET] == STATUS_OFFLINE)) {
#else
    if (sys_info.status[USB_DET] == STATUS_OFFLINE) {
#endif
        if (sys_info.status[LDO_DET] == STATUS_OFFLINE) { //Unable to boost
            if (ldo_not_succ_cnt < LDO_NOT_SUCC_TIMES) {
                ldo_not_succ_cnt++;
                if (ldo_not_succ_cnt == LDO_NOT_SUCC_TIMES) {
                    log_info("auto shutdown by ldo not succ\n");
                    if (sys_info.force_charge || sys_info.temperature_limit) {
                        sys_info.force_charge = 0;
                        sys_info.earfull  = 1;
                        //Take this branch. If the warehouse is still charging, wait until the warehouse is full before closing.
                        app_chargebox_event_to_user(CHGBOX_EVENT_EAR_FULL);//Go to sleep
                    } else {
                        sys_auto_shutdown_enable();
                    }
                }
            }
        } else {
            ldo_not_succ_cnt = 0;
        }
    }

    //Forced charging timeout count (it may be that the headset is not online, it may be that the headset is completely out of power, keep charging for a while first)
    if (sys_info.force_charge) {
        sys_info.force_charge--;
    }

    if (ear_info.online[EAR_L] && ear_info.online[EAR_R]) {
        sys_info.force_charge = 0;
    }

#if TCFG_APP_BT_EN
    if (get_curr_channel_state()) {
        bt_auto_off_cnt = CHGBOX_BT_AUTO_OFF_TIMES;
    } else if (bt_auto_off_cnt) {
        bt_auto_off_cnt--;
        if (bt_auto_off_cnt == 0) {
            app_task_switch_to(APP_IDLE_TASK);
        }
    }
#endif
}

static int charge_chargebox_event_handler(struct chargebox_event *e)
{
    switch (e->event) {
    case CHGBOX_EVENT_200MS:
        charge_app_lid_close_deal();
        charge_app_send_power();
        charge_app_shut_down_deal();
        break;
    case CHGBOX_EVENT_500MS:
        charge_deal_half_second();
        break;
#if TCFG_WIRELESS_ENABLE
    case CHGBOX_EVENT_WIRELESS_ONLINE:
        sys_auto_shutdown_disable();
        break;
    case CHGBOX_EVENT_WIRELESS_OFFLINE:
        charge_app_check_enable_auto_shutdown();
        break;
#endif
    case CHGBOX_EVENT_USB_IN:
        log_info("USB_IN_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_USB_IN);
        sys_auto_shutdown_disable();
        if (sys_info.status[LID_DET] == STATUS_ONLINE) {
            //Open the cover and insert the usb
            chargebox_set_newstatus(CHG_STATUS_COMM);     //Set new mode
        }
        break;
    case CHGBOX_EVENT_USB_OUT:
        log_info("USB_OUT_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_USB_OUT);
        charge_app_check_enable_auto_shutdown();
        if (sys_info.status[LID_DET] == STATUS_ONLINE) {
            //Open the cover and pull out the usb
            chargebox_set_newstatus(CHG_STATUS_COMM);     //Set new mode
        }
        break;
    case CHGBOX_EVENT_OPEN_LID:
        log_info("OPEN_LID_1\n");
#if SMART_BOX_EN
        bt_ble_rcsp_adv_enable();
#endif
        chargebox_set_newstatus(CHG_STATUS_COMM);     //Set new mode
        break;
    case CHGBOX_EVENT_CLOSE_LID:
        log_info("CLOSE_LID_1\n");
        //If you open the lid after a timeout, you don’t need to do anything.
#if SMART_BOX_EN
        bt_ble_rcsp_adv_disable();
#endif
        break;
    case CHGBOX_EVENT_EAR_L_ONLINE:
        log_info("EAR_L_IN_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_EAR_L_IN);
        break;
    case CHGBOX_EVENT_EAR_L_OFFLINE:
        log_info("EAR_L_OUT_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_EAR_L_OUT);
        break;
    case CHGBOX_EVENT_EAR_R_ONLINE:
        log_info("EAR_R_IN_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_EAR_R_IN);
        break;
    case CHGBOX_EVENT_EAR_R_OFFLINE:
        log_info("EAR_R_OUT_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_EAR_R_OUT);
        break;
    case CHGBOX_EVENT_ENTER_LOWPOWER:
    case CHGBOX_EVENT_NEED_SHUTDOWN:
        //Turn off boost and enter low power mode
        chargebox_set_newstatus(CHG_STATUS_LOWPOWER);     //Set new mode
        break;
    case CHGBOX_EVENT_EAR_FULL:
        //Send shutdown command after the headset is fully charged
        log_info("EAR_FULL_1\n");
        if (!sys_info.current_limit) {
            chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_EAR_FULL);
        }
        //When fully charged, first turn off the output and then turn on the io
        chargeIc_pwr_ctrl(0);
        chargebox_api_open_port(EAR_L);
        chargebox_api_open_port(EAR_R);
        chargeIc_boost_ctrl(0);
        sys_info.shut_cnt = BIT(7) | TCFG_SEND_SHUT_DOWN_MAX;
        sys_info.lid_cnt = 0;
        sys_info.charge = 0;//Charging ends at this time
        charge_app_check_enable_auto_shutdown();
        break;
    case CHGBOX_EVENT_LOCAL_FULL:
        log_info("LOCAL_FULL_1\n");
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_LOCAL_FULL);
        charge_app_check_enable_auto_shutdown();
        break;
    case CHGBOX_EVENT_ENTER_CURRENT_PROTECT:
        log_info("CHGBOX_EVENT_OVER_CURRENT");
        chargeIc_pwr_ctrl(0);//Turn off charging switch
        chargeIc_boost_ctrl(0);//Turn off boost
        sys_info.force_charge = 0;
        sys_info.earfull  = 1;
        app_chargebox_event_to_user(CHGBOX_EVENT_EAR_FULL);//put to sleep
        chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_OVER_CURRENT);
        break;
    case CHGBOX_EVENT_EXIT_CURRENT_PROTECT:
        ear_power_check_time = 0;
        sys_info.shut_cnt = 0;
        sys_info.lid_cnt = BIT(7) | TCFG_SEND_CLOSE_LID_MAX;
        sys_info.charge = 0;//Close it first and wait until the cover command is sent before turning on the boost.
        sys_info.ear_l_full = 0;
        sys_info.ear_r_full = 0;
        sys_info.earfull = 0;
        sys_info.force_charge = CHGBOX_FORCE_CHARGE_TIMES;
        sys_auto_shutdown_disable();
        break;
    }
    return 0;
}







/******************************************************************************/
/*************************Related processing of cover opening communication mode*************************************/
/******************************************************************************/
#define KEY_PAIR_CNT    10
#define COMM_LIFE_MAX   (60*2)//One minute timeout
static u8 goto_pair_cnt;//Pairing function button time count
static u8 auto_exit_cnt;//Exit open cover communication mode counting

/*------------------------------------------------------------------------------------*/
/**@brief Pairing status detection processing
   @param None
   @return None
   @note When pair_status==2, determine whether pairing is successful
*/
/*------------------------------------------------------------------------------------*/
static void comm_pair_connecting(void)
{
    if (sys_info.pair_status == 2) {
        if (sys_info.pair_succ) {
            sys_info.pair_status = 0;
            chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_PAIR_SUCC);
        } else {
            app_chargebox_send_mag(CHGBOX_MSG_SEND_PAIR);
        }
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Open cover communication mode timeout
   @param None
   @return None
   @note It takes too long to open the lid, switch modes.
*/
/*------------------------------------------------------------------------------------*/
static void comm_app_auto_exit(void)
{
    if (auto_exit_cnt++ > COMM_LIFE_MAX) {
#if SMART_BOX_EN
        bt_ble_rcsp_adv_disable();
#endif
        if (sys_info.lowpower_flag) {
            chargebox_set_newstatus(CHG_STATUS_LOWPOWER);     //Set new mode
        } else {
            chargebox_set_newstatus(CHG_STATUS_CHARGE);     //Set new mode
        }
    }
#if TCFG_APP_BT_EN
    if (get_curr_channel_state()) {
        bt_auto_off_cnt = CHGBOX_BT_AUTO_OFF_TIMES;
    } else if (bt_auto_off_cnt) {
        bt_auto_off_cnt--;
        if (bt_auto_off_cnt == 0) {
            app_task_switch_to(APP_IDLE_TASK);
        }
    }
#endif
}

static int comm_chargebox_event_handler(struct chargebox_event *e)
{
    switch (e->event) {
    case CHGBOX_EVENT_200MS:
        if (chgbox_adv_addr_scan()) {
            app_chargebox_send_mag(CHGBOX_MSG_SEND_POWER_OPEN);
        }
        break;
    case CHGBOX_EVENT_500MS:
        comm_pair_connecting();
        comm_app_auto_exit();
        break;
    case CHGBOX_EVENT_USB_IN:
        log_info("USB_IN_2\n");
        chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_USB_IN);
        app_chargebox_send_mag(CHGBOX_MSG_SEND_POWER_OPEN);
        auto_exit_cnt = 0;
        break;
    case CHGBOX_EVENT_USB_OUT:
        log_info("USB_OUT_2\n");
        chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_USB_OUT);
        app_chargebox_send_mag(CHGBOX_MSG_SEND_POWER_OPEN);
        auto_exit_cnt = 0;
        break;
    case CHGBOX_EVENT_LOCAL_FULL:
        log_info("LOCAL_FULL_2\n");
        chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_LOCAL_FULL);
        break;
    case CHGBOX_EVENT_CLOSE_LID:
        log_info("CLOSE_LID_2\n");
#if SMART_BOX_EN
        bt_ble_rcsp_adv_disable();
#endif
        if (sys_info.lowpower_flag) {
            chargebox_set_newstatus(CHG_STATUS_LOWPOWER);     //Set new mode
        } else {
            chargebox_set_newstatus(CHG_STATUS_CHARGE);     //Set new mode
        }
        break;
    case CHGBOX_EVENT_NEED_SHUTDOWN:
        chargebox_set_newstatus(CHG_STATUS_LOWPOWER);     //Set new mode
        break;
    case CHGBOX_EVENT_EAR_L_ONLINE:
        log_info("EAR_L_IN_2\n");
        auto_exit_cnt = 0;
        if (chgbox_get_ui_power_on() == 0) {
            chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_EAR_L_IN);
        }
        break;
    case CHGBOX_EVENT_EAR_L_OFFLINE:
        log_info("EAR_L_OUT_2\n");
        auto_exit_cnt = 0;
#if SMART_BOX_EN
        bt_ble_rcsp_adv_disable();
#endif
        chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_EAR_L_OUT);
        break;
    case CHGBOX_EVENT_EAR_R_ONLINE:
        log_info("EAR_R_IN_2\n");
        auto_exit_cnt = 0;
        if (chgbox_get_ui_power_on() == 0) {
            chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_EAR_R_IN);
        }
        break;
    case CHGBOX_EVENT_EAR_R_OFFLINE:
        log_info("EAR_R_OUT_2\n");
        auto_exit_cnt = 0;
#if SMART_BOX_EN
        bt_ble_rcsp_adv_disable();
#endif
        chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_EAR_R_OUT);
        break;
    }
    return 0;
}


/******************************************************************************/
/*************************Low power mode handling*****************************************/
/******************************************************************************/
/*------------------------------------------------------------------------------------*/
/**@brief Low power sleep count
   @param None
   @return None
   @note Send shutdown command first, then sleep
*/
/*------------------------------------------------------------------------------------*/
static void lowpower_shut_down_deal(void)
{
    if (sys_info.shut_cnt & BIT(7)) {
        if (sys_info.shut_cnt & (~BIT(7))) {
            sys_info.shut_cnt--;
            app_chargebox_send_mag(CHGBOX_MSG_SEND_SHUTDOWN);
        } else {
            //After the shutdown command, the power cord is disconnected
            sys_info.charge = 0;
            sys_info.shut_cnt = 0;
            chargebox_api_shutdown_port(EAR_L);
            chargebox_api_shutdown_port(EAR_R);
        }
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Low battery cover closing command count
   @param None
   @return None
   @note After the lid_cnt flag is set, first issue the lid closing command and then set the shut_cnt flag.
*/
/*------------------------------------------------------------------------------------*/
static void lowpower_lid_close_deal(void)
{
    if (sys_info.lid_cnt & BIT(7)) {
        if (sys_info.lid_cnt & (~BIT(7))) {
            sys_info.lid_cnt--;
            app_chargebox_send_mag(CHGBOX_MSG_SEND_CLOSE_LID);
        } else {
            sys_info.lid_cnt = 0;
            sys_info.shut_cnt = BIT(7) | TCFG_SEND_SHUT_DOWN_MAX;
        }
    }
}

static int lowpower_chargebox_event_handler(struct chargebox_event *e)
{
    switch (e->event) {
    case CHGBOX_EVENT_200MS:
        lowpower_lid_close_deal();
        lowpower_shut_down_deal();
        break;
    case CHGBOX_EVENT_500MS:
        break;
#if TCFG_WIRELESS_ENABLE
    case CHGBOX_EVENT_WIRELESS_ONLINE:
        sys_auto_shutdown_disable();
        break;
    case CHGBOX_EVENT_WIRELESS_OFFLINE:
        sys_auto_shutdown_enable();
        break;
#endif
    case CHGBOX_EVENT_USB_IN:
        log_info("USB_IN_3\n");
        sys_auto_shutdown_disable();
        chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_USB_IN);
        break;
    case CHGBOX_EVENT_USB_OUT:
        log_info("USB_OUT_3\n");
#if TCFG_WIRELESS_ENABLE
        if (sys_info.status[WIRELESS_DET] == STATUS_OFFLINE)
#endif
        {
            sys_auto_shutdown_enable();
        }
        chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_USB_OUT);
        break;
    case CHGBOX_EVENT_OPEN_LID:
        log_info("OPEN_LID_3\n");
        chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_OPEN_LID);
#if SMART_BOX_EN
        bt_ble_rcsp_adv_enable();
#endif
        chargebox_set_newstatus(CHG_STATUS_COMM);     //Set new mode
        break;
    case CHGBOX_EVENT_CLOSE_LID:
        log_info("CLOSE_LID_3\n");
        chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_CLOSE_LID);
#if SMART_BOX_EN
        bt_ble_rcsp_adv_disable();
#endif
        break;
    case CHGBOX_EVENT_NEED_SHUTDOWN:
        if ((!sys_info.lid_cnt) && (sys_info.shut_cnt)) {
            power_set_soft_poweroff();
        }
        break;
    case CHGBOX_EVENT_EXIT_LOWPOWER:
        log_info("exit lower\n");
        if (sys_info.status[LID_DET] == STATUS_ONLINE) {
            chargebox_set_newstatus(CHG_STATUS_COMM);     //Set new mode
        } else {
            chargebox_set_newstatus(CHG_STATUS_CHARGE);     //Set new mode
        }
        break;
    }
    return 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief Charging compartment event processing
   @param event: The incoming event structure carries event information
   @return None
   @note Handle various related events in different modes (the same event may be handled differently in different modes)
*/
/*------------------------------------------------------------------------------------*/
int charge_box_ctrl_event_handler(struct chargebox_event *chg_event)
{
    chargebox_common_event_handler(chg_event);
    if (sys_info.chgbox_status == CHG_STATUS_CHARGE) {
        charge_chargebox_event_handler(chg_event);
    } else if (sys_info.chgbox_status == CHG_STATUS_COMM) {
        comm_chargebox_event_handler(chg_event);
    } else if (sys_info.chgbox_status == CHG_STATUS_LOWPOWER) {
        lowpower_chargebox_event_handler(chg_event);
    }
    return 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief Charging compartment button processing
   @param event: key event
   @return None
   @note Process related keys in different modes
*/
/*------------------------------------------------------------------------------------*/
int charge_box_key_event_handler(u16 event)
{
    if (sys_info.chgbox_status == CHG_STATUS_CHARGE) {
        sys_info.life_cnt = 0;
        switch (event) {
        case KEY_BOX_POWER_CLICK:
            log_info("KEY_POWER_CLICK_chg\n");
            if (sys_info.status[LID_DET] == STATUS_ONLINE) {
                //Open the cover and pull out the usb
                chargebox_set_newstatus(CHG_STATUS_COMM);     //Set new mode
            } else {
                chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_KEY_CLICK);
            }
            break;
        case KEY_BOX_POWER_FIVE:
            log_info("KEY_POWER_FIVE_chg\n");
#if TCFG_APP_BT_EN
            if (app_get_curr_task() == APP_IDLE_TASK) {
                bt_auto_off_cnt = CHGBOX_BT_AUTO_OFF_TIMES;
                app_task_switch_to(APP_BT_TASK);
            }
#endif
            break;
        default:
            break;
        }
    } else if (sys_info.chgbox_status == CHG_STATUS_COMM) {
        auto_exit_cnt = 0;
        switch (event) {
        case KEY_BOX_POWER_CLICK:
            log_info("KEY_POWER_CLICK_comm\n");
            chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_KEY_CLICK);
            break;
        case KEY_BOX_POWER_LONG:
            log_info("KEY_POWER_LONG\n");
            if (sys_info.pair_status == 0) {
                sys_info.pair_status = 1;
                goto_pair_cnt = 0;
                chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_KEY_LONG);
            }
            break;
        case KEY_BOX_POWER_HOLD:
            /* Log info("key power hold\n"); */
            if (sys_info.pair_status == 1) {
                goto_pair_cnt++;
                if (goto_pair_cnt >= KEY_PAIR_CNT) {
                    sys_info.pair_status = 2;
                    sys_info.pair_succ = 0;
                    chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_PAIR_START);
                }
            }
            break;
        case KEY_BOX_POWER_UP:
            log_info("KEY_POWER_UP\n");
            if (sys_info.pair_status != 2) {
                sys_info.pair_status = 0;
                chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_PAIR_STOP);
            }
            break;
        case KEY_BOX_POWER_FIVE:
            log_info("KEY_POWER_FIVE_comm\n");
#if TCFG_APP_BT_EN
            if (app_get_curr_task() == APP_IDLE_TASK) {
                bt_auto_off_cnt = CHGBOX_BT_AUTO_OFF_TIMES;
                app_task_switch_to(APP_BT_TASK);
            }
#endif
            break;
        default:
            break;
        }
    } else if (sys_info.chgbox_status == CHG_STATUS_LOWPOWER) {
        switch (event) {
        case KEY_BOX_POWER_CLICK:
            log_info("KEY_POWER_CLICK_low\n");
            if (sys_info.status[USB_DET] == STATUS_OFFLINE) {
                chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_KEY_CLICK);
            }
            break;
        default:
            break;
        }
    }
    return 0;
}


/*------------------------------------------------------------------------------------*/
/**@brief Charging compartment mode setting function
   @param newstatus: new mode
   @return None
   @note Exit the current mode and set the parameters of the new mode
*/
/*------------------------------------------------------------------------------------*/
void chargebox_set_newstatus(u8 newstatus)
{
    ///Exit the current state first
    log_info("chargebbox exit:%d\n", sys_info.chgbox_status);
    if (newstatus == sys_info.chgbox_status) {
        log_info("chargebbox status same\n");
        return;
    }

    if (sys_info.chgbox_status  == CHG_STATUS_COMM) {
        sys_auto_shutdown_enable();
        if (sys_info.pair_status) {
            sys_info.pair_status = 0;
            chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_ALL_OFF);
        }
    } else if (sys_info.chgbox_status == CHG_STATUS_CHARGE) {
        sys_info.lid_cnt = 0;
        sys_info.shut_cnt = 0;
        sys_info.charge = 0;//Not charging
        //When turning off the charging output, you need to turn on the IO
        chargeIc_boost_ctrl(0);
        chargeIc_pwr_ctrl(0);
        chargebox_api_open_port(EAR_L);
        chargebox_api_open_port(EAR_R);
        sys_auto_shutdown_enable();
    } else if (sys_info.chgbox_status == CHG_STATUS_LOWPOWER) {
        sys_info.shut_cnt = 0;
        sys_info.lid_cnt = 0;
    }

    ///Set new status
    sys_info.chgbox_status = newstatus;
    if (newstatus  == CHG_STATUS_COMM) {
        sys_auto_shutdown_disable();
        sys_info.shut_cnt = 0;
        sys_info.pair_status = 0;
        sys_info.pair_succ = 0;
        sys_info.ear_l_full = 0;
        sys_info.ear_r_full = 0;
        sys_info.earfull = 0;
        goto_pair_cnt = 0;
        auto_exit_cnt = 0;
        chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_OPEN_LID);
    } else if (newstatus == CHG_STATUS_CHARGE) {
        ear_power_check_time = 0;
        sys_info.shut_cnt = 0;
        sys_info.lid_cnt = BIT(7) | TCFG_SEND_CLOSE_LID_MAX;
        sys_info.charge = 0;//Close it first and wait until the cover command is sent before turning on the boost.
        sys_info.ear_l_full = 0;
        sys_info.ear_r_full = 0;
        sys_info.earfull = 0;
        sys_info.force_charge = CHGBOX_FORCE_CHARGE_TIMES;
        sys_auto_shutdown_disable();
        if (sys_info.current_limit == 0) {
            chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_CLOSE_LID);
        }
    } else if (newstatus == CHG_STATUS_LOWPOWER) {
        sys_info.shut_cnt = 0;
        sys_info.lid_cnt = 0;
        if (sys_info.status[USB_DET] == STATUS_ONLINE) {
            sys_auto_shutdown_disable();
            chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_USB_IN);
        } else {
            sys_auto_shutdown_enable();
            chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_LOWPOWER);
        }

        if (!sys_info.earfull) {
            sys_info.lid_cnt = BIT(7) | TCFG_SEND_CLOSE_LID_MAX;
        }
#if TCFG_APP_BT_EN
        app_task_switch_to(APP_IDLE_TASK);
        bt_auto_off_cnt = 0;
#endif
    }
    log_info("chargebbox newstatus:%d\n", newstatus);
}

/*------------------------------------------------------------------------------------*/
/**@brief Get the online status of the two ears, whether they are online at the same time
   @param None
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
u8 get_tws_ear_status(void)
{
    return (ear_info.online[EAR_L] && ear_info.online[EAR_R]);
}

/*------------------------------------------------------------------------------------*/
/**@brief Get the closing status of the warehouse
   @param None
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
u8 get_chgbox_lid_status(void)
{
    return (sys_info.status[LID_DET] == STATUS_ONLINE);
}


/*------------------------------------------------------------------------------------*/
/**@brief warehouse control initialization function
   @param None
   @return None
   @note Depending on the power-on status, choose to enter the open-cover communication, low-power or closed-cover charging mode to initialize some control variables.
*/
/*------------------------------------------------------------------------------------*/
void charge_box_ctrl_init(void)
{
    //Charging IC failed initially and went to sleep (due to low voltage, etc.)
    if (!sys_info.init_ok) {
        log_error("chargeIc not ok, need softoff!\n");
        chgbox_enter_soft_power_off();
        return;
    }

    sys_info.power_on = 0;
    sys_info.shut_cnt = 0;
    sys_info.pair_status = 0;
    sys_info.pair_succ = 0;
    sys_info.charge = 0;//Close it first and wait until the cover command is sent before turning on the boost.
    sys_info.ear_l_full = 0;
    sys_info.ear_r_full = 0;
    sys_info.earfull = 0;

    goto_pair_cnt = 0;
    auto_exit_cnt = 0;

    ///Enter mode judgment
    if (sys_info.status[LID_DET] == STATUS_ONLINE) {
        sys_info.chgbox_status = CHG_STATUS_COMM;                   //Open the lid
        sys_auto_shutdown_disable();
        if (sys_info.wireless_wakeup == 0) {
            chgbox_ui_update_status(UI_MODE_COMM, CHGBOX_UI_OPEN_LID);
        }
    } else {
        if (sys_info.lowpower_flag) {
            sys_info.chgbox_status = CHG_STATUS_LOWPOWER;           //low battery
            sys_info.lid_cnt = 0;
            if (sys_info.status[USB_DET] == STATUS_ONLINE) {
                sys_auto_shutdown_disable();
                chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_USB_IN);
            } else {
                sys_auto_shutdown_enable();
                if (sys_info.wireless_wakeup == 0) {
                    chgbox_ui_update_status(UI_MODE_LOWPOWER, CHGBOX_UI_LOWPOWER);
                }
            }
        } else {
            sys_info.chgbox_status = CHG_STATUS_CHARGE;            //Charging with lid closed
            ear_power_check_time = 0;
            sys_info.lid_cnt = BIT(7) | TCFG_SEND_CLOSE_LID_MAX;
            sys_info.force_charge = CHGBOX_FORCE_CHARGE_TIMES;
            sys_auto_shutdown_disable();
            if (sys_info.wireless_wakeup == 0) {
                chgbox_ui_update_status(UI_MODE_CHARGE, CHGBOX_UI_POWER);
            }
        }
    }

    chgbox_ui_set_power_on(1);//Ui power on logo

    if (sys_info.status[USB_DET] == STATUS_ONLINE) {
        app_chargebox_event_to_user(CHGBOX_EVENT_USB_IN);
    }
    log_info("chgbox_poweron_status:%d\n", sys_info.chgbox_status);
    sys_info.wireless_wakeup = 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief Smart charging bin initialization function
   @param None
   @return None
   @note Charging IC, Hall sensor, wireless charging, lighting handshake, UI, process control initialization
*/
/*------------------------------------------------------------------------------------*/
void chgbox_init_app(void)
{
    //Note: The content of early initialization is placed in __initcall(chargebox_advanced_init);
    chargeIc_init();
    chargebox_det_init();
#if (TCFG_WIRELESS_ENABLE)
    wireless_init_api();
#endif
#if (TCFG_HANDSHAKE_ENABLE)
    chgbox_handshake_init();
#endif
#if TCFG_CHARGE_BOX_UI_ENABLE
    chgbox_ui_manage_init();
#endif
    charge_box_ctrl_init();
}

#endif
