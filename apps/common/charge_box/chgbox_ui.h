#ifndef _CHGBOX_UI_H_
#define _CHGBOX_UI_H_

#include "typedef.h"
//The description of warehouse ui is divided into three parts
//1.ui status layer
//2.ui middle layer
//3.ui driver layer
//The status layer mainly transmits the status of the warehouse from the outside. The middle layer is a transition. If you don’t want to use this driver, you can replace the middle layer yourself.
//Or just use this driver layer for other purposes
/////////////////////////////////////////////////////////////////////////////////////////////
//ui state layer
typedef enum {
    CHGBOX_UI_NULL = 0,

    CHGBOX_UI_ALL_OFF,
    CHGBOX_UI_ALL_ON,

    CHGBOX_UI_POWER,
    CHGBOX_UI_EAR_FULL,
    CHGBOX_UI_LOCAL_FULL,
    CHGBOX_UI_LOWPOWER,

    CHGBOX_UI_EAR_L_IN,
    CHGBOX_UI_EAR_R_IN,
    CHGBOX_UI_EAR_L_OUT,
    CHGBOX_UI_EAR_R_OUT,

    CHGBOX_UI_KEY_CLICK,
    CHGBOX_UI_KEY_LONG,
    CHGBOX_UI_PAIR_START,
    CHGBOX_UI_PAIR_SUCC,
    CHGBOX_UI_PAIR_STOP,

    CHGBOX_UI_OPEN_LID,
    CHGBOX_UI_CLOSE_LID,

    CHGBOX_UI_USB_IN,
    CHGBOX_UI_USB_OUT,

    CHGBOX_UI_OVER_CURRENT,
} UI_STATUS;

enum {
    UI_MODE_CHARGE,
    UI_MODE_COMM,
    UI_MODE_LOWPOWER,
};

void  chgbox_ui_manage_init(void);
void chgbox_ui_update_status(u8 mode, u8 status);
void chgbox_ui_set_power_on(u8 flag);
u8 chgbox_get_ui_power_on(void);



/////////////////////////////////////////////////////////////////////////////////////////////
//ui middle layer

//Lighting mode
enum {
    CHGBOX_LED_RED_OFF,//Breathing out
    CHGBOX_LED_RED_FAST_OFF,//Directly destroy
    CHGBOX_LED_RED_ON,//Breathe brightly
    CHGBOX_LED_RED_FAST_ON,//light directly
    CHGBOX_LED_RED_SLOW_FLASH,//slow flash
    CHGBOX_LED_RED_FLAST_FLASH,//flash mob
    CHGBOX_LED_RED_SLOW_BRE,//Breathing flashes slowly
    CHGBOX_LED_RED_FAST_BRE,//breathing flash

    CHGBOX_LED_GREEN_OFF,
    CHGBOX_LED_GREEN_FAST_OFF,
    CHGBOX_LED_GREEN_ON,
    CHGBOX_LED_GREEN_FAST_ON,
    CHGBOX_LED_GREEN_SLOW_FLASH,
    CHGBOX_LED_GREEN_FAST_FLASH,
    CHGBOX_LED_GREEN_SLOW_BRE,
    CHGBOX_LED_GREEN_FAST_BRE,

    CHGBOX_LED_BLUE_ON,
    CHGBOX_LED_BLUE_FAST_ON,
    CHGBOX_LED_BLUE_OFF,
    CHGBOX_LED_BLUE_FAST_OFF,
    CHGBOX_LED_BLUE_SLOW_FLASH,
    CHGBOX_LED_BLUE_FAST_FLASH,
    CHGBOX_LED_BLUE_SLOW_BRE,
    CHGBOX_LED_BLUE_FAST_BRE,

    CHGBOX_LED_ALL_OFF,
    CHGBOX_LED_ALL_FAST_OFF,
    CHGBOX_LED_ALL_ON,
    CHGBOX_LED_ALL_FAST_ON,
};
void chgbox_led_set_mode(u8 mode);


/////////////////////////////////////////////////////////////////////////////////////////////
//ui driver layer
//Define n lights
enum {
    CHG_LED_RED,
    CHG_LED_GREEN,
    CHG_LED_BLUE,
    CHG_LED_MAX,
};

//Flashing speed
enum {
    LED_FLASH_FAST,
    LED_FLASH_SLOW,
};

//Led driver initialization
void chgbox_led_init(void);
void chgbox_set_led_stu(u8 led_type, u8 on_off, u8 sp_flicker, u8 fade);
void chgbox_set_led_bre(u8 led_type, u8 speed_mode, u8 is_bre, u16 time);
void chgbox_set_led_all_off(u8 fade);
void chgbox_set_led_all_on(u8 fade);

#endif    //App chargebox h

