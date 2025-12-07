#include "typedef.h"
#include "asm/pwm_led.h"
#include "system/includes.h"
#include "chgbox_ctrl.h"
#include "chargeIc_manage.h"
#include "chgbox_ui.h"
#include "app_config.h"

//Use pemled push lights to support low power consumption

#if (TCFG_CHARGE_BOX_ENABLE)

#define LOG_TAG_CONST       APP_CHGBOX
#define LOG_TAG             "[CHGBOXUI]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

#if (TCFG_CHARGE_BOX_UI_ENABLE && TCFG_CHGBOX_UI_PWMLED)

#define CFG_LED_LIGHT						200  	//10 ~ 500, the larger the value, the higher the brightness

#define CFG_SINGLE_FAST_FLASH_FREQ			500		//LED individual fast flashing speed, one flash per ms (100 ~ 1000)
#define CFG_SINGLE_FAST_LIGHT_TIME 			150  	//The duration of a single light flashing light, unit ms

#define CFG_SINGLE_SLOW_FLASH_FREQ			1000	//LED slow flash speed alone, flash once per ms (1000 ~ 20000)
#define CFG_SINGLE_SLOW_LIGHT_TIME 			300  	//Single light slow flash light duration, unit ms
/***************** When LED0/LED1 individually flashes every 5S, the parameters can be adjusted ********************/
#define CFG_LED_5S_FLASH_LIGHT_TIME			100		//LED 5S duration when the light is on when flashing, unit ms
/***************** Breathing mode configuration parameters, adjustable parameters ********************/
#define CFG_LED_SLOW_BREATH_TIME			1000	//Breathing time off->on->off, unit ms
#define CFG_LED_FAST_BREATH_TIME			500		//Breathing time off->on->off, unit ms
#define CFG_LED_BREATH_BRIGHT 				300		//Breath brightness, range: 0 ~ 500
#define CFG_LED_BREATH_BLINK_TIME 			100		//Light off delay, unit ms

const pwm_led_on_para pwm_led_on_para_table[] = {
    /*
    u16 led0_bright;//led0_bright, LED0 brightness: 0 ~ 500
    u16 led1_bright;//led1_bright, LED1 brightness: 0 ~ 500
    */
    {CFG_LED_LIGHT, CFG_LED_LIGHT},//Pwm led on	Bright
};

const pwm_led_one_flash_para pwm_led_one_flash_para_table[] = {
    /*
    u16 led0_bright;//led0_bright: led0 brightness (0 ~ 500),
    u16 led1_bright;//led1_bright: led1 brightness (0 ~ 500),
    u32 period;//period: flashing period (ms), how many ms it takes to flash (100 ~ 20000), 100ms -20S,
    u32 start_light_time;//start_light_time: The time when the light starts to turn on in the cycle, -1: The light turns on at the end of the cycle, fill in -1 by default,
    u32 light_time;//light_time: light duration,
    */
    {CFG_LED_LIGHT, CFG_LED_LIGHT, CFG_SINGLE_SLOW_FLASH_FREQ, -1, CFG_SINGLE_SLOW_LIGHT_TIME},//PWM_LED_SLOW_FLASH slow flash
    {CFG_LED_LIGHT, CFG_LED_LIGHT, CFG_SINGLE_FAST_FLASH_FREQ, -1, CFG_SINGLE_FAST_LIGHT_TIME},//PWM_LED_FAST_FLASH flash
    {CFG_LED_LIGHT, CFG_LED_LIGHT, 5000, 10, CFG_LED_5S_FLASH_LIGHT_TIME},//PWM_LED_ONE_FLASH_5S Flashes once for 5 seconds
};

const pwm_led_double_flash_para pwm_led_double_flash_para_table[] = {
    /*
    u16 led0_bright;//led0_bright: led0 brightness,
    u16 led1_bright;//led1_bright: led1 brightness,
    u32 period;//period: flashing period (ms), how many ms it takes to flash
    u32 first_light_time;//first_light_time: the duration of the first light,
    u32 gap_time;//gap_time: the time interval between two lights,
    u32 second_light_time;//second_light_time: second light duration,
    */
    {CFG_LED_LIGHT, CFG_LED_LIGHT, 5000, 100, 200, 100}, //Pwm led double flash 5 s flash twice in 5 seconds
};

const pwm_led_breathe_para pwm_led_breathe_para_table[] = {
    /*
    u16 breathe_time;//breathe_time: breathing cycle (off->brightest->off), setting range: more than 500ms;
    u16 led0_bright;//led0_bright: led0 breathes to the brightest brightness (0 ~ 500);
    u16 led1_bright;//led1_bright: led1 breathes to the brightest brightness (0 ~ 500);
    u32 led0_light_delay_time;//led0_light_delay_time: led0 maximum brightness delay (0 ~ 100ms);
    u32 led1_light_delay_time;//led1_light_delay_time: led1 maximum brightness delay (0 ~ 100ms);
    u32 led_blink_delay_time;//led_blink_delay_time: led0 and led1 light off delay (0 ~ 20000ms), 0 ~ 20S;
    */
    {CFG_LED_SLOW_BREATH_TIME, CFG_LED_BREATH_BRIGHT, CFG_LED_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME},//PWM_LED_BREATHE slow breathing light mode
    {CFG_LED_FAST_BREATH_TIME, CFG_LED_BREATH_BRIGHT, CFG_LED_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME},//PWM_LED_BREATHE fast breathing light mode
};

