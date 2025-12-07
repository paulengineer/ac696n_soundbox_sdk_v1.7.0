#include "typedef.h"
#include "asm/pwm_led.h"
#include "system/includes.h"
#include "chgbox_ctrl.h"
#include "chargeIc_manage.h"
#include "chgbox_ui.h"
#include "app_config.h"

//Use the timer to turn on the light and turn it off to enter low power consumption.

#if (TCFG_CHARGE_BOX_ENABLE)

#define LOG_TAG_CONST       APP_CHGBOX
#define LOG_TAG             "[CHGBOXUI]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

#if (TCFG_CHARGE_BOX_UI_ENABLE && TCFG_CHGBOX_UI_TIMERLED)

//Always on, always dark, breathing
enum {
    GHGBOX_LED_MODE_ON,
    GHGBOX_LED_MODE_OFF,
    GHGBOX_LED_MODE_BRE,
    CHGBOX_LED_MODE_FLASH,
};

//The steps of breathing light: gradually brighten--brighter--faderly dim--dark
enum {
    SOFT_LED_STEP_UP = 0,
    SOFT_LED_STEP_LIGHT,
    SOFT_LED_STEP_DOWN,
    SOFT_LED_STEP_DARK,
};

typedef struct _CHG_SOFT_PWM_LED {
    //Initialization, light and dark interface interface
    void (*led_init)(void);
    void (*led_on_off)(u8 on_off);

    u16 bre_times;    //Number of breaths, 0xffff is cycle

    u16 up_times;     //Number of fades
    u16 light_times;  //Number of lights
    u16 down_times;   //Number of fades
    u16 dark_times;   //dark times

    u16 step_cnt;
    u8  step;         //step

    u8  p_cnt;        //duty cycle count
    u8  cur_duty;     //Current duty cycle
    u8  max_duty;     //Maximum duty cycle, control maximum brightness

    u8  busy;         //Busy flag, used for protection when changing parameters
    u8  idle;         //Led can enter low power consumption

    u8  sp_flicker;    //Special flashing flag (used to deal with the phenomenon that the light does not respond when light > bright, dark > dark changes)
    u16 sp_flicker_cnt;//Special flashing duration

    u8  mode;         //light mode
} CHG_SOFT_PWM_LED;

#define MC_TIMER_UNIT_US           30   //How many us does it take to interrupt?
#define SOFT_MC_PWM_MAX            128  //pwm cycle (==MC_TIMER_UNIT_US *SOFT_MC_PWM_MAX unit us)
#define BRIGHTNESS_MAX             40   //Brightness 0~100

//Pay attention to the time scale, which is the time when mc clk is initialized.
#define UP_TIMES_DEFAULT         50
#define DOWN_TIMES_DEFAULT       50
#define SP_FLICKER_CNT_DEFAULT   30 //Special flash duration count


CHG_SOFT_PWM_LED chgbox_led[CHG_LED_MAX];

//Cannot enter low power consumption when LED is on
static volatile u8 is_led_active = 0;
static u8 led_idle_query(void)
{
    return (!is_led_active);
}
REGISTER_LP_TARGET(led_lp_target) = {
    .name = "chgbox_led",
    .is_idle = led_idle_query,
};

