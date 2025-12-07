#include "ui_manage.h"
#include "asm/pwm_led.h"
#include "system/includes.h"
#include "app_config.h"
#include "user_cfg.h"

#if TCFG_PWMLED_ENABLE

#define CFG_LED0_LIGHT						100  	//10 ~ 500, the larger the value, the higher the brightness (red light)
#define CFG_LED1_LIGHT						100  	//10 ~ 500, the larger the value, the higher the brightness (blue light)

#define CFG_SINGLE_FAST_FLASH_FREQ			500		//LED individual fast flashing speed, one flash per ms (100 ~ 1000)
#define CFG_SINGLE_FAST_LIGHT_TIME 			100  	//The duration of a single light flashing light, unit ms

#define CFG_SINGLE_SLOW_FLASH_FREQ			2000	//LED slow flash speed alone, flash once per ms (1000 ~ 20000)
#define CFG_SINGLE_SLOW_LIGHT_TIME 			100  	//Single light slow flash light duration, unit ms

#define CFG_DOUBLE_FAST_FLASH_FREQ			500		//LED alternate fast flashing speed, flash once per ms (100 ~ 1000)
#define CFG_DOUBLE_SLOW_FLASH_FREQ			2000	//LED alternate slow flash speed, one flash per ms (1000 ~ 20000)

/***************** When LED0/LED1 individually flashes every 5S, the parameters can be adjusted ********************/
#define CFG_LED_5S_FLASH_LIGHT_TIME			100		//LED 5S duration when the light is on when flashing, unit ms

/***************** Breathing mode configuration parameters, adjustable parameters ********************/
#define CFG_LED_BREATH_TIME 				1000		//Breathing time off->on->off, unit ms
#define CFG_LED0_BREATH_BRIGHT 				300			//Breath brightness, range: 0 ~ 500
#define CFG_LED1_BREATH_BRIGHT 				300			//Breath brightness, range: 0 ~ 500
#define CFG_LED_BREATH_BLINK_TIME 			1000		//Light off delay, unit ms

const pwm_led_on_para pwm_led_on_para_table[] = {
    /*
    u16 led0_bright;//led0_bright, LED0 brightness: 0 ~ 500
    u16 led1_bright;//led1_bright, LED1 brightness: 0 ~ 500
    */
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT},//Pwm le d0 on LAN Liang
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT},//PWM_LED1_ON red light
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT},//Pwm led all on
    {300, 100},//demo para
};

const pwm_led_one_flash_para pwm_led_one_flash_para_table[] = {
    /*
    u16 led0_bright;//led0_bright: led0 brightness (0 ~ 500),
    u16 led1_bright;//led1_bright: led1 brightness (0 ~ 500),
    u32 period;//period: flashing period (ms), how many ms it takes to flash (100 ~ 20000), 100ms -20S,
    u32 start_light_time;//start_light_time: The time when the light starts to turn on in the cycle, -1: The light turns on at the end of the cycle, fill in -1 by default,
    u32 light_time;//light_time: light duration,
    */
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_SLOW_FLASH_FREQ, -1, CFG_SINGLE_SLOW_LIGHT_TIME},//Pwm le d0 slow flash blue slow flash
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_SLOW_FLASH_FREQ, -1, CFG_SINGLE_SLOW_LIGHT_TIME},//PWM_LED1_SLOW_FLASH red slow flash
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_FAST_FLASH_FREQ, -1, CFG_SINGLE_FAST_LIGHT_TIME},//PWM_LED0_FAST_FLASH blue flash
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_FAST_FLASH_FREQ, -1, CFG_SINGLE_FAST_LIGHT_TIME},//PWM_LED1_FAST_FLASH Red flash
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 10, CFG_LED_5S_FLASH_LIGHT_TIME},//PWM_LED0_ONE_FLASH_5S Blue light flashes once for 5 seconds
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 10, CFG_LED_5S_FLASH_LIGHT_TIME},//PWM_LED1_ONE_FLASH_5S Red light flashes once for 5 seconds
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_DOUBLE_FAST_FLASH_FREQ, -1, -1},//PWM_LED0_LED1_FAST_FLASH red and blue flashing alternately (fast flashing)
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_DOUBLE_SLOW_FLASH_FREQ, -1, -1},//PWM_LED0_LED1_SLOW_FLASH red and blue flashing alternately (slow flashing)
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
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 100, 200, 100}, //Pwm le d0 double flash 5 s blue light flashes twice in 5 seconds
    {CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 100, 200, 100}, //PWM_LED1_DOUBLE_FLASH_5S red light flashes twice in 5 seconds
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
    {CFG_LED_BREATH_TIME, CFG_LED0_BREATH_BRIGHT, CFG_LED1_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME},//PWM_LED0_BREATHE blue light breathing light mode
    {CFG_LED_BREATH_TIME, CFG_LED0_BREATH_BRIGHT, CFG_LED1_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME},//PWM_LED1_BREATHE Red light breathing light mode
    {CFG_LED_BREATH_TIME, CFG_LED0_BREATH_BRIGHT, CFG_LED1_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME},//Pwm le d0 le d1 breathe red and blue alternating breathing light mode
};

#endif