static void chgbox_led_set_enable(u8 gpio)
{
    gpio_set_pull_up(gpio, 1);
    gpio_set_pull_down(gpio, 1);
    gpio_set_die(gpio, 1);
    gpio_set_output_value(gpio, 1);
    gpio_set_direction(gpio, 0);
}

static void chgbox_led_set_disable(u8 gpio)
{
    gpio_set_pull_down(gpio, 0);
    gpio_set_pull_up(gpio, 0);
    gpio_direction_input(gpio);
}

static void chgbox_ui_mode_set(u8 display, u8 sub)
{
    pwm_led_para para = {0};
    if (display == PWM_LED_NULL) {
        return;
    }
    switch (display) {
//The light is always off
    case PWM_LED0_OFF:
        break;
//Tojosuke
    case PWM_LED0_ON:
        para.on = pwm_led_on_para_table[0];
        break;

//Single light single flash
    case PWM_LED0_SLOW_FLASH:
        para.one_flash = pwm_led_one_flash_para_table[0];
        break;
    case PWM_LED0_FAST_FLASH:
        para.one_flash = pwm_led_one_flash_para_table[1];
        break;
    case PWM_LED0_ONE_FLASH_5S:
        para.one_flash = pwm_led_one_flash_para_table[2];
        break;

//Single light double flash
    case PWM_LED0_DOUBLE_FLASH_5S:
        para.double_flash = pwm_led_double_flash_para_table[0];
        break;

//breathing pattern
    case PWM_LED0_BREATHE:
        para.breathe = pwm_led_breathe_para_table[sub];
        break;
    }
    pwm_led_mode_set_with_para(display, para);
}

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
    chgbox_led_set_disable(CHG_RED_LED_IO);
    chgbox_led_set_disable(CHG_GREEN_LED_IO);
    chgbox_led_set_disable(CHG_BLUE_LED_IO);
    if (on_off) {
        chgbox_ui_mode_set(PWM_LED0_ON, 0);
    } else {
        chgbox_ui_mode_set(PWM_LED0_OFF, 0);
    }
    switch (led_type) {
    case CHG_LED_RED:
        chgbox_led_set_enable(CHG_RED_LED_IO);
        break;
    case CHG_LED_GREEN:
        chgbox_led_set_enable(CHG_GREEN_LED_IO);
        break;
    case CHG_LED_BLUE:
        chgbox_led_set_enable(CHG_BLUE_LED_IO);
        break;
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
    chgbox_led_set_disable(CHG_RED_LED_IO);
    chgbox_led_set_disable(CHG_GREEN_LED_IO);
    chgbox_led_set_disable(CHG_BLUE_LED_IO);
    if (is_bre) {
        if (speed_mode == LED_FLASH_FAST) {
            chgbox_ui_mode_set(PWM_LED0_BREATHE, 1);
        } else {
            chgbox_ui_mode_set(PWM_LED0_BREATHE, 0);
        }
    } else {
        if (speed_mode == LED_FLASH_FAST) {
            chgbox_ui_mode_set(PWM_LED0_FAST_FLASH, 0);
        } else {
            chgbox_ui_mode_set(PWM_LED0_SLOW_FLASH, 0);
        }
    }
    switch (led_type) {
    case CHG_LED_RED:
        chgbox_led_set_enable(CHG_RED_LED_IO);
        break;
    case CHG_LED_GREEN:
        chgbox_led_set_enable(CHG_GREEN_LED_IO);
        break;
    case CHG_LED_BLUE:
        chgbox_led_set_enable(CHG_BLUE_LED_IO);
        break;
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
    chgbox_led_set_disable(CHG_RED_LED_IO);
    chgbox_led_set_disable(CHG_GREEN_LED_IO);
    chgbox_led_set_disable(CHG_BLUE_LED_IO);
    chgbox_ui_mode_set(PWM_LED0_OFF, 0);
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
    chgbox_led_set_disable(CHG_RED_LED_IO);
    chgbox_led_set_disable(CHG_GREEN_LED_IO);
    chgbox_led_set_disable(CHG_BLUE_LED_IO);
    chgbox_ui_mode_set(PWM_LED0_ON, 0);
    chgbox_led_set_enable(CHG_RED_LED_IO);
    chgbox_led_set_enable(CHG_GREEN_LED_IO);
    chgbox_led_set_enable(CHG_BLUE_LED_IO);
}

/*------------------------------------------------------------------------------------*/
/**@brief led breathing light initialization
   @param None
   @return None
   @note Initialize each LED: fade, bright, fade, dark, maximum brightness, corresponding to the initialization of IO. Initialization of mc_clk, used for
             controlpwm
*/
/*-----------------------------------------------------------------------------------*/
extern const struct led_platform_data chgbox_pwm_led_data;
void chgbox_led_init(void)
{
    chgbox_led_set_disable(CHG_RED_LED_IO);
    chgbox_led_set_disable(CHG_GREEN_LED_IO);
    chgbox_led_set_disable(CHG_BLUE_LED_IO);
    pwm_led_init(&chgbox_pwm_led_data);
}

#endif

#endif