/*------------------------------------------------------------------------------------*/
/**@brief Set the light to always on or always dark mode
   @param led_type: lamp serial number
             on_off: 1-->Always on 0-->Always dark
             sp_flicker: Whether to flicker the flag 1-->Invert the process of light--bright and dark--dark.
             fade: 1-->Fast response 0-->Gradient response
   @return None
   @note Set the light to always-on/normally-dark mode (by default, other lights are also set to always-dark)
*/
/*------------------------------------------------------------------------------------*/
void chgbox_set_led_stu(u8 led_type, u8 on_off, u8 sp_flicker, u8 fade)
{
    //Only switch one light on and off the others
    u8 i;
    for (i = 0; i < CHG_LED_MAX; i++) {
        chgbox_led[i].busy = 1;

        if (led_type == i) {

            //Set special flash
            chgbox_led[i].sp_flicker = sp_flicker;
            chgbox_led[i].sp_flicker_cnt = SP_FLICKER_CNT_DEFAULT;

            if (on_off) {
                if (fade) {
                    //It is necessary to calculate cnt according to the current duty cycle to avoid sudden changes in brightness.
                    chgbox_led[i].step_cnt = chgbox_led[i].up_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
                } else {
                    chgbox_led[i].step_cnt = 0;
                    chgbox_led[i].cur_duty = chgbox_led[i].max_duty;
                    chgbox_led[i].sp_flicker = 0;
                }
                chgbox_led[i].mode = GHGBOX_LED_MODE_ON; //Always on
                chgbox_led[i].up_times = UP_TIMES_DEFAULT;
            } else {
                if (fade) {
                    //Calculate cnt based on the current duty cycle
                    chgbox_led[i].step_cnt = chgbox_led[i].down_times - chgbox_led[i].down_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
                } else {
                    chgbox_led[i].step_cnt = 0;
                    chgbox_led[i].cur_duty = 0;
                    chgbox_led[i].sp_flicker = 0;
                }
                chgbox_led[i].mode = GHGBOX_LED_MODE_OFF; //Always dark
                chgbox_led[i].down_times = DOWN_TIMES_DEFAULT;
            }
        } else {
            if (fade) {
                chgbox_led[i].step_cnt = chgbox_led[i].down_times - chgbox_led[i].down_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
            } else {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].cur_duty = 0;
            }
            chgbox_led[i].mode = GHGBOX_LED_MODE_OFF; //Other lights are always dim
            chgbox_led[i].sp_flicker = 0;
            chgbox_led[i].down_times = 20;
        }
        is_led_active = 1;
        chgbox_led[i].idle = 0;
        chgbox_led[i].bre_times = 0;
        chgbox_led[i].busy = 0;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Set the light to breathing mode
   @param led_type: lamp serial number
             speed_mode: Flashing parameter selection, the default here is fast and slow.
             is_bre: Whether it is breathing mode
             time: how many times to breathe/flash
   @return None
   @note Set the light to breathing mode (by default, other lights are always dark)
*/
/*------------------------------------------------------------------------------------*/
void chgbox_set_led_bre(u8 led_type, u8 speed_mode, u8 is_bre, u16 time)
{
    //Only switch one light on and off the others
    u8 i;
    for (i = 0; i < CHG_LED_MAX; i++) {
        chgbox_led[i].busy = 1;

        if (led_type == i) {
            if (is_bre) {
                chgbox_led[i].mode = GHGBOX_LED_MODE_BRE; //breathe
            } else {
                chgbox_led[i].mode = CHGBOX_LED_MODE_FLASH; //flashing
            }
            chgbox_led[i].bre_times = time;         //cycle
            if (speed_mode == LED_FLASH_FAST) {
                chgbox_led[i].up_times = 50;
                chgbox_led[i].light_times = 10;
                chgbox_led[i].down_times = 50;
                chgbox_led[i].dark_times = 10;
            } else if (speed_mode == LED_FLASH_SLOW) {
                chgbox_led[i].up_times = 200;
                chgbox_led[i].light_times = 40;
                chgbox_led[i].down_times = 200;
                chgbox_led[i].dark_times = 40;
            }
            //Calculate cnt based on the current duty cycle,
            chgbox_led[i].step_cnt = chgbox_led[i].up_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
        } else {
            chgbox_led[i].mode = GHGBOX_LED_MODE_OFF; //Always dark
            chgbox_led[i].down_times = 20;
            chgbox_led[i].step_cnt = chgbox_led[i].down_times - chgbox_led[i].down_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
            chgbox_led[i].bre_times = 0;
        }
        is_led_active = 1;
        chgbox_led[i].idle = 0;
        chgbox_led[i].busy = 0;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief The breathing light is all dark
   @param fade: whether to fade in
   @return None
   @note Set all lights to normally dark mode
*/
/*------------------------------------------------------------------------------------*/
void chgbox_set_led_all_off(u8 fade)
{
    u8 i;
    for (i = 0; i < CHG_LED_MAX; i++) {
        chgbox_led[i].busy = 1;

        if (fade) {
            chgbox_led[i].step_cnt = chgbox_led[i].down_times - chgbox_led[i].down_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
        } else {
            chgbox_led[i].step_cnt = 0;
            chgbox_led[i].sp_flicker = 0;
            chgbox_led[i].cur_duty = 0;
        }
        chgbox_led[i].mode = GHGBOX_LED_MODE_OFF; //Always dark
        chgbox_led[i].down_times = DOWN_TIMES_DEFAULT;
        chgbox_led[i].bre_times = 0;
        chgbox_led[i].idle = 0;
        is_led_active = 1;
        chgbox_led[i].busy = 0;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief The breathing light is all on
   @param fade: whether to fade in
   @return None
   @note Set all lights to always on mode
*/
/*------------------------------------------------------------------------------------*/
void chgbox_set_led_all_on(u8 fade)
{
    u8 i;
    for (i = 0; i < CHG_LED_MAX; i++) {
        chgbox_led[i].busy = 1;
        is_led_active = 1;
        if (fade) {
            chgbox_led[i].step_cnt = chgbox_led[i].up_times * chgbox_led[i].cur_duty / chgbox_led[i].max_duty;
        } else {
            chgbox_led[i].step_cnt = 0;
            chgbox_led[i].sp_flicker = 0;
            chgbox_led[i].cur_duty = chgbox_led[i].max_duty;
        }
        chgbox_led[i].mode = GHGBOX_LED_MODE_ON; //Always on
        chgbox_led[i].up_times = UP_TIMES_DEFAULT;
        chgbox_led[i].bre_times = 0;
        chgbox_led[i].idle = 0;
        chgbox_led[i].busy = 0;
    }
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//Hardware and software pwm driver parts (clock, duty cycle control, etc.)
//Blue light initialization
static void chg_red_led_init()
{
#if (CHG_RED_LED_IO != NO_CONFIG_PORT)
    gpio_set_die(CHG_RED_LED_IO, 1);
    gpio_set_pull_down(CHG_RED_LED_IO, 0);
    gpio_set_pull_up(CHG_RED_LED_IO, 0);
    gpio_set_die(CHG_RED_LED_IO, 0);
    gpio_set_dieh(CHG_RED_LED_IO, 0);
    //Initialize to dark state
    gpio_direction_output(CHG_RED_LED_IO, !CHG_LED_MODE);
#endif
}

//Blue light high and low level control
//on_off: 1: Output high level 0: Output low level
SEC(.chargebox_code)//Put frequently called ones in ram
static void chg_set_red_led(u8 on_off)
{
#if CHG_RED_LED_IO != NO_CONFIG_PORT
    u8 io_num;
    io_num = CHG_RED_LED_IO % 16;

#if (CHG_LED_MODE == 0)
    on_off = !on_off;
#endif

    if (on_off) {
#if(CHG_RED_LED_IO <= IO_PORTA_15)
        JL_PORTA->OUT |= BIT(io_num);
#elif(CHG_RED_LED_IO <= IO_PORTB_15)
        JL_PORTB->OUT |= BIT(io_num);
#elif(CHG_RED_LED_IO <= IO_PORTC_15)
        JL_PORTC->OUT |= BIT(io_num);
#elif(CHG_RED_LED_IO <= IO_PORTD_07)
        JL_PORTD->OUT |= BIT(io_num);
#elif(CHG_RED_LED_IO == IO_PORT_DP)
        JL_USB_IO->CON0 |= BIT(0);
#elif(CHG_RED_LED_IO == IO_PORT_DM)
        JL_USB_IO->CON0 |= BIT(1);
#endif
    } else {
#if(CHG_RED_LED_IO <= IO_PORTA_15)
        JL_PORTA->OUT &= ~BIT(io_num);
#elif(CHG_RED_LED_IO <= IO_PORTB_15)
        JL_PORTB->OUT &= ~BIT(io_num);
#elif(CHG_RED_LED_IO <= IO_PORTC_15)
        JL_PORTC->OUT &= ~BIT(io_num);
#elif(CHG_RED_LED_IO <= IO_PORTD_07)
        JL_PORTD->OUT &= ~BIT(io_num);
#elif(CHG_RED_LED_IO == IO_PORT_DP)
        JL_USB_IO->CON0 &= ~BIT(0);
#elif(CHG_RED_LED_IO == IO_PORT_DM)
        JL_USB_IO->CON0 &= ~BIT(1);
#endif
    }
#endif
}

//Green light initialization
static void chg_green_led_init()
{
#if (CHG_GREEN_LED_IO != NO_CONFIG_PORT)
    gpio_set_die(CHG_GREEN_LED_IO, 1);
    gpio_set_pull_down(CHG_GREEN_LED_IO, 0);
    gpio_set_pull_up(CHG_GREEN_LED_IO, 0);
    gpio_set_die(CHG_GREEN_LED_IO, 0);
    gpio_set_dieh(CHG_GREEN_LED_IO, 0);
    //Initialize to dark state
    gpio_direction_output(CHG_GREEN_LED_IO, !CHG_LED_MODE);
#endif
}

//Green light high and low level control
//on_off: 1: Output high level 0: Output low level
SEC(.chargebox_code)//Put frequently called ones in ram
static void chg_set_green_led(u8 on_off)
{
#if (CHG_GREEN_LED_IO != NO_CONFIG_PORT)
    u8 io_num;
    io_num = CHG_GREEN_LED_IO % 16;

#if (CHG_LED_MODE == 0)
    on_off = !on_off;
#endif

    if (on_off) {
#if(CHG_GREEN_LED_IO <= IO_PORTA_15)
        JL_PORTA->OUT |= BIT(io_num);
#elif(CHG_GREEN_LED_IO <= IO_PORTB_15)
        JL_PORTB->OUT |= BIT(io_num);
#elif(CHG_GREEN_LED_IO <= IO_PORTC_15)
        JL_PORTC->OUT |= BIT(io_num);
#elif(CHG_GREEN_LED_IO <= IO_PORTD_07)
        JL_PORTD->OUT |= BIT(io_num);
#elif(CHG_GREEN_LED_IO == IO_PORT_DP)
        JL_USB_IO->CON0 |= BIT(0);
#elif(CHG_GREEN_LED_IO == IO_PORT_DM)
        JL_USB_IO->CON0 |= BIT(1);
#endif

    } else {
#if(CHG_GREEN_LED_IO <= IO_PORTA_15)
        JL_PORTA->OUT &= ~BIT(io_num);
#elif(CHG_GREEN_LED_IO <= IO_PORTB_15)
        JL_PORTB->OUT &= ~BIT(io_num);
#elif(CHG_GREEN_LED_IO <= IO_PORTC_15)
        JL_PORTC->OUT &= ~BIT(io_num);
#elif(CHG_GREEN_LED_IO <= IO_PORTD_07)
        JL_PORTD->OUT &= ~BIT(io_num);
#elif(CHG_GREEN_LED_IO == IO_PORT_DP)
        JL_USB_IO->CON0 &= ~BIT(0);
#elif(CHG_GREEN_LED_IO == IO_PORT_DM)
        JL_USB_IO->CON0 &= ~BIT(1);
#endif
    }
#endif
}

//Blue light initialization
static void chg_blue_led_init()
{
#if (CHG_BLUE_LED_IO != NO_CONFIG_PORT)
    gpio_set_die(CHG_BLUE_LED_IO, 1);
    gpio_set_pull_down(CHG_BLUE_LED_IO, 0);
    gpio_set_pull_up(CHG_BLUE_LED_IO, 0);
    gpio_direction_output(CHG_BLUE_LED_IO, 0);
    gpio_set_die(CHG_BLUE_LED_IO, 0);
    gpio_set_dieh(CHG_BLUE_LED_IO, 0);
    //Initialize to dark state
    gpio_direction_output(CHG_BLUE_LED_IO, !CHG_LED_MODE);
#endif
}

//Blue light high and low level control
//on_off: 1: Output high level 0: Output low level
SEC(.chargebox_code)
static void chg_set_blue_led(u8 on_off)
{
#if (CHG_BLUE_LED_IO != NO_CONFIG_PORT)
    u8 io_num;
    io_num = CHG_BLUE_LED_IO % 16;

#if (CHG_LED_MODE == 0)
    on_off = !on_off;
#endif

    if (on_off) {
#if(CHG_BLUE_LED_IO <= IO_PORTA_15)
        JL_PORTA->OUT |= BIT(io_num);
#elif(CHG_BLUE_LED_IO <= IO_PORTB_15)
        JL_PORTB->OUT |= BIT(io_num);
#elif(CHG_BLUE_LED_IO <= IO_PORTC_15)
        JL_PORTC->OUT |= BIT(io_num);
#elif(CHG_BLUE_LED_IO <= IO_PORTD_07)
        JL_PORTD->OUT |= BIT(io_num);
#elif(CHG_BLUE_LED_IO == IO_PORT_DP)
        JL_USB_IO->CON0 |= BIT(0);
#elif(CHG_BLUE_LED_IO == IO_PORT_DM)
        JL_USB_IO->CON0 |= BIT(1);
#endif
    } else {
#if(CHG_BLUE_LED_IO <= IO_PORTA_15)
        JL_PORTA->OUT &= ~BIT(io_num);
#elif(CHG_BLUE_LED_IO <= IO_PORTB_15)
        JL_PORTB->OUT &= ~BIT(io_num);
#elif(CHG_BLUE_LED_IO <= IO_PORTC_15)
        JL_PORTC->OUT &= ~BIT(io_num);
#elif(CHG_BLUE_LED_IO <= IO_PORTD_07)
        JL_PORTD->OUT &= ~BIT(io_num);
#elif(CHG_BLUE_LED_IO == IO_PORT_DP)
        JL_USB_IO->CON0 &= ~BIT(0);
#elif(CHG_BLUE_LED_IO == IO_PORT_DM)
        JL_USB_IO->CON0 &= ~BIT(1);
#endif
    }
#endif
}

/*------------------------------------------------------------------------------------*/
/**@brief Breathing light duty cycle control
   @param i: lamp serial number
   @return None
   @note Control the duty cycle according to modes such as always bright, always dark, breathing, etc.
*/
/*------------------------------------------------------------------------------------*/
SEC(.chargebox_code)
static u8 soft_pwm_led_ctrl(u8 i)
{
    u8 ret = 0;
    switch (chgbox_led[i].mode) {
    case GHGBOX_LED_MODE_ON: //Always on
        if (chgbox_led[i].sp_flicker) { //Darken (including two processes of fade + dark)
            if (chgbox_led[i].cur_duty > 0) {
                chgbox_led[i].step_cnt++;
                if (chgbox_led[i].step_cnt >= chgbox_led[i].down_times) {
                    chgbox_led[i].step_cnt = 0;
                    chgbox_led[i].cur_duty  = 0;
                } else {
                    chgbox_led[i].cur_duty = (chgbox_led[i].down_times - chgbox_led[i].step_cnt) * chgbox_led[i].max_duty / chgbox_led[i].down_times;
                }
            } else {
                if (chgbox_led[i].sp_flicker_cnt) { //duration of darkness
                    chgbox_led[i].sp_flicker_cnt--;
                    if (chgbox_led[i].sp_flicker_cnt == 0) {
                        chgbox_led[i].sp_flicker = 0; //End the darkening process
                    }
                }
            }
        } else if (chgbox_led[i].cur_duty < chgbox_led[i].max_duty) {
            chgbox_led[i].step_cnt++;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].up_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].cur_duty  = chgbox_led[i].max_duty;
            } else {
                //In order to avoid sudden changes in the light, cnt is calculated based on the brightness before the change.
                chgbox_led[i].cur_duty = chgbox_led[i].step_cnt * chgbox_led[i].max_duty / chgbox_led[i].up_times;
            }
        }
        break;
    case GHGBOX_LED_MODE_OFF://Always dark
        if (chgbox_led[i].sp_flicker) { //Light it up
            if (chgbox_led[i].cur_duty < chgbox_led[i].max_duty) {
                chgbox_led[i].step_cnt++;
                if (chgbox_led[i].step_cnt >= chgbox_led[i].up_times) {
                    chgbox_led[i].step_cnt = 0;
                    chgbox_led[i].cur_duty  = chgbox_led[i].max_duty;
                } else {
                    //In order to avoid sudden changes in the light, cnt is calculated based on the brightness before the change.
                    chgbox_led[i].cur_duty = chgbox_led[i].step_cnt * chgbox_led[i].max_duty / chgbox_led[i].up_times;
                }
            } else {
                if (chgbox_led[i].sp_flicker_cnt) { //duration of light
                    chgbox_led[i].sp_flicker_cnt--;
                    if (chgbox_led[i].sp_flicker_cnt == 0) {
                        chgbox_led[i].sp_flicker = 0; //End the lighting process
                    }
                }
            }
        } else if (chgbox_led[i].cur_duty > 0) {
            chgbox_led[i].step_cnt++;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].down_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].cur_duty  = 0;
            } else {
                //In order to avoid sudden changes in the light, cnt is calculated based on the brightness before the change.
                chgbox_led[i].cur_duty = (chgbox_led[i].down_times - chgbox_led[i].step_cnt) * chgbox_led[i].max_duty / chgbox_led[i].down_times;
            }
        } else {
            ret = 1;
        }
        break;
    case GHGBOX_LED_MODE_BRE://Breathing light mode
        if (chgbox_led[i].bre_times == 0) {
            ret = 1;
            break;
        }

        if (chgbox_led[i].step == SOFT_LED_STEP_UP) {
            chgbox_led[i].step_cnt++;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].up_times) { //End of current segment
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].step++; //Go to next step
            } else {
                chgbox_led[i].cur_duty = chgbox_led[i].step_cnt * chgbox_led[i].max_duty / chgbox_led[i].up_times;
            }
        } else if (chgbox_led[i].step == SOFT_LED_STEP_LIGHT) {
            chgbox_led[i].step_cnt++;
            chgbox_led[i].cur_duty = chgbox_led[i].max_duty;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].light_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].step++;
            }
        } else if (chgbox_led[i].step == SOFT_LED_STEP_DOWN) {
            chgbox_led[i].step_cnt++;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].down_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].step++;
            } else {
                chgbox_led[i].cur_duty = (chgbox_led[i].down_times - chgbox_led[i].step_cnt) * chgbox_led[i].max_duty / chgbox_led[i].down_times;
            }
        } else if (chgbox_led[i].step == SOFT_LED_STEP_DARK) {
            chgbox_led[i].step_cnt++;
            chgbox_led[i].cur_duty = 0;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].dark_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].step = 0;    //Start again with the next breath
                if (chgbox_led[i].bre_times != 0xffff) { //acyclic
                    chgbox_led[i].bre_times--; //Respiration count decreases
                }
            }
        }
        break;
    case CHGBOX_LED_MODE_FLASH:
        if (chgbox_led[i].bre_times == 0) {
            ret = 1;
            break;
        }
        if (chgbox_led[i].step == SOFT_LED_STEP_UP) {
            chgbox_led[i].cur_duty = chgbox_led[i].max_duty;
            chgbox_led[i].step_cnt++;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].up_times + chgbox_led[i].light_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].step = SOFT_LED_STEP_DOWN;
            }
        } else if (chgbox_led[i].step == SOFT_LED_STEP_DOWN) {
            chgbox_led[i].cur_duty = 0;
            chgbox_led[i].step_cnt++;
            if (chgbox_led[i].step_cnt >= chgbox_led[i].down_times + chgbox_led[i].dark_times) {
                chgbox_led[i].step_cnt = 0;
                chgbox_led[i].step = SOFT_LED_STEP_UP;
                if (chgbox_led[i].bre_times != 0xffff) { //acyclic
                    chgbox_led[i].bre_times--; //Decreasing times
                }
            }
        } else {
            chgbox_led[i].bre_times = 0;
            chgbox_led[i].cur_duty = 0;
        }
        break;
    }
    return ret;
}

