#ifndef _PWM_LED_H_
#define _PWM_LED_H_

/*******************************************************************
*This file is the interface header file for LED light configuration
*
*Agreement:
*1) The two lights are connected with single IO and double LED;
*2)LED0: RLED, blue, low level light;
*3)LED1: BLED, red, high level light;
*********************************************************************/

// The effects achieved by LED are:
// 1. Both LEDs are fully lit;
// 2. The LED turns on and off individually;
// 3.LED flashes slowly and quickly individually;
// 4. The LED flashes once and twice within 5 seconds;
// 5.LED flashes quickly and slowly alternately;
// 6.LED breathes alone;
// 7.LED alternate breathing

/*
 *The following parameters can be configured for each LED effect. Please configure according to the range explained in the comments behind the parameters.
 */

#define PWM_LED_NEW_FORMAT_EN				1
#define PWM_LED_TWO_IO_SUPPORT					//Defining this macro will support two IO push light modes, which are turned off by default.
#define PWM_LED_TWO_IO_CONNECT			     0  //Two IO LED connection methods: 0->one end is connected to ground, 1->one end is connected to high

#if (!PWM_LED_NEW_FORMAT_EN)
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
#endif

enum pwm_led_clk_source {
    PWM_LED_CLK_RESERVED0,  //PWM_LED_CLK_OSC32K, no use
    PWM_LED_CLK_RC32K, 		//use
    PWM_LED_CLK_RESERVED1,  //PWM_LED_CLK_BTOSC_12M, no use
    PWM_LED_CLK_RESERVED2, 	//PWM_LED_CLK_RCLK_250K, no use
    PWM_LED_CLK_BTOSC_24M,  //use
};

enum pwm_led_mode {
    PWM_LED_MODE_START,

    PWM_LED_ALL_OFF,         		//mode1: total destruction
    PWM_LED_ALL_ON,              	//mode2: full light

    PWM_LED0_ON,             		//mode3: blue light
    PWM_LED0_OFF,            		//mode4: blue off
    PWM_LED0_SLOW_FLASH,           	//mode5: blue slow flashing
    PWM_LED0_FAST_FLASH,           	//mode6: blue flash
    PWM_LED0_DOUBLE_FLASH_5S,  		//mode7: blue light flashes twice in 5 seconds
    PWM_LED0_ONE_FLASH_5S,    		//mode8: blue light flashes once for 5 seconds

    PWM_LED1_ON,             		//mode9: red and bright
    PWM_LED1_OFF,            		//mode10: red off
    PWM_LED1_SLOW_FLASH,           	//mode11: Red flash slowly
    PWM_LED1_FAST_FLASH,            //mode12: red flash
    PWM_LED1_DOUBLE_FLASH_5S,  		//mode13: red light flashes twice in 5 seconds
    PWM_LED1_ONE_FLASH_5S,    		//mode14: red light flashes once every 5 seconds

    PWM_LED0_LED1_FAST_FLASH,   	//mode15: red and blue flashing alternately (fast flashing)
    PWM_LED0_LED1_SLOW_FLASH, 		//mode16: red and blue flashing alternately (slow flashing)

    PWM_LED0_BREATHE,				//mode17: blue light breathing light mode
    PWM_LED1_BREATHE,				//mode18: red light breathing light mode
    PWM_LED0_LED1_BREATHE,			//mode19: red and blue alternating breathing light mode

    PWM_LED_MODE_END,

    PWM_LED1_FLASH_THREE,           //Custom status cannot be set through pmd led mode
    PWM_LED0_FLASH_THREE,           //Custom status cannot be set through pmd led mode

    PWM_LED_USER_DEFINE_BEGIN = 0x50,
    PWM_LED_USER_DEFINE_MODE0,  	//User-defined mode 0:
    PWM_LED_USER_DEFINE_END,

    PWM_LED_NULL = 0xFF,
};

/**************************************************
 *		pwm led para
 * ***********************************************/
typedef struct {
    u16 led0_bright;//led0_bright, LED0 brightness: 0 ~ 500
    u16 led1_bright;//led1_bright, LED1 brightness: 0 ~ 500
} pwm_led_on_para;

typedef struct {
    u16 led0_bright;//led0_bright: led0 brightness (0 ~ 500),
    u16 led1_bright;//led1_bright: led1 brightness (0 ~ 500),
    u32 period;//period: flash period (ms), how many ms it takes to flash (100 ~ 20000), 100ms -20S,
    u32 start_light_time;//start_light_time: the time when the light starts to turn on in the cycle, -1: the last time the light turns on in the cycle, just fill in -1 by default.
    u32 light_time;//light_time: light duration,
} pwm_led_one_flash_para;

