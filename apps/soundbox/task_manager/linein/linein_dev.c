
/*************************************************************
   This file function is mainly linein insertion detection

   Support io multiplexing detection with sd card



**************************************************************/
#include "app_config.h"
#include "system/event.h"
#include "system/init.h"
#include "system/timer.h"
#include "asm/power_interface.h"
#include "asm/adc_api.h"
#include "linein/linein.h"
#include "linein/linein_dev.h"
#include "gpio.h"
#include "asm/sdmmc.h"


#if TCFG_APP_LINEIN_EN

#define LINEIN_STU_HOLD		0
#define LINEIN_STU_ON		1
#define LINEIN_STU_OFF		2

#define LINEIN_DETECT_CNT   3//Filter calculation


#define LOG_TAG_CONST       APP_LINEIN
#define LOG_TAG             "[APP_LINEIN_DEV]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

struct linein_dev_opr {
    struct linein_dev_data *dev;
    u8 cnt;//Filter calculation
    u8 stu;//Current status
    u16 timer;//timer handle
    u8 online: 1; //Is online
    u8 active: 1; //Enter the judgment flag of sniff
    u8 init: 1; //Initialization complete flag
    u8 step: 3; //detection phase
};
static struct linein_dev_opr linein_dev_hdl = {0};
#define __this 	(&linein_dev_hdl)

/*----------------------------------------------------------------------------*/
/*@brief Get whether linein is online
  @param
  @return 1: online 0: not online
  @note app determines whether linein is online through this interface
 */
/*----------------------------------------------------------------------------*/
u8 linein_is_online(void)
{
#if ((defined TCFG_LINEIN_DETECT_ENABLE) && (TCFG_LINEIN_DETECT_ENABLE == 0))
    return 1;
#else
    return __this->online;
#endif//Tcfg linein detect enable

}

/*----------------------------------------------------------------------------*/
/*@brief Set whether inine is online
  @param 1: online 0: not online
  @return null
  @note The detection driver determines whether linein is online through this interface
 */
/*----------------------------------------------------------------------------*/
void linein_set_online(u8 online)
{
    __this->online = !!online;
}

/*----------------------------------------------------------------------------*/
/*@brief publishes device online and offline information
  @param Online and offline messages
 */
/*----------------------------------------------------------------------------*/
void linein_event_notify(u8 arg)
{
    struct sys_event event = {0};
    event.arg  = (void *)DEVICE_EVENT_FROM_LINEIN;
    event.type = SYS_DEVICE_EVENT;

    if (arg == DEVICE_EVENT_IN) {
        event.u.dev.event = DEVICE_EVENT_IN;
    } else if (arg == DEVICE_EVENT_OUT) {
        event.u.dev.event = DEVICE_EVENT_OUT;
    } else {
        return ;
    }
    sys_event_notify(&event);
}


/*----------------------------------------------------------------------------*/
/*@brief Enable io before detection
  @param null
  @return null
  @note Enable io before the detection driver detects, and set it to high impedance after the detection is completed to save power consumption.
  (io detection, sd multiplexing ad detection are used dynamically, separate ad detection is not dynamically modified)
  */
/*----------------------------------------------------------------------------*/
static void linein_io_start(void)
{
    /* Printf("<<<linein io start\n"); */
    struct linein_dev_data *linein_dev = (struct linein_dev_data *)__this->dev;
    if (__this->init) {
        return ;
    }
    __this->init = 1;
    if (linein_dev->down) {
        gpio_set_pull_down(linein_dev->port, 1);
    } else {
        gpio_set_pull_down(linein_dev->port, 0);
    }
    if (linein_dev->up) {
        gpio_set_pull_up(linein_dev->port, 1);
    } else {
        gpio_set_pull_up(linein_dev->port, 0);
    }
    if (linein_dev->ad_channel == (u8)NO_CONFIG_PORT) {
        gpio_set_die(linein_dev->port, 1);
    } else {
        gpio_set_die(linein_dev->port, 0);
    }
    gpio_set_hd(linein_dev->port, 0);
    gpio_set_hd0(linein_dev->port, 0);
    gpio_direction_input(linein_dev->port);
}

/*----------------------------------------------------------------------------*/
/*@brief Detection completes closing enable io
  @param null
  @return null
  @note Enable io before the detection driver detects, and set it to high impedance after the detection is completed to save power consumption.
  (io detection, sd multiplexing ad detection are used dynamically, separate ad detection is not dynamically modified)
 */
/*----------------------------------------------------------------------------*/
static void linein_io_stop(void)
{
    /* Printf("<<<linein io stop\n"); */
    struct linein_dev_data *linein_dev = (struct linein_dev_data *)__this->dev;
    if (!__this->init) {
        return ;
    }
    __this->init = 0;
    gpio_direction_input(linein_dev->port);
    gpio_set_pull_up(linein_dev->port, 0);
    gpio_set_pull_down(linein_dev->port, 0);
    gpio_set_hd(linein_dev->port, 0);
    gpio_set_hd0(linein_dev->port, 0);
    gpio_set_die(linein_dev->port, 0);
}

/*----------------------------------------------------------------------------*/
/*@brief Check whether it is online
  @param driver handle
  @return 1: There is a device plugged in 0: There is no device plugged in
  @note Enable io before the detection driver detects, and set it to high impedance after the detection is completed to save power consumption.
  (io detection, sd multiplexing ad detection are used dynamically, separate ad detection is not dynamically modified)
  */