#define TIMER_USE_MC_PWM        0
#if TIMER_USE_MC_PWM == 0
#define JL_TIMERx       JL_TIMER5
#define IRQ_TIMEX_IDX   IRQ_TIME5_IDX
#define TIMERX_IOS_BIT  21
#define TIMERX_IOS_CLK  12000000
#endif

/*------------------------------------------------------------------------------------*/
/**@brief mc_clk interrupt callback
   @param None
   @return None
   @note is used to cycle all breathing lights, including light and dark control, duty cycle settings, etc.
*/
/*------------------------------------------------------------------------------------*/
SEC(.chargebox_code)
___interrupt
void soft_pwm_led_isr(void)
{
#if TIMER_USE_MC_PWM
    JL_MCPWM->TMR0_CON |= BIT(10); //clear pending
#else
    JL_TIMERx->CON |= BIT(14);
#endif
    u8 i, led_idle = 0;

    for (i = 0; i < CHG_LED_MAX; i++) { //Cycle through all lights
        if (!chgbox_led[i].busy) {
            if (chgbox_led[i].p_cnt < (chgbox_led[i].cur_duty)) { //duty cycle
                chgbox_led[i].led_on_off(1); //Bright
            } else {
                chgbox_led[i].led_on_off(0);
            }
            chgbox_led[i].p_cnt++;
            if (chgbox_led[i].p_cnt >= SOFT_MC_PWM_MAX) { //Complete a pwm cycle
                chgbox_led[i].p_cnt = 0;
                chgbox_led[i].idle = soft_pwm_led_ctrl(i);//Duty cycle control
            }
        }
        led_idle += chgbox_led[i].idle;
    }
    if (led_idle == CHG_LED_MAX) {
        is_led_active = 0;
    }
}