typedef struct {
    u16 led0_bright;//led0_bright: led0 brightness,
    u16 led1_bright;//led1_bright: led1 brightness,
    u32 period;//period: flashing period (ms), how many ms it takes to flash
    u32 first_light_time;//first_light_time: the duration of the first light,
    u32 gap_time;//gap_time: the time interval between two lights,
    u32 second_light_time;//second_light_time: the second lighting duration,
} pwm_led_double_flash_para;

typedef struct {
    u16 breathe_time;//breathe_time: breathing cycle (off->brightest->off), setting range: more than 500ms;
    u16 led0_bright;//led0_bright: led0 breathes to the brightest brightness (0 ~ 500);
    u16 led1_bright;//led1_bright: led1 breathes to the brightest brightness (0 ~ 500);
    u32 led0_light_delay_time;//led0_light_delay_time: led0 maximum brightness delay (0 ~ 100ms);
    u32 led1_light_delay_time;//led1_light_delay_time: led1 maximum brightness delay (0 ~ 100ms);
    u32 led_blink_delay_time;//led_blink_delay_time: LED0 and LED1 turn off delay (0 ~ 20000ms), 0 ~ 20S;
} pwm_led_breathe_para;

typedef union {
    pwm_led_on_para on;
    pwm_led_one_flash_para one_flash;
    pwm_led_double_flash_para double_flash;
    pwm_led_breathe_para breathe;
} pwm_led_para;
/**************************************************/

struct pwm_led_two_io_mode {
    u8 two_io_mode_enable;
    u8 led0_pin;
    u8 led1_pin;
};
enum led_io_mode {
    LED_ONE_IO_MODE,
    LED_TWO_IO_MODE,
};

struct one_io_cfg {
    u8 pin;
};

struct two_io_cfg {
    u8 pin0;
    u8 pin1;
};

union io_mode_cfg {
    struct one_io_cfg one_io;
    struct two_io_cfg two_io;
};

struct led_platform_data {
    enum led_io_mode io_mode;
    union io_mode_cfg io_cfg;
};

#define LED_PLATFORM_DATA_BEGIN(data) \
		const struct led_platform_data data = {

#define LED_PLATFORM_DATA_END() \
};

/*********************** LED initialization ******************************/
void pwm_led_init(const struct led_platform_data *user_data);

/********************** LED flashing mode switching **************************/
void pwm_led_mode_set(u8 fre_mode);
void pwm_led_mode_set_with_para(u8 display, pwm_led_para para);

/*****************************************************************
	LED clock source switching, support:
		PWM_LED_CLK_RC32K
		PWM_LED_CLK_BTOSC_24M
*********************************************************************/
void pwm_led_clk_set(enum pwm_led_clk_source src);

/***************** The flashing state is reset and a cycle starts again ********************/
void pwm_led_display_mode_reset(void);

/***************** Get the current flashing mode of LED *******************************/
enum pwm_led_mode pwm_led_display_mode_get(void);

/********************************************************************
	Modify the driving capability of the LED light IO port, gear range: 0 ~ 3
		0: 2.4mA (8mA mos + 120Ωres)
		1: 8mA (8mA mos)
		2: 18.4mA (24mA mos + 120Ωres)
		3: 24mA (24mA mos)
*********************************************************************/
void pwm_led_io_max_drive_set(u8 strength);

/******************* PWM module switch *************************/
void pwm_led_set_on(void);
void pwm_led_set_off(void);

/******************* Whether the PWM module is turned on ***********************/
u8 is_pwm_led_on(void);

//==================================================================================//
//@brief: Customize the single light flashing status
//@input: void
//		led_index: 0: led0, 1:led1, 2:led0 & led1 (mutual flash)
//		led0_bright, LED0 brightness: 0 ~ 500
// 		led1_bright, LED1 brightness: 0 ~ 500
// 		led1_bright: led1 brightness,
// 		period: flashing period (ms), how many ms it takes to flash,
// 		start_light_time: the time when the light starts to turn on in the cycle, -1: the last time the light turns on in the cycle
// 		light_time: light duration,
//@return: void
//@note:
//==================================================================================//
void pwm_led_one_flash_display(u8 led_index, u16 led0_bright, u16 led1_bright,
                               u32 period, u32 start_light_time, u32 light_time);