/*----------------------------------------------------------------------------*/
static int linein_sample_detect(void *arg)
{
    struct linein_dev_data *linein_dev = (struct linein_dev_data *)arg;
    u8 cur_stu;

    if (linein_dev->ad_channel == (u8)NO_CONFIG_PORT) {
        linein_io_start();
        cur_stu = gpio_read(linein_dev->port) ? false : true;
        linein_io_stop();
        if (!linein_dev->up) {
            cur_stu	= !cur_stu;
        }
    } else {
        cur_stu = adc_get_value(linein_dev->ad_channel) > linein_dev->ad_vol ? false : true;
        /* printf("<%d> ", adc_get_value(linein_dev->ad_channel)); */
    }
    /* putchar('A' + cur_stu); */
    return cur_stu;
}

/*----------------------------------------------------------------------------*/
/*@brief sd cmd multiplexing detection is online
  @param driver handle
  @return 1: There is a device plugged in 0: There is no device plugged in
  @note Enable io before the detection driver detects, and set it to high impedance after the detection is completed to save power consumption.
  (io detection, sd multiplexing ad detection are used dynamically, separate ad detection is not dynamically modified)
  */
/*----------------------------------------------------------------------------*/
static int linein_sample_mult_sd(void *arg)
{
    struct linein_dev_data *linein_dev = (struct linein_dev_data *)arg;
    linein_io_start();
    u16 ad_value = 0;
    u8 cur_stu;
    if (linein_dev->ad_channel == (u8)NO_CONFIG_PORT) {
        cur_stu = gpio_read(linein_dev->port) ? false : true;
    } else {
        adc_enter_occupy_mode(linein_dev->ad_channel);
        if (adc_occupy_run()) {
            ad_value = adc_get_occupy_value();
            cur_stu = ad_value > linein_dev->ad_vol ? false : true;
            /* printf("\n<%d>\n", ad_value); */
        } else {
            cur_stu = __this->stu;
        }
        adc_exit_occupy_mode();
    }

    /* putchar('A'+cur_stu); */
    /* putchar(put_stu); */
    linein_io_stop();
    return cur_stu;
}


/*----------------------------------------------------------------------------*/
/*@brief registered timer callback detection function
  @param driver handle
  @return null
  @note Check regularly
  */
/*----------------------------------------------------------------------------*/
static void linein_detect(void *arg)
{
    int cur_stu;
    struct sys_event event = {0};
#if ((TCFG_LINEIN_MULTIPLEX_WITH_SD == ENABLE))
    if (sd_io_suspend(TCFG_LINEIN_SD_PORT, 0) == 0) {//Judge sd to see if it is free
        cur_stu = linein_sample_mult_sd(arg);
        sd_io_resume(TCFG_LINEIN_SD_PORT, 0);//After use, reply to sd
    } else {
        return;
    }
#else
    if (__this->step == 0) {
        __this->step = 1;
        sys_timer_modify(__this->timer, 10);//The guess is to change the timer callback time when detecting status changes.
        return ;
    }
    cur_stu = linein_sample_detect(arg);
    if (!__this->active) {
        __this->step = 0;
        sys_timer_modify(__this->timer, 500);//The guess is to change the timer callback time when the detection status does not change.
    }
#endif

    if (cur_stu != __this->stu) {
        __this->stu = cur_stu;
        __this->cnt = 0;
        __this->active = 1;
    } else {
        __this->cnt ++;
    }

    if (__this->cnt < LINEIN_DETECT_CNT) {//Filter calculation
        return;
    }

    __this->active = 0;//Detection is completed once


    /* Putchar(put stu); */

    if ((linein_is_online()) && (!__this->stu)) {
        linein_set_online(false);
        linein_event_notify(DEVICE_EVENT_OUT);//Publish offline news
    } else if ((!linein_is_online()) && (__this->stu)) {
        linein_set_online(true);
        linein_event_notify(DEVICE_EVENT_IN);//Publish online news
    }
    return;
}

void linein_detect_timer_add()
{
    if (!__this || !(__this->dev)) {
        return;
    }
    if (__this->timer == 0) {
        __this->timer = sys_timer_add(__this->dev, linein_detect, 25);
    }
}
void linein_detect_timer_del()
{
    if (__this && __this->timer) {
        sys_timer_del(__this->timer);
        __this->timer = 0;
    }
}

static int linein_driver_init(const struct dev_node *node,  void *arg)
{
    struct linein_dev_data *linein_dev = (struct linein_dev_data *)arg;
    if (!linein_dev->enable) {
        linein_set_online(true);
        return 0;
    }
#if ((defined TCFG_LINEIN_DETECT_ENABLE) && (TCFG_LINEIN_DETECT_ENABLE == 0))
    linein_set_online(true);//If detcct is not configured, it will be online by default.
    return 0;
#endif

    if (linein_dev->port == (u8)NO_CONFIG_PORT) {
        linein_set_online(true);//The configured io is not in the scope and is online by default.
        return 0;
    }
    linein_set_online(false);

    __this->dev = linein_dev;
#if (!(TCFG_LINEIN_MULTIPLEX_WITH_SD))//Reuse and io detection only configure io when using it
    if (linein_dev->ad_channel != (u8)NO_CONFIG_PORT) {
        linein_io_start();//initializeio
        adc_add_sample_ch(linein_dev->ad_channel);
    }
#endif

    __this->timer = sys_timer_add(arg, linein_detect, 50);
    return 0;
}

const struct device_operations linein_dev_ops = {
    .init = linein_driver_init,
};


/*----------------------------------------------------------------------------*/
/*@brief Registered constant power consumption detection function
  @param
  @return null
  @note is used to prevent the detection from entering low power consumption once it is not completed.
  */
/*----------------------------------------------------------------------------*/
static u8 linein_dev_idle_query(void)
{
    return !__this->active;
}

REGISTER_LP_TARGET(linein_dev_lp_target) = {
    .name = "linein_dev",
    .is_idle = linein_dev_idle_query,
};

#endif