#if TIMER_USE_MC_PWM
static const u32 timer_div_mc[] = {
    1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
};
#else
static const u32 timer_div_mc[] = {
    1, 4, 16, 64, 1 * 2, 4 * 2, 16 * 2, 64 * 2, 1 * 256, 4 * 256, 16 * 256, 64 * 256, 1 * 2 * 256, 4 * 2 * 256, 16 * 2 * 256, 64 * 2 * 256
};
#endif
#define MC_MAX_TIME_CNT            0x7fff
#define MC_MIN_TIME_CNT            0x10
/*------------------------------------------------------------------------------------*/
/**@brief mc_clk initialization
   @param None
   @return None
   @note initial clk, registration interrupt, MC_TIMER_UNIT_US is the time when the interrupt started, unit us
*/
/*------------------------------------------------------------------------------------*/
void mc_clk_init(void)
{
#if TIMER_USE_MC_PWM
    //br25 no mcpwm
    u32 prd_cnt;
    u8 index;

    JL_MCPWM->TMR0_CON = BIT(10); //Clear pending, clear other bits
    JL_MCPWM->MCPWM_CON0 = 0;

    for (index = 0; index < (sizeof(timer_div_mc) / sizeof(timer_div_mc[0])); index++) {
        prd_cnt = MC_TIMER_UNIT_US * (clk_get("lsb") / 1000000) / timer_div_mc[index];
        if (prd_cnt > MC_MIN_TIME_CNT && prd_cnt < MC_MAX_TIME_CNT) {
            break;
        }
    }

    JL_MCPWM->TMR0_CNT = 0;
    JL_MCPWM->TMR0_PR = prd_cnt;
    JL_MCPWM->TMR0_CON |= index << 3; //Frequency division coefficient

    request_irq(IRQ_MCTMRX_IDX, 3, soft_pwm_led_isr, 0);

    JL_MCPWM->TMR0_CON |= BIT(8);  //Allow timer overflow interrupt
    JL_MCPWM->TMR0_CON |= BIT(0);  //incremental mode

    JL_MCPWM->MCPWM_CON0 |= BIT(8); //Only turn on mc timer 0
    log_info("prd_cnt:%d,index:%d,t0:%x,MCP:%x\n", prd_cnt, index, JL_MCPWM->TMR0_CON, JL_MCPWM->MCPWM_CON0);
    log_info("lsb:%d\n", clk_get("lsb"));
#else
    u32 timer_clk;
    u32 prd_cnt;
    u8 index;
    JL_TIMERx->CON = BIT(14);
    JL_TIMERx->CNT = 0;

#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    timer_clk = TIMERX_IOS_CLK;
#else
    timer_clk = clk_get("timer");
#endif

    for (index = 0; index < (sizeof(timer_div_mc) / sizeof(timer_div_mc[0])); index++) {
        prd_cnt = MC_TIMER_UNIT_US * (timer_clk / 1000000) / timer_div_mc[index];
        if (prd_cnt > MC_MIN_TIME_CNT && prd_cnt < MC_MAX_TIME_CNT) {
            break;
        }
    }
    //Initialize timer
    request_irq(IRQ_TIMEX_IDX, 3, soft_pwm_led_isr, 0);
    JL_TIMERx->PRD = prd_cnt;
#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    JL_IOMAP->CON0 |= BIT(TIMERX_IOS_BIT);
    JL_TIMERx->CON = (index << 4) | BIT(0) | BIT(2);//The provincial crystal oscillator uses pll12m as the clock source.
#else
    JL_TIMERx->CON = (index << 4) | (0b10 << 2) | (0b01 << 0);//Osc clock
#endif
#endif
}