//==================================================================================//
//@brief: Customized setting of single light and double flash status
//@input:
// 		led_index: 0: led0, 1:led1, 3:led0 & led1 (mutual flash)
//		led0_bright, LED0 brightness: 0 ~ 500
// 		led1_bright, LED1 brightness: 0 ~ 500
// 		period: flashing period (ms), how many ms it takes to flash
//  	first_light_time: the duration of the first light,
// 		second_light_time: the second lighting duration,
// 		gap_time: the time interval between two lights,
//@return: void
//@note:
//==================================================================================//
void pwm_led_double_flash_display(u8 led_index, u16 led0_bright, u16 led1_bright,
                                  u32 period, u32 first_light_time, u32 gap_time, u32 second_light_time);


//==================================================================================//
//@brief: Customize breathing mode
//@input:
//		led_index: 0: led0, 1:led1, 2:led0 & led1 (interactive breathing)
//		breathe_time: breathing cycle (off->brightest->off), setting range: more than 500ms;
// 		led0_bright: led0 breathes to the brightest brightness (0 ~ 500);
// 		led1_bright: led1 breathes to the brightest brightness (0 ~ 500);
// 		led0_light_delay_time: led0 maximum brightness delay (0 ~ 100ms);
// 		led1_light_delay_time: led1 maximum brightness delay (0 ~ 100ms);
// 		led_blink_delay_time: LED0 and LED1 turn off delay (0 ~ 20000ms), 0 ~ 20S;
//@return: void
//@note:
//=================================================================================//
void pwm_led_breathe_display(u8 led_index, u16 breathe_time, u16 led0_bright, u16 led1_bright,
                             u32 led0_light_delay_time, u32 led1_light_delay_time, u32 led_blink_delay_time);

//==================================================================================//
//@brief: Register the LED cycle interrupt function, which will be called once after each LED cycle ends. You can count how many times the specified status flashes.
//@input:
//@return: void
//@note:
//==================================================================================//
void pwm_led_register_irq(void (*func)(void));


/**
 * @brief: LED always-on display settings
 * @param led_index: 0: led0, 1:led1, 3:led0 & led1
 * @param led0_bright, LED0 brightness: 0 ~ 500
 * @param led1_bright, LED1 brightness: 0 ~ 500
 *
 * @return void
 */
void _pwm_led_on_display(u8 led_index, u16 led0_bright, u16 led1_bright);

struct pwm_cycle_pattern {
    u32 cycle_ms;         //A light-on-off period generated by Pwm, unit ms
    u32 holdtime1_ms;  	  //The initial state holding time, when equal to 0, is close to the start of the pwm cycle from turning on the light.
    u32 holdtime2_ms;     //The state retention time after the first reversal, closes when equal to 0
    u32 holdtime3_ms;     //The state retention time after the second reversal is closed when it is equal to 0
    u32 holdtime4_ms;     //The state retention time after the third reversal is closed when it is equal to 0
    u16 led_L_bright;     //Low level light brightness setting
    u16 led_H_bright;     //High level light brightness setting
    u8  led_type;         //LED type 1: high brightness 0: low brightness
    u8  shift_duty;       //After every shift duty cycle, the output level is inverted and the brightness setting remains unchanged. That is to say, the pattern of the current light will be switched to one of the two other lights for periodic color change processing. When it is equal to 0, the function is turned off.
};

struct pwm_breathe_pattern {
    u32 breathe_interval; //Breathing interval, the LED is in the off state, and the first breathing action starts after a breathing interval after pwm initialization.
    u16 breathe_time;     //Breathing time (off->brightest->off), setting range: more than 500ms;
    u32 led_L_holdtime;   //The maximum brightness holding time of low-level light, breathing time -holding time = gradient time (0 ~ 100ms);
    u32 led_H_holdtime;   //High-level lamp maximum brightness holding time, breathing time-holding time = gradient time (0 ~ 100ms);
    u16 led_L_bright;     //Low level lights breathe to the brightest brightness setting (0 ~ 500);
    u16 led_H_bright;     //High level lights breathe to the brightest brightness setting (0 ~ 500);
    u8  led_type;         //LED type 1: high brightness 0: low brightness
    u8  shift_duty;       //After every shift duty cycle, the output level is inverted and the brightness setting remains unchanged. That is to say, the breathing effect of the current lamp will be switched to one of the two other lamps for periodic color change processing. When it is equal to 0, the function is turned off.
};
#endif //_PWM_LED_H_