/*------------------------------------------------------------------------------------*/
/**@brief led breathing light initialization
   @param None
   @return None
   @note Initialize each LED: fade, bright, fade, dark, maximum brightness, corresponding to the initialization of IO. Initialization of mc_clk, used for
             controlpwm
*/
/*-----------------------------------------------------------------------------------*/
void chgbox_led_init(void)
{
    u8 i;
    for (i = 0; i < CHG_LED_MAX; i++) { //Cycle through all lights
        memset(&chgbox_led[i], 0x0, sizeof(CHG_SOFT_PWM_LED));
        chgbox_led[i].up_times = UP_TIMES_DEFAULT;
        chgbox_led[i].light_times = 100;
        chgbox_led[i].down_times = DOWN_TIMES_DEFAULT;
        chgbox_led[i].dark_times = 10;
        chgbox_led[i].bre_times = 0;

        //The initialization can be modified as needed, but the initialization and lighting must be registered.
        if (i == CHG_LED_RED) {
            chgbox_led[i].led_on_off = chg_set_red_led;
            chgbox_led[i].led_init = chg_red_led_init;
            chgbox_led[i].max_duty = SOFT_MC_PWM_MAX * BRIGHTNESS_MAX / 100;
            chgbox_led[i].mode = GHGBOX_LED_MODE_OFF;
        } else if (i == CHG_LED_GREEN) {
            chgbox_led[i].led_on_off = chg_set_green_led;
            chgbox_led[i].led_init = chg_green_led_init;
            chgbox_led[i].max_duty = SOFT_MC_PWM_MAX * BRIGHTNESS_MAX / 100;
            chgbox_led[i].mode = GHGBOX_LED_MODE_OFF;
        } else if (i == CHG_LED_BLUE) {
            chgbox_led[i].led_on_off = chg_set_blue_led;
            chgbox_led[i].led_init = chg_blue_led_init;
            chgbox_led[i].max_duty = SOFT_MC_PWM_MAX * BRIGHTNESS_MAX / 100;
            chgbox_led[i].mode = GHGBOX_LED_MODE_OFF;
        }
        chgbox_led[i].led_init();
    }
    mc_clk_init();
}

#endif

#endif
