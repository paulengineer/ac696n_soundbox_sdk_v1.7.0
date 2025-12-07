#include "generic/gpio.h"
#include "asm/includes.h"
#include "asm/pwm_led.h"
#include "system/timer.h"
#include "board_config.h"
/*******************************************************************
*Precautions when pushing the lamp:
*1) BIT(4) of PWM_CON1, the OUT_LOGIC bit must be set to 1;
*2) BIT(0) of PWM_CON1, PWM0_INV bit must be set to 0;
*3) Under the non-breathing light effect, single IO dual LED mode, the PWM_PRD_DIV register and PWM_BRI_PRD are set to the same value;
*4) In flash mode, after PWM_BRI_PRD (brightness value) is fixed, BRI_DUTY0 and BRI_DUTY1 of PWM0 must not exceed PWM_BRI_PRD;
*********************************************************************/
/* #ifdef SUPPORT_MS_EXTENSIONS */
/* #pragma bss_seg( ".pwm_led_bss") */
/* #pragma data_seg( ".pwm_led_data") */
/* #pragma const_seg( ".pwm_led_const") */
/* #pragma code_seg( ".pwm_led_code") */
/* #endif */

//#define PWM_LED_TEST_MODE //LED module test function

//#define PWM_LED_DEBUG_ENABLE

#ifdef PWM_LED_DEBUG_ENABLE
#define led_debug(fmt, ...) 	printf("[PWM_LED] "fmt, ##__VA_ARGS__)
#define led_err(fmt, ...) 		printf("[PWM_LED_ERR] "fmt, ##__VA_ARGS__)
#else
#define led_debug(...)
#define led_err(...)
#endif

//////////////////////////////////////////////////////////////
#define PWM_LED_SFR 	SFR

//========================= 0. Module switch related registers
#define LED_PWM_ENABLE 					(JL_PLED->CON0 |= BIT(0))
#define LED_PWM_DISABLE 				(JL_PLED->CON0 &= ~BIT(0))
#define IS_PWM_LED_ON    				(JL_PLED->CON0 & BIT(0))

#define RESET_PWM_CON0 					(JL_PLED->CON0 = 0)
#define RESET_PWM_CON1 					(JL_PLED->CON1 = 0)
#define RESET_PWM_CON2 					(JL_PLED->CON2 = 0)
#define RESET_PWM_CON3 					(JL_PLED->CON3 = 0)

//========================= 1. Clock setting related registers
//PWM0 CLK DIV
#define	CLK_DIV_1 			0
#define CLK_DIV_4           1
#define CLK_DIV_16          2
#define CLK_DIV_64          3

#define CLK_DIV_x2(x)       (0x04 | x)
#define CLK_DIV_x256(x)		(0x08 | x)
#define CLK_DIV_x2_x256(x)	(0x0c | x)
//SOURCE
//0:rclk(250kHz) 1:btosc(24MHz) 2:osc32k(32kHz) 3:rc32k(32kHz)
#define LED_PWM0_CLK_SEL(x)			PWM_LED_SFR(JL_PLED->CON0, 2, 2, x)
//SOURCE -- DIV  --> PWM0
//[1:0] 00:div1  01:div4  10:div16  11:div64
//[2]:  0:x1     1:x2
//[3]:  0:x1     1:x256
//DIV = [1:0] * [2] * [3]
#define LED_PWM0_CLK_DIV(x)			PWM_LED_SFR(JL_PLED->CON0, 4, 4, x)
//PWM0 -- DIV --> PWM1
//PWM_CON3[3:0] -- PWM_PRD_DIVL[7:0]  //12bit
#define LED_PWM1_CLK_DIV(x)	   	    	{do {JL_PLED->PRD_DIVL = ((x-1) & 0xFF); JL_PLED->CON3 &= ~(0xF); JL_PLED->CON3 |= (((x-1) >> 8) & 0xF);} while(0);}

//========================= 2. Brightness setting related registers
//Maximum brightness level setting
//PWM_BRI_PRDH[1:0] --PWM_BRI_PRDL[7:0] //10bit
#define LED_BRI_DUTY_CYCLE(x)			{do {JL_PLED->BRI_PRDL = (x & 0xFF); JL_PLED->BRI_PRDH = ((x >> 8) & 0x3);} while(0);}
//High level light brightness setting
#define LED_BRI_DUTY1_SET(x)			{do {JL_PLED->BRI_DUTY0L = (x & 0xFF); JL_PLED->BRI_DUTY0H = ((x >> 8) & 0x3);} while(0);}
//Low level light brightness setting
#define LED_BRI_DUTY0_SET(x)			{do {JL_PLED->BRI_DUTY1L = (x & 0xFF); JL_PLED->BRI_DUTY1H = ((x >> 8) & 0x3);} while(0);}
//Sync LED0 <--LED1 brightness
#define LED_BRI_DUTY0_SYNC1() 			{do {JL_PLED->BRI_DUTY0L = JL_PLED->BRI_DUTY1L; JL_PLED->BRI_DUTY0H = JL_PLED->BRI_DUTY1H;} while(0);}
//Sync LED1 <--LED0 brightness
#define LED_BRI_DUTY1_SYNC0() 			{do {JL_PLED->BRI_DUTY1L = JL_PLED->BRI_DUTY0L; JL_PLED->BRI_DUTY1H = JL_PLED->BRI_DUTY0H;} while(0);}


//========================= 3. Turn on and off to set the relevant registers
//Duty_cycle is fixed to 255 or set PWM_DUTY3, 8bit
//   	 	  _duty1_ _duty3_
//		      |     |         |     |
//		      |     |         |     |
//0__ __ duty0| | __ duty2| |__ __255/PWM_DUTY3

//PWM1 duty_cycle selection
#define LED_PWM1_DUTY_FIX_SET 			(JL_PLED->CON1 &= ~BIT(3))  //Fixed pw m1 period to 0x ff
#define LED_PWM1_DUTY_VARY_SET(x) 		{do {JL_PLED->CON1 |= BIT(3); JL_PLED->DUTY3 = x;} while(0);}

#define LED_PWM1_DUTY0_SET(x)			(JL_PLED->DUTY0 = x)
#define LED_PWM1_DUTY1_SET(x)			(JL_PLED->DUTY1 = x)
#define LED_PWM1_DUTY2_SET(x)			(JL_PLED->DUTY2 = x)
#define LED_PWM1_DUTY3_SET(x)			(JL_PLED->DUTY3 = x) 	//Can be set to pw m1 duty cycle
#define LED_PWM1_PRD_SEL_DIS			(JL_PLED->CON1 &= ~BIT(3))

#define LED_PWM1_PRD_SEL_EN				(JL_PLED->CON1 |= BIT(3))
#define LED_PWM1_DUTY0_EN				(JL_PLED->CON1 |= BIT(4))
#define LED_PWM1_DUTY1_EN				(JL_PLED->CON1 |= BIT(5))
#define LED_PWM1_DUTY2_EN				(JL_PLED->CON1 |= BIT(6))
#define LED_PWM1_DUTY3_EN				(JL_PLED->CON1 |= BIT(7))

#define LED_PWM1_ALL_DUTY_DIS			(JL_PLED->CON1 &= ~(0xF << 4))
#define LED_PWM1_DUTY0_DIS				(JL_PLED->CON1 &= ~BIT(4))
#define LED_PWM1_DUTY1_DIS				(JL_PLED->CON1 &= ~BIT(5))
#define LED_PWM1_DUTY2_DIS				(JL_PLED->CON1 &= ~BIT(6))
#define LED_PWM1_DUTY3_DIS				(JL_PLED->CON1 &= ~BIT(7))

//========================= 5. Output inversion related registers
//The following need to be set to fixed values
#define LED_PWM0_INV_DISABLE 			(JL_PLED->CON1 &= ~BIT(0))
#define LED_PWM1_INV_DISABLE 			(JL_PLED->CON1 &= ~BIT(1)) //The cycle starts with lights out
#define LED_PWM1_INV_ENABLE 			(JL_PLED->CON1 |= BIT(1))  //The cycle starts with the light on
#define LED_PWM_OUT_LOGIC_SET 			(JL_PLED->CON3 |= BIT(4))
//The following can be flexibly set
#define LED_PWM_OUTPUT_INV_ENABLE 		(JL_PLED->CON1 |= BIT(2))
#define LED_PWM_OUTPUT_INV_DISABLE 		(JL_PLED->CON1 &= ~BIT(2))

//========================= 6. Registers related to periodic color change
#define LED_PWM_SHIFT_DUTY_SET(x) 		PWM_LED_SFR(JL_PLED->CON2, 4, 4, x)

//========================= 7. Registers related to drive strength
#define LED_PWM_IO_MAX_DRIVE(x) 		PWM_LED_SFR(JL_PLED->CON2, 0, 2, x)

//========================= 8. Interrupt-related registers
#define LED_PWM_INT_EN 					(JL_PLED->CON3 |= BIT(5))
#define LED_PWM_INT_DIS 				(JL_PLED->CON3 &= ~BIT(5))
#define LED_PWM_CLR_PENDING 			(JL_PLED->CON3 |= BIT(6))

//========================= 9. Registers related to breathing mode
#define LED_PWM_BREATHE_ENABLE 			(JL_PLED->CON0 |= BIT(1))
#define LED_PWM_BREATHE_DISABLE 		(JL_PLED->CON0 &= ~BIT(1))
//LED breathing off delay setting, 16bit
#define LED_PWM_BREATHE_BLANK_TIME_SET(x) 	{do {LED_PWM1_DUTY2_EN; LED_PWM1_DUTY3_EN; LED_PWM1_DUTY2_SET((x & 0xFF)); LED_PWM1_DUTY3_SET((x >> 8) & 0xFF)} while(0)}
//LED breathing light (low level light) maximum brightness delay setting, 8bit
#define LED0_PWM_BREATHE_LIGHT_TIME_SET(x) 	{do {LED_PWM1_DUTY0_EN; LED_PWM1_DUTY0_SET(x)} while(0)}
//LED breathing light (high level light) maximum brightness delay setting, 8bit
#define LED1_PWM_BREATHE_LIGHT_TIME_SET(x) 	{do {LED_PWM1_DUTY1_EN; LED_PWM1_DUTY1_SET(x)} while(0)}

struct pwm_led {
    u8 init;
    u8 led_pin;
    u8 clock;
    u8 last_mode;
    const struct led_platform_data *user_data;
    //Interrupt related
    void (*pwm_led_extern_isr)(void);
    void (*pwm_led_local_isr)(void);
#ifdef PWM_LED_TWO_IO_SUPPORT
    u8 display_index;
#endif /* #ifdef PWM_LED_TWO_IO_SUPPORT */
};

typedef struct {
    pwm_led_on_para on;
    pwm_led_one_flash_para one_flash;
    pwm_led_double_flash_para double_flash;
    pwm_led_breathe_para breathe;
} pwm_led_para_t;
static pwm_led_para_t led_para;

enum _PWM0_CLK {
    PWM0_CLK_32K, //for rc normal
    //BT24M
    PWM0_CLK_46K, //24M / 512 = 46875, for normal period < 22s
    PWM0_CLK_23K, //24M / 1024 = 23437, for normal period > 22s
};

#define PWM0_RC_CLK32K_VALUE 	32000
#define PWM0_BT_CLK23K_VALUE 	23437
#define PWM0_BT_CLK46K_VALUE 	46875

#define PWM_LED_USER_DEFINE_MODE 0xFE

static struct pwm_led _led;

#define __this 		(&_led)

#define P3_CLK_CON0             0xa6
extern void p33_tx_1byte(u16 addr, u8 data0);
extern u8 p33_rx_1byte(u16 addr);
extern void set_timer_pwm_duty(JL_TIMER_TypeDef *JL_TIMERx, u32 duty);
static void _pwm_led_display_mode(u8 display);
static void _led_pwm1_duty_set(u8 duty_prd, u8 duty0, u8 duty1, u8 duty2, u8 breathe);


static void pwm_clock_set(u8 _clock)
{
    u8 clock = _clock;
    u8 clk_val = 0;

    switch (clock) {
    case PWM_LED_CLK_RC32K:
        clk_val = 1;
        break;
    case PWM_LED_CLK_BTOSC_24M:
        clk_val = 2;
        break;
    default:
        break;
    }

    P33_CON_SET(P3_CLK_CON0, 0, 2, clk_val);
    /* p33_tx_1byte(P3_CLK_CON0, clk_val); */
    __this->clock = clock;
    led_debug("clock = 0x%x, clk_val= %d, P3_CLK_CON0 = 0x%x", __this->clock, clk_val, p33_rx_1byte(P3_CLK_CON0));
}


/*
 *Pay attention to IO enable, otherwise there may be flickering before the display effect.
 *1) Set PU and PD to 1;
 *2) Set DIR and OUT to 1;
 *3) Finally set the direction to output;
 */
void led_pin_set_enable(u8 gpio)
{
    gpio_set_pull_up(gpio, 1);
    gpio_set_pull_down(gpio, 1);
    gpio_set_die(gpio, 1);

    gpio_set_output_value(gpio, 1);
    gpio_set_direction(gpio, 0);
}

//Set io to high impedance
void led_pin_set_disable(u8 disable_pin)
{
    gpio_set_pull_down(disable_pin, 0);
    gpio_set_pull_up(disable_pin, 0);
    gpio_direction_input(disable_pin);
}


___interrupt
static void pwm_led_isr_func(void)
{
    LED_PWM_CLR_PENDING;
    led_debug("led isr");
    if (__this->pwm_led_extern_isr) {
        __this->pwm_led_extern_isr();
    }
    if (__this->pwm_led_local_isr) {
        __this->pwm_led_local_isr();
    }
}

//index = 0: internal IO interrupt;
//index = 1: external registration interruption;
static void _pwm_led_register_irq(void (*func)(void), u8 index)
{
    LED_PWM_INT_DIS;
    LED_PWM_CLR_PENDING;

    if (func) {
        if (index) {
            __this->pwm_led_local_isr = func;
        } else {
            __this->pwm_led_extern_isr = func;
        }
        request_irq(IRQ_PWM_LED_IDX, 1, pwm_led_isr_func, 0);
        LED_PWM_INT_EN;
    }
}


static void _pwm_led_close_irq(void)
{
    __this->pwm_led_extern_isr = NULL;
    __this->pwm_led_local_isr = NULL;
    LED_PWM_INT_DIS;
}

void pwm_led_init(const struct led_platform_data *user_data)
{
    led_debug("pwm led init ...");

    memset(__this, 0, sizeof(struct pwm_led));

    LED_PWM_DISABLE;
    LED_PWM_BREATHE_DISABLE;  //Breathing light enable bit

    RESET_PWM_CON0;
    RESET_PWM_CON1;
    RESET_PWM_CON2;
    RESET_PWM_CON3;

    LED_PWM_OUT_LOGIC_SET;
    LED_PWM_CLR_PENDING;

#if(defined(TCFG_LOWPOWER_OSC_TYPE) && TCFG_LOWPOWER_OSC_TYPE == OSC_TYPE_LRC)
    pwm_clock_set(PWM_LED_CLK_RC32K);
#else
    pwm_clock_set(PWM_LED_CLK_BTOSC_24M);
#endif

    if (user_data->io_mode == LED_ONE_IO_MODE) {
        __this->led_pin = user_data->io_cfg.one_io.pin;
        led_pin_set_enable(user_data->io_cfg.one_io.pin);  //One io pushes two lights
    }

    __this->user_data = user_data;
    __this->last_mode = PWM_LED_ALL_OFF;

    __this->init = 1;
}


void log_pwm_led_info()
{
    led_debug("======== PWM LED CONFIG ======");
    led_debug("P3_CLK_CON0 	= 0x%x", p33_rx_1byte(P3_CLK_CON0));
    led_debug("PWM_CON0 	= 0x%x", JL_PLED->CON0);
    led_debug("PWM_CON1 	= 0x%x", JL_PLED->CON1);
    led_debug("PWM_CON2 	= 0x%x", JL_PLED->CON2);
    led_debug("PWM_CON3 	= 0x%x", JL_PLED->CON3);
    led_debug("PRD_DIVL     = 0x%x", JL_PLED->PRD_DIVL);

    led_debug("BRI_PRDL      = 0x%x", JL_PLED->BRI_PRDL);
    led_debug("BRI_PRDH      = 0x%x", JL_PLED->BRI_PRDH);

    led_debug("BRI_DUTY0L    = 0x%x", JL_PLED->BRI_DUTY0L);
    led_debug("BRI_DUTY0H    = 0x%x", JL_PLED->BRI_DUTY0H);

    led_debug("BRI_DUTY1L    = 0x%x", JL_PLED->BRI_DUTY1L);
    led_debug("BRI_DUTY1H    = 0x%x", JL_PLED->BRI_DUTY1H);

    led_debug("PWM1_DUTY0    = 0x%x", JL_PLED->DUTY0);
    led_debug("PWM1_DUTY1    = 0x%x", JL_PLED->DUTY1);
    led_debug("PWM1_DUTY2    = 0x%x", JL_PLED->DUTY2);
    led_debug("PWM1_DUTY3    = 0x%x", JL_PLED->DUTY3);
}


/**
 * @brief: pwm0 clock settings
 *Default RC = 32K,
 *Breathing BT24M = 93750Hz
 *Ordinary BT24M = 46875Hz/23437Hz
 *
 * @param: clk0
 * @return int
 */
static int _led_pwm0_clk_set(enum _PWM0_CLK clk0)
{
    u8 pwm0_clk_div_val = 0;

    if (__this->clock == PWM_LED_CLK_RC32K) {
        if (clk0 != PWM0_CLK_32K) {
            return -1;
        }
        pwm0_clk_div_val = CLK_DIV_1;  		//RC32k div 1 = 32k
    } else {
#if CONFIG_FPGA_ENABLE
        //12M
        if (clk0 == PWM0_CLK_46K) {
            pwm0_clk_div_val = CLK_DIV_x256(CLK_DIV_1);  //12M div 256 = 46875Hz
        } else if (clk0 == PWM0_CLK_23K) {
            pwm0_clk_div_val = CLK_DIV_x256(CLK_DIV_x2(CLK_DIV_1));  //12M div 512 = 23437Hz
        } else {
            return -1;
        }
#else
        if (clk0 == PWM0_CLK_46K) {
            pwm0_clk_div_val = CLK_DIV_x256(CLK_DIV_x2(CLK_DIV_1));  //24M div 512 = 46875Hz
        } else if (clk0 == PWM0_CLK_23K) {
            pwm0_clk_div_val = CLK_DIV_x256(CLK_DIV_4);  //24M div 1024 = 23437Hz
        } else {
            return -1;
        }
#endif /* #if CONFIG_FPGA_ENABLE */
    }

    LED_PWM0_CLK_DIV(pwm0_clk_div_val);

    return 0;
}



static void led_pwm_pre_set()
{
    LED_PWM_DISABLE;
    LED_PWM_BREATHE_DISABLE;
}


#ifdef PWM_LED_TWO_IO_SUPPORT

static void _change_io_display(void)
{
    u8 disable_pin = 0;
    u8 enable_pin = 0;
    if (__this->display_index == 0) {
        enable_pin = __this->user_data->io_cfg.two_io.pin1;
        disable_pin = __this->user_data->io_cfg.two_io.pin0;
        __this->display_index = 1;
    } else {
        enable_pin = __this->user_data->io_cfg.two_io.pin0;
        disable_pin = __this->user_data->io_cfg.two_io.pin1;
        __this->display_index = 0;
    }

    led_pin_set_disable(disable_pin);
    led_pin_set_enable(enable_pin);
}

static void pwm_led_two_io_mode_display(u8 display)
{
    u8 change_mode = 0;
    u8 isr_mode = 0;

    led_pin_set_disable(__this->user_data->io_cfg.two_io.pin0);
    led_pin_set_disable(__this->user_data->io_cfg.two_io.pin1);

#if (PWM_LED_TWO_IO_CONNECT == 0)
    switch (display) {
    case PWM_LED_ALL_OFF:
    case PWM_LED0_OFF:
    case PWM_LED1_OFF:
        _pwm_led_display_mode(PWM_LED_ALL_OFF);
        break;

    case PWM_LED1_ON:
    case PWM_LED1_SLOW_FLASH:
    case PWM_LED1_FAST_FLASH:
    case PWM_LED1_ONE_FLASH_5S:
    case PWM_LED1_DOUBLE_FLASH_5S:
    case PWM_LED1_BREATHE:
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin1);
        _pwm_led_display_mode(display);
        break;

    case PWM_LED0_ON:
        change_mode = PWM_LED1_ON;
        break;
    case PWM_LED0_SLOW_FLASH:
        change_mode = PWM_LED1_SLOW_FLASH;
        break;
    case PWM_LED0_FAST_FLASH:
        change_mode = PWM_LED1_FAST_FLASH;
        break;
    case PWM_LED0_ONE_FLASH_5S:
        change_mode = PWM_LED1_ONE_FLASH_5S;
        break;
    case PWM_LED0_DOUBLE_FLASH_5S:
        change_mode = PWM_LED1_DOUBLE_FLASH_5S;
        break;
    case PWM_LED0_BREATHE:
        change_mode = PWM_LED1_BREATHE;
        break;
    case PWM_LED_ALL_ON:
        _pwm_led_display_mode(PWM_LED1_ON);
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin1);
        break;
/////////////

//Double lights flashing each other
    case PWM_LED0_LED1_FAST_FLASH: //Use interruption lights
        isr_mode = PWM_LED1_FAST_FLASH;
        break;
    case PWM_LED0_LED1_SLOW_FLASH:
        isr_mode = PWM_LED1_SLOW_FLASH;
        break;
//breathing pattern
    case PWM_LED0_LED1_BREATHE: //Use interruption lights
        isr_mode = PWM_LED1_BREATHE;
        break;

    default:
        break;
    }
    if (change_mode) {
        _pwm_led_display_mode(change_mode);
        LED_PWM_DISABLE;
        LED_BRI_DUTY1_SYNC0();
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        LED_PWM_ENABLE;
    }
    if (isr_mode) {
        _pwm_led_display_mode(isr_mode);
        _led_pwm1_duty_set(0xFF, 2, 0, 0, 0); //fill the entire cycle
        _pwm_led_register_irq(_change_io_display, 0);
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        __this->display_index = 0;
    }
#else
    switch (display) {
    case PWM_LED_ALL_OFF:
    case PWM_LED0_OFF:
    case PWM_LED1_OFF:
        _pwm_led_display_mode(PWM_LED_ALL_OFF);
        break;

    case PWM_LED0_ON:
    case PWM_LED0_SLOW_FLASH:
    case PWM_LED0_FAST_FLASH:
    case PWM_LED0_ONE_FLASH_5S:
    case PWM_LED0_DOUBLE_FLASH_5S:
    case PWM_LED0_BREATHE:
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        _pwm_led_display_mode(display);
        break;

    case PWM_LED1_ON:
        change_mode = PWM_LED0_ON;
        break;
    case PWM_LED1_SLOW_FLASH:
        change_mode = PWM_LED0_SLOW_FLASH;
        break;
    case PWM_LED1_FAST_FLASH:
        change_mode = PWM_LED0_FAST_FLASH;
        break;
    case PWM_LED1_ONE_FLASH_5S:
        change_mode = PWM_LED0_ONE_FLASH_5S;
        break;
    case PWM_LED1_DOUBLE_FLASH_5S:
        change_mode = PWM_LED0_DOUBLE_FLASH_5S;
        break;
    case PWM_LED1_BREATHE:
        change_mode = PWM_LED0_BREATHE;
        break;
    case PWM_LED_ALL_ON:
        _pwm_led_display_mode(PWM_LED0_ON);
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin1);
        break;
/////////////

//Double lights flashing each other
    case PWM_LED0_LED1_FAST_FLASH: //Use interruption lights
        isr_mode = PWM_LED0_FAST_FLASH;
        break;
    case PWM_LED0_LED1_SLOW_FLASH:
        isr_mode = PWM_LED0_SLOW_FLASH;
        break;
//breathing pattern
    case PWM_LED0_LED1_BREATHE: //Use interruption lights
        isr_mode = PWM_LED0_BREATHE;
        break;

    default:
        break;
    }
    if (change_mode) {
        _pwm_led_display_mode(change_mode);
        LED_PWM_DISABLE;
        LED_BRI_DUTY0_SYNC1();
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin1);
        LED_PWM_ENABLE;
    }
    if (isr_mode) {
        _pwm_led_display_mode(isr_mode);
        _led_pwm1_duty_set(0xFF, 2, 0, 0, 0); //fill the entire cycle
        _pwm_led_register_irq(_change_io_display, 0);
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        __this->display_index = 0;
    }
#endif
}

static void _pwm_led_two_io_user_define_mode(u8 led_index)
{
    led_pwm_pre_set(); //led disable
    led_pin_set_disable(__this->user_data->io_cfg.two_io.pin0);
    led_pin_set_disable(__this->user_data->io_cfg.two_io.pin1);

    if (led_index == 0) {
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
    } else if (led_index == 1) {
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin1);
    } else if (led_index == 2) {
        //Double light flash switching
        __this->display_index = 0;
        led_pin_set_enable(__this->user_data->io_cfg.two_io.pin0);
        _pwm_led_register_irq(_change_io_display, 0);
    }
}


#else
static void pwm_led_two_io_mode_display(u8 display)
{
    return;
}
#endif /* #ifdef PWM_LED_TWO_IO_SUPPORT */

static void pwm_led_one_io_mode_display(u8 display)
{
    _pwm_led_display_mode(display);
}

/////////////////////////////
/**
 * @brief: Set LED light brightness
 * @param: bri_max, maximum brightness, 10bit, 0 ~ 1023
 * @param: bri_duty0, LED0 brightness, 10bit, 0 ~ 1023
 * @param: bri_duty1, LED1 brightness, 10bit, 0 ~ 1023
 *
 * @return void
 */
static void _led_pwm_bright_set(u16 bri_max, u16 bri_duty0, u16 bri_duty1)
{
    bri_max = bri_max >= 1024 ? 1023 : bri_max;
    bri_duty0 = bri_duty0 >= 1024 ? 1023 : bri_duty0;
    bri_duty1 = bri_duty1 >= 1024 ? 1023 : bri_duty1;

    bri_duty0 = bri_duty0 >= bri_max ? bri_max : bri_duty0;
    bri_duty1 = bri_duty1 >= bri_max ? bri_max : bri_duty1;

    LED_BRI_DUTY_CYCLE(bri_max);
    LED_BRI_DUTY0_SET(bri_duty0);
    LED_BRI_DUTY1_SET(bri_duty1);
}

void set_led_duty(u16 duty)
{
#if defined(CONFIG_CPU_BR23)
    set_timer_pwm_duty(JL_TIMER3, duty);
#elif defined(CONFIG_CPU_BR25)
    set_timer_pwm_duty(JL_TIMER5, duty);
#elif defined(CONFIG_CPU_BR30)
    set_timer_pwm_duty(JL_TIMER5, duty);
#endif
}
/**
 * @brief: Set PWM output logic,
 * @param: pwm_inv_en, the final pwm waveform output logic (the default is high level light on),
			0: Not negated, the high-level light is on; 1: Negated, the low-level light is on;
 * @param: shift_num
 	Is it necessary to flash each other?
			0: single flash; 1 ~: mutual flash;
 *
 * @return void
 */
static void _led_pwm_output_logic_set(u8 pwm_inv_en, u8 shift_num)
{
    if (pwm_inv_en) {
        LED_PWM_OUTPUT_INV_ENABLE;
    } else {
        LED_PWM_OUTPUT_INV_DISABLE;
    }
    LED_PWM_OUT_LOGIC_SET;
    LED_PWM_SHIFT_DUTY_SET(shift_num);
}

/**
 * @brief: Set the PWM1 on and off setting to achieve one and two times of on and off in one cycle.
 * @param: pwm_inv_en, the final pwm waveform output logic (the default is high level light on),
			0: Not negated, the high-level light is on; 1: Negated, the low-level light is on;
 * @param: shift_num
 	Is it necessary to flash each other?
			0: single flash; 1 ~: mutual flash;
 *duty_cycle is fixed to 255 or set PWM_DUTY3, 8bit
 *_duty1_ _duty3_
 *		      |     |         |     |
 *		      |     |         |     |
 *0__ __ duty0| | __ duty2| |__ __255/PWM_DUTY3
 * @return void
 */
static void _led_pwm1_duty_set(u8 duty_prd, u8 duty0, u8 duty1, u8 duty2, u8 breathe)
{
    if (duty_prd != 0xFF) {
        if (breathe == 0) {
            duty0 = duty0 > duty_prd ? duty_prd : duty0;
            duty1 = duty1 > duty_prd ? duty_prd : duty1;
            duty2 = duty2 > duty_prd ? duty_prd : duty2;
            LED_PWM1_PRD_SEL_EN;
            LED_PWM1_DUTY3_DIS;
        } else {
            LED_PWM1_PRD_SEL_DIS; //Breathing mode, duty0/1 is the light-on delay, {duty3,duty2} is the light-off delay
            LED_PWM1_DUTY3_EN;
        }

        LED_PWM1_DUTY3_SET(duty_prd);
    } else {
        LED_PWM1_PRD_SEL_DIS;
        LED_PWM1_DUTY3_DIS;
    }
    if (duty0) {
        LED_PWM1_DUTY0_SET(duty0);
        LED_PWM1_DUTY0_EN;
    } else {
        LED_PWM1_DUTY0_DIS;
    }
    if (duty1) {
        LED_PWM1_DUTY1_SET(duty1);
        LED_PWM1_DUTY1_EN;
    } else {
        LED_PWM1_DUTY1_DIS;
    }
    if (duty2) {
        LED_PWM1_DUTY2_SET(duty2);
        LED_PWM1_DUTY2_EN;
    } else {
        LED_PWM1_DUTY2_DIS;
    }
}


/**
 * @brief:
 * @param: module_en = 0, breathe_en = 0, turn off LED module
 * @param: module_en = 0, breathe_en = 1, turn off LED module
 * @param: module_en = 1, breathe_en = 0, turn on LED normal blinking mode
 * @param: module_en = 1, breathe_en = 1, turn on LED breathing mode
 * @return void
 */
static void _led_pwm_module_enable(u8 module_en, u8 breathe_en)
{
    if (breathe_en) {
        LED_PWM_BREATHE_ENABLE;
    } else {
        LED_PWM_BREATHE_DISABLE;
    }

    if (module_en) {
        LED_PWM_ENABLE;
    } else {
        LED_PWM_DISABLE;
    }
}

/**
 * @brief: Set pwm0 clock frequency division
 *clk0_div
 *pwm0_clk --------> pwm1_clk
 * @param: clk0_div, 12bit, 0 ~ 4095
 *
 * @return void
 */
static void _led_pwm1_clk_set(u16 clk0_div)
{
    clk0_div = clk0_div > 4096 ? 4096 : clk0_div;
    LED_PWM1_CLK_DIV(clk0_div);
}

/**
 * @brief: Turn off the LED configuration and set the brightness to 0
 *
 * @param led_index: 0: led0, 1:led1, 3:led0 & led1
 * @param led0_bright: 0 ~ 100
 * @param led1_bright: 0 ~ 100
 *
 * @return void
 */
static void _pwm_led_off_display(void)
{
    //TODO: set bright duty 0: avoid set on case
    led_pwm_pre_set(); //led disable
    _led_pwm_bright_set(0xFF, 0, 0);
}



/**
 * @brief: LED always-on display settings
 * @param led_index: 0: led0, 1:led1, 3:led0 & led1
 * @param led0_bright, LED0 brightness: 0 ~ 500
 * @param led1_bright, LED1 brightness: 0 ~ 500
 *
 * @return void
 */
void _pwm_led_on_display(u8 led_index, u16 led0_bright, u16 led1_bright)
{
    //step1: pwm0 clock
    if (__this->clock == PWM_LED_CLK_RC32K) {
        _led_pwm0_clk_set(PWM0_CLK_32K);
    } else {
        _led_pwm0_clk_set(PWM0_CLK_46K);
    }
    //step2: pwm1 clock
    _led_pwm1_clk_set(4);

    //bright set
    u8 shift_num = 0;
    u8 out_inv = 0;
    u16 led0_bri_duty = 0;
    u16 led1_bri_duty = 0;
    u16 led_bri_prd = 200;

    led0_bri_duty = led0_bright;
    led1_bri_duty = led1_bright;

    switch (led_index) {
    case 0:
        out_inv = 1;
        break;
    case 1:
        break;
    case 2:
        shift_num = 1;
        led_bri_prd = 160;
        break;
    default:
        led_debug("%s led index err", __func__);
        return;
        break;
    }

    led0_bri_duty = (led0_bri_duty * led_bri_prd) / 500;
    led1_bri_duty = (led1_bri_duty * led_bri_prd) / 500; //debug data

    //step3: bright brightness
    _led_pwm_bright_set(led_bri_prd, led0_bri_duty, led1_bri_duty);

    //step4: 1. Invert the output, 2. Change color (mutual flash);
    _led_pwm_output_logic_set(out_inv, shift_num);

    //step5: Periodic lighting and off configuration
    //pwm1 duty0, duty1, duty2
    _led_pwm1_duty_set(40, 2, 0, 0, 0);

    //step6: enable led module
    _led_pwm_module_enable(1, 0);
}

static void __pwm_led_flash_common_handle(u8 led_index, u16 led0_bright, u16 led1_bright, u32 period)
{
//step1: pwm0 clock
    u16 pwm0_prd = 500;
    u16 pwm0_div = 0;
    if (__this->clock == PWM_LED_CLK_RC32K) {
        _led_pwm0_clk_set(PWM0_CLK_32K);
        pwm0_div = (PWM0_RC_CLK32K_VALUE * period) / (1000 * 256);
    } else {
        if (period < 22000) {
            _led_pwm0_clk_set(PWM0_CLK_46K);
            pwm0_div = (PWM0_BT_CLK46K_VALUE * period) / (1000 * 256);
        } else {
            _led_pwm0_clk_set(PWM0_CLK_23K);
            pwm0_div = (PWM0_BT_CLK23K_VALUE * period) / (1000 * 256);
            pwm0_prd = 300;
            led0_bright = (led0_bright * 300) / 500;
            led1_bright = (led1_bright * 300) / 500;
        }
    }
    //step2: pwm1 clock
    _led_pwm1_clk_set(pwm0_div);

    //bright set
    u8 shift_num = 0;
    u8 out_inv = 0;
    u16 led0_bri_duty = 0;
    u16 led1_bri_duty = 0;

    switch (led_index) {
    case 0:
        led0_bri_duty = led0_bright;
        led1_bri_duty = 0;
        out_inv = 1;
        break;

    case 1:
        led0_bri_duty = 0;
        led1_bri_duty = led1_bright;
        break;
    case 2:
        shift_num = 1;
        led0_bri_duty = led0_bright;
        led1_bri_duty = led1_bright;
        break;
    default:
        led_debug("%s led index err", __func__);
        return;
        break;
    }

    //step3: bright brightness
    _led_pwm_bright_set(pwm0_prd, led0_bri_duty, led1_bri_duty);

    //step4: 1. Invert the output, 2. Change color (mutual flash);
    _led_pwm_output_logic_set(out_inv, shift_num);
}

/**
 * @brief: The led flashes once periodically to display the settings
 * @param led_index: 0: led0, 1:led1, 3:led0 & led1 (mutual flash)
		  	led0_bright: led0 brightness (0 ~ 500),
		  	led1_bright: led1 brightness (0 ~ 500),
		  	period: flash period (ms), how many ms it takes to flash (100 ~ 20000), 100ms -20S,
			start_light_time: the time when the light starts to turn on in the cycle, -1: the last time the light turns on in the cycle, just fill in -1 by default.
			light_time: light duration,
 *
 * @return void
 */
static void _pwm_led_one_flash_display(u8 led_index, u16 led0_bright, u16 led1_bright,
                                       u32 period, u32 start_light_time, u32 light_time)
{
    __pwm_led_flash_common_handle(led_index, led0_bright, led1_bright, period);
    //step5: Periodic lighting and off configuration
    //pwm1 duty0, duty1, duty2
    u8 pwm1_duty0 = 0;
    u8 pwm1_duty1 = 0;
    if (start_light_time != -1) {
        if (start_light_time >= period) {
            led_err("start_light_time config err");
            _pwm_led_off_display(); //led off
            return;
        }
        //Specify the time from which to light up,
        pwm1_duty0 = (256 * start_light_time) / period;
        pwm1_duty0 = (pwm1_duty0) ? pwm1_duty0 : 2;
        if ((start_light_time + light_time) > period) {
            pwm1_duty1 = 0; //Only open duty0
        } else {
            pwm1_duty1 = (256 * light_time) / period;
            pwm1_duty1 = (pwm1_duty1) ? pwm1_duty1 : 2;
            if ((pwm1_duty0 + pwm1_duty1) > 0xFF) {
                pwm1_duty1 = 0 ;
            } else {
                pwm1_duty1 += pwm1_duty0;
            }
        }
    } else {
        pwm1_duty0 = (256 * light_time) / period;
        pwm1_duty0 = (pwm1_duty0) ? pwm1_duty0 : 2;
        pwm1_duty0 = 256 - pwm1_duty0;
    }

    if ((led_index == 2) && (light_time == -1)) { //Flash each other, occupying the entire cycle
        pwm1_duty0 = 2;
        pwm1_duty1 = 0;
    }
    _led_pwm1_duty_set(0xFF, pwm1_duty0, pwm1_duty1, 0, 0);

    //step6: enable led module
    _led_pwm_module_enable(1, 0);
}


/**
 * @brief: The led flashes once periodically to display the settings
 * @param led_index: 0: led0, 1:led1, 3:led0 & led1 (mutual flash)
		  	led0_bright: led0 brightness,
		  	led1_bright: led1 brightness,
		  	period: flashing period (ms), how many ms it takes to flash
			first_light_time: the duration of the first light,
			second_light_time: the second lighting duration,
			gap_time: the time interval between two lights,
 * @param led0_bright, LED0 brightness: 0 ~ 500
 * @param led1_bright, LED1 brightness: 0 ~ 500
 *
 * @return void
 */
static void _pwm_led_double_flash_display(u8 led_index, u16 led0_bright, u16 led1_bright,
        u32 period, u32 first_light_time, u32 gap_time, u32 second_light_time)
{
    __pwm_led_flash_common_handle(led_index, led0_bright, led1_bright, period);

    //step5: Periodic lighting and off configuration
    //pwm1 duty0, duty1, duty2
    u8 pwm1_duty0 = 0;
    u8 pwm1_duty1 = 0;
    u8 pwm1_duty2 = 0;

    pwm1_duty2 = (256 * second_light_time) / period;
    pwm1_duty2 = (pwm1_duty2) ? (0xFF - pwm1_duty2) : (0xFF - 2);

    pwm1_duty1 = (256 * gap_time) / period;
    pwm1_duty1 = (pwm1_duty1) ? (pwm1_duty2 - pwm1_duty1) : (pwm1_duty2 - 2);

    pwm1_duty0 = (256 * first_light_time) / period;
    pwm1_duty0 = (pwm1_duty0) ? (pwm1_duty1 - pwm1_duty0) : (pwm1_duty1 - 2);

    _led_pwm1_duty_set(0xFF, pwm1_duty0, pwm1_duty1, pwm1_duty2, 0);

    //step6: enable led module
    _led_pwm_module_enable(1, 0);
}

/**
 * @brief: led periodic breathing display,
 * @param led_index: 0: led0, 1:led1, 2:led0 & led1 (interactive breathing)
			breathe_time: breathing cycle (off->brightest->off), setting range: more than 500ms;
		   led0_bright: led0 breathes to the brightest brightness (0 ~ 500);
		   led1_bright: led1 breathes to the brightest brightness (0 ~ 500);
		   led0_light_delay_time: led0 maximum brightness delay (0 ~ 100ms);
		   led1_light_delay_time: led1 maximum brightness delay (0 ~ 100ms);
		   led_blink_delay_time: LED0 and LED1 turn off delay (0 ~ 20000ms), 0 ~ 20S;
 *
 * @return void
 */
static void _pwm_led_breathe_display(u8 led_index, u16 breathe_time, u16 led0_bright, u16 led1_bright,
                                     u32 led0_light_delay_time, u32 led1_light_delay_time, u32 led_blink_delay_time)
{
    u16 led0_bri_duty = led0_bright;
    u16 led1_bri_duty = led1_bright;
    u16 pwm1_div = 0;
    u16 Tpwm1 = 0;
    pwm1_div = led0_bri_duty > led1_bri_duty ? led0_bri_duty : led1_bri_duty;

    breathe_time = breathe_time / 2; //The total breathing time, the time from individual extinction to the brightest
    //step1: pwm0 clock
    if (__this->clock == PWM_LED_CLK_RC32K) {
        _led_pwm0_clk_set(PWM0_CLK_32K);
        pwm1_div = breathe_time * 32 / pwm1_div;
        Tpwm1 = (pwm1_div * 1000 / 32000); //ms
    } else {
        _led_pwm0_clk_set(PWM0_CLK_46K);
        pwm1_div = breathe_time * 46 / pwm1_div;
        Tpwm1 = (pwm1_div * 1000 / 46000); //ms
    }
    //step2: pwm1 clock
    _led_pwm1_clk_set(pwm1_div);

    //bright set
    u8 shift_num = 0;
    u8 out_inv = 0;

    switch (led_index) {
    case 0:
        led1_bri_duty = 0;
        out_inv = 1;
        break;

    case 1:
        led0_bri_duty = 0;
        break;
    case 2:
        shift_num = 2;
        break;
    default:
        led_debug("%s led index err", __func__);
        return;
    }

    //step3: bright brightness
    _led_pwm_bright_set(500, led0_bri_duty, led1_bri_duty);

    //step4: 1. Invert the output, 2. Change color (mutual flash);
    _led_pwm_output_logic_set(out_inv, shift_num);

    //step5: Periodic lighting and off configuration
    //pwm1 duty0, duty1, duty2
    u8 pwm1_duty0 = 0;
    u8 pwm1_duty1 = 0;
    u8 pwm1_duty2 = 0;
    u8 pwm1_duty3 = 0xFF;

    if (Tpwm1 == 0) {
        led0_light_delay_time *= 2;
        led1_light_delay_time *= 2;
        led_blink_delay_time *= 2;
        Tpwm1 = 1;
    }

    //Maximum brightness delay
    pwm1_duty0 = led0_light_delay_time / Tpwm1;
    pwm1_duty1 = led1_light_delay_time / Tpwm1;
    //Lights off delay, {duty3, duty2}, 16bit
    pwm1_duty2 = (led_blink_delay_time / Tpwm1) & 0xFF;
    pwm1_duty3 = ((led_blink_delay_time / Tpwm1) >> 8) & 0xFF;

    _led_pwm1_duty_set(pwm1_duty3, pwm1_duty0, pwm1_duty1, pwm1_duty2, 1);

    //step6: enable led module
    _led_pwm_module_enable(1, 1);
}

static void _pwm_led_display_mode(u8 display)
{
    led_pwm_pre_set();

    switch (display) {

#if PWM_LED_NEW_FORMAT_EN
    case PWM_LED_ALL_OFF:
    case PWM_LED0_OFF:
    case PWM_LED1_OFF:
        _pwm_led_off_display();
        break;
//Tojosuke
    case PWM_LED0_ON:
        printf("led0 on:%d %d \n", led_para.on.led0_bright, led_para.on.led1_bright);
        _pwm_led_on_display(0, led_para.on.led0_bright, led_para.on.led1_bright);
        break;
    case PWM_LED1_ON:
        printf("led1 on:%d %d \n", led_para.on.led0_bright, led_para.on.led1_bright);
        _pwm_led_on_display(1, led_para.on.led0_bright, led_para.on.led1_bright);
        break;
    case PWM_LED_ALL_ON:
        printf("led0_led1 on:%d %d \n", led_para.on.led0_bright, led_para.on.led1_bright);
        _pwm_led_on_display(2, led_para.on.led0_bright, led_para.on.led1_bright);
        break;

//Single light single flash
    case PWM_LED0_SLOW_FLASH:
        printf("led0 slow:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(0, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);
        break;
    case PWM_LED1_SLOW_FLASH:
        printf("led1 slow:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(1, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);

        break;
    case PWM_LED0_FAST_FLASH:
        printf("led0 fast:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(0, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);

        break;
    case PWM_LED1_FAST_FLASH:
        printf("led1 fast:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(1, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);

        break;
    case PWM_LED0_ONE_FLASH_5S:
        printf("led0 one 5s:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(0, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);
        break;
    case PWM_LED1_ONE_FLASH_5S:
        printf("led1 one 5s:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(1, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);
        break;
//Double lights flashing each other
    case PWM_LED0_LED1_FAST_FLASH:
        printf("led0_led1 fast flash:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(2, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);
        break;
    case PWM_LED0_LED1_SLOW_FLASH:
        printf("led0_led1 slow flash:%d %d %d %d %d \n", led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
               led_para.one_flash.period, led_para.one_flash.start_light_time, \
               led_para.one_flash.light_time);
        _pwm_led_one_flash_display(2, \
                                   led_para.one_flash.led0_bright, led_para.one_flash.led1_bright, \
                                   led_para.one_flash.period, led_para.one_flash.start_light_time, \
                                   led_para.one_flash.light_time);
        break;

//Single light double flash
    case PWM_LED0_DOUBLE_FLASH_5S:
        printf("led0 double 5s:%d %d %d %d %d %d \n", led_para.double_flash.led0_bright, led_para.double_flash.led1_bright, \
               led_para.double_flash.period, led_para.double_flash.first_light_time, \
               led_para.double_flash.gap_time, led_para.double_flash.second_light_time);
        _pwm_led_double_flash_display(2, \
                                      led_para.double_flash.led0_bright, led_para.double_flash.led1_bright, \
                                      led_para.double_flash.period, led_para.double_flash.first_light_time, \
                                      led_para.double_flash.gap_time, led_para.double_flash.second_light_time);
        break;
    case PWM_LED1_DOUBLE_FLASH_5S:
        printf("led1 double 5s:%d %d %d %d %d %d \n", led_para.double_flash.led0_bright, led_para.double_flash.led1_bright, \
               led_para.double_flash.period, led_para.double_flash.first_light_time, \
               led_para.double_flash.gap_time, led_para.double_flash.second_light_time);
        _pwm_led_double_flash_display(2, \
                                      led_para.double_flash.led0_bright, led_para.double_flash.led1_bright, \
                                      led_para.double_flash.period, led_para.double_flash.first_light_time, \
                                      led_para.double_flash.gap_time, led_para.double_flash.second_light_time);
        break;

//breathing pattern
    case PWM_LED0_BREATHE:
        printf("led0 breathe:%d %d %d %d %d %d \n", led_para.breathe.breathe_time, led_para.breathe.led0_bright, \
               led_para.breathe.led1_bright, led_para.breathe.led0_light_delay_time, \
               led_para.breathe.led1_light_delay_time, led_para.breathe.led_blink_delay_time);
        _pwm_led_breathe_display(0, \
                                 led_para.breathe.breathe_time, led_para.breathe.led0_bright, \
                                 led_para.breathe.led1_bright, led_para.breathe.led0_light_delay_time, \
                                 led_para.breathe.led1_light_delay_time, led_para.breathe.led_blink_delay_time);
        break;
    case PWM_LED1_BREATHE:
        printf("led1 breathe:%d %d %d %d %d %d \n", led_para.breathe.breathe_time, led_para.breathe.led0_bright, \
               led_para.breathe.led1_bright, led_para.breathe.led0_light_delay_time, \
               led_para.breathe.led1_light_delay_time, led_para.breathe.led_blink_delay_time);
        _pwm_led_breathe_display(1, \
                                 led_para.breathe.breathe_time, led_para.breathe.led0_bright, \
                                 led_para.breathe.led1_bright, led_para.breathe.led0_light_delay_time, \
                                 led_para.breathe.led1_light_delay_time, led_para.breathe.led_blink_delay_time);
        break;
    case PWM_LED0_LED1_BREATHE:
        printf("led0_led1 breathe:%d %d %d %d %d %d \n", led_para.breathe.breathe_time, led_para.breathe.led0_bright, \
               led_para.breathe.led1_bright, led_para.breathe.led0_light_delay_time, \
               led_para.breathe.led1_light_delay_time, led_para.breathe.led_blink_delay_time);
        _pwm_led_breathe_display(2, \
                                 led_para.breathe.breathe_time, led_para.breathe.led0_bright, \
                                 led_para.breathe.led1_bright, led_para.breathe.led0_light_delay_time, \
                                 led_para.breathe.led1_light_delay_time, led_para.breathe.led_blink_delay_time);
        break;

#else
    case PWM_LED_ALL_OFF:
    case PWM_LED0_OFF:
    case PWM_LED1_OFF:
        _pwm_led_off_display();
        break;
//Tojosuke
    case PWM_LED0_ON:
        _pwm_led_on_display(0, CFG_LED0_LIGHT, CFG_LED1_LIGHT);
        break;
    case PWM_LED1_ON:
        _pwm_led_on_display(1, CFG_LED0_LIGHT, CFG_LED1_LIGHT);
        break;

    case PWM_LED_ALL_ON:
        _pwm_led_on_display(2, CFG_LED0_LIGHT, CFG_LED1_LIGHT);
        break;
//Single light single flash
    case PWM_LED0_SLOW_FLASH:
        _pwm_led_one_flash_display(0, CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_SLOW_FLASH_FREQ, -1, CFG_SINGLE_SLOW_LIGHT_TIME);
        break;
    case PWM_LED1_SLOW_FLASH:
        _pwm_led_one_flash_display(1, CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_SLOW_FLASH_FREQ, -1, CFG_SINGLE_SLOW_LIGHT_TIME);
        break;
    case PWM_LED0_FAST_FLASH:
        _pwm_led_one_flash_display(0, CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_FAST_FLASH_FREQ, -1, CFG_SINGLE_FAST_LIGHT_TIME);
        break;
    case PWM_LED1_FAST_FLASH:
        _pwm_led_one_flash_display(1, CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_SINGLE_FAST_FLASH_FREQ, -1, CFG_SINGLE_FAST_LIGHT_TIME);
        break;
    case PWM_LED0_ONE_FLASH_5S:
        _pwm_led_one_flash_display(0, CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 10, CFG_LED_5S_FLASH_LIGHT_TIME);
        break;
    case PWM_LED1_ONE_FLASH_5S:
        _pwm_led_one_flash_display(1, CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 10, CFG_LED_5S_FLASH_LIGHT_TIME);
        break;
//Single light double flash
    case PWM_LED0_DOUBLE_FLASH_5S:
        _pwm_led_double_flash_display(0, CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 100, 200, 100);
        break;
    case PWM_LED1_DOUBLE_FLASH_5S:
        _pwm_led_double_flash_display(1, CFG_LED0_LIGHT, CFG_LED1_LIGHT, 5000, 100, 200, 100);
        break;

//Double lights flashing each other
    case PWM_LED0_LED1_FAST_FLASH:
        _pwm_led_one_flash_display(2, CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_DOUBLE_FAST_FLASH_FREQ, -1, -1);
        break;
    case PWM_LED0_LED1_SLOW_FLASH:
        _pwm_led_one_flash_display(2, CFG_LED0_LIGHT, CFG_LED1_LIGHT, CFG_DOUBLE_SLOW_FLASH_FREQ, -1, -1);
        break;

//breathing pattern
    case PWM_LED0_BREATHE:
        _pwm_led_breathe_display(0, CFG_LED_BREATH_TIME, CFG_LED0_BREATH_BRIGHT, CFG_LED1_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME);
        break;
    case PWM_LED1_BREATHE:
        _pwm_led_breathe_display(1, CFG_LED_BREATH_TIME, CFG_LED0_BREATH_BRIGHT, CFG_LED1_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME);
        break;
    case PWM_LED0_LED1_BREATHE:
        _pwm_led_breathe_display(2, CFG_LED_BREATH_TIME, CFG_LED0_BREATH_BRIGHT, CFG_LED1_BREATH_BRIGHT, 0, 0, CFG_LED_BREATH_BLINK_TIME);
        break;
#endif

    }
}

static void _pwm_led_user_define_mode_handle(u8 dis_mode)
{
    return;
}

//==================================================================================//
//                        		The following is the LED API //
//==================================================================================//


//==================================================================================//
//@brief: LED mode display mode setting
//@input: display, display mode
//@return: void
//@note:
//==================================================================================//
void pwm_led_mode_set(u8 display)
{
    if (__this->init == 0) {
        led_debug("led no init");
        return;
    }
#if TCFG_ADKEY_LED_IO_REUSE
    if (!((display >= PWM_LED0_ON) && (display <= PWM_LED0_ONE_FLASH_5S) || display == PWM_LED0_BREATHE || display == PWM_LED0_FLASH_THREE)) {
        led_debug("ADKEY_LED_IO_REUSR only can set blueled\n");
        return;

    }

#endif
    led_debug("Mode %d Display", display);

    if (display == PWM_LED_NULL) {
        return;
    }

    if (((display >= PWM_LED_USER_DEFINE_BEGIN) && (display <= PWM_LED_USER_DEFINE_END))) {
        //User defined mode
        if (display != __this->last_mode) {
            _pwm_led_user_define_mode_handle(display);
        }
        return;
    }

    if ((display >= PWM_LED_MODE_END)/* || (display == __this->last_mode)*/) {
        return;
    }

    if ((display == PWM_LED_ALL_OFF) || (display == PWM_LED0_OFF) || (display == PWM_LED1_OFF)) {
        led_pwm_pre_set(); 	//off led
        __this->last_mode = display;
        return;
    }

    _pwm_led_close_irq();

    if (__this->user_data->io_mode == LED_TWO_IO_MODE) {
        pwm_led_two_io_mode_display(display);
    } else {
        pwm_led_one_io_mode_display(display);
    }
    __this->last_mode = display;
    log_pwm_led_info();
}

//==================================================================================//
//@brief: LED module clock source selection
//@input: src, clock source BT24M/RC32K
//@return: void
//@note:
//==================================================================================//
void pwm_led_clk_set(enum pwm_led_clk_source src)
{
    return;

}

//==================================================================================//
//@brief: LED display cycle reset, restart a cycle, can be used for synchronization and other operations
//@input: void
//@return: void
//@note:
//==================================================================================//
void pwm_led_display_mode_reset(void)
{
    LED_PWM_DISABLE;
    LED_PWM_ENABLE;
}

//==================================================================================//
//@brief: Get the current LED display mode
//@input: void
//@return: current LED display mode
//@note:
//==================================================================================//
enum pwm_led_mode pwm_led_display_mode_get(void)
{
    return __this->last_mode;
}

//==================================================================================//
//@brief: Modify the LED light IO port driving capability,
//@input: void
//@return: current LED display mode
//@note:
//Gear: 0 ~ 3
//	0: 2.4mA (8mA mos + 120Ωres)
//	1: 8mA (8mA mos)
// 	2: 18.4mA (24mA mos + 120Ωres)
// 	3: 24mA (24mA mos)
//==================================================================================//
void pwm_led_io_max_drive_set(u8 strength)
{
    LED_PWM_IO_MAX_DRIVE(strength);
}

//==================================================================================//
//@brief: Get whether the LED module is on, which can be used for sniff light synchronization
//@input: void
//@return: 0: module is on; 1: module is off
//@note:
//==================================================================================//
u8 is_pwm_led_on(void)
{
    return IS_PWM_LED_ON;
}

//==================================================================================//
//@brief: Get the LED module turned on, which can be used for sniff light synchronization
//@input: void
//@return: void
//@note:
//==================================================================================//
void pwm_led_set_on(void)
{
    LED_PWM_ENABLE;
}

//==================================================================================//
//@brief: Get the LED module to turn off, which can be used for sniff light synchronization
//@input: void
//@return: void
//@note:
//==================================================================================//
void pwm_led_set_off(void)
{
    LED_PWM_DISABLE;
}

//==================================================================================//
//@brief: Customize the single light flashing status
//@input: void
//		led_index: 0: led0, 1:led1, 2:led0 & led1 (mutual flash)
// 		led0_bright: led0 brightness (0 ~ 500),
// 		led1_bright: led1 brightness (0 ~ 500),
// 		period: flashing period (ms), how many ms it takes to flash,
// 		start_light_time: the time when the light starts to turn on in the cycle, -1: the last time the light turns on in the cycle, just fill in -1 by default.
// 		light_time: light duration (ms),
//@return: void
//@note:
//==================================================================================//
void pwm_led_one_flash_display(u8 led_index, u16 led0_bright, u16 led1_bright,
                               u32 period, u32 start_light_time, u32 light_time)
{
    _pwm_led_close_irq();
    //Two io special processing
    if (__this->user_data->io_mode == LED_TWO_IO_MODE) {
#ifdef PWM_LED_TWO_IO_SUPPORT
        _pwm_led_two_io_user_define_mode(led_index);
        if (led_index == 0) {
            led_index = 1;
            led1_bright = led0_bright;
        }
#endif /* #ifdef PWM_LED_TWO_IO_SUPPORT */
    }
    _pwm_led_one_flash_display(led_index, led0_bright, led1_bright,
                               period, start_light_time, light_time);
    __this->last_mode = PWM_LED_USER_DEFINE_MODE;
}


//==================================================================================//
//@brief: Customized setting of single light and double flash status
//@input:
// 		led_index: 0: led0, 1:led1, 3:led0 & led1 (mutual flash)
// 		led0_bright: led0 brightness,
// 		led1_bright: led1 brightness,
// 		period: flashing period (ms), how many ms it takes to flash
//  	first_light_time: the duration of the first light,
// 		second_light_time: the second lighting duration,
// 		gap_time: the time interval between two lights,
//		led0_bright, LED0 brightness: 0 ~ 500
// 		led1_bright, LED1 brightness: 0 ~ 500
//@return: void
//@note:
//==================================================================================//
void pwm_led_double_flash_display(u8 led_index, u16 led0_bright, u16 led1_bright,
                                  u32 period, u32 first_light_time, u32 gap_time, u32 second_light_time)
{
    _pwm_led_close_irq();
    //Two io special processing
    if (__this->user_data->io_mode == LED_TWO_IO_MODE) {
#ifdef PWM_LED_TWO_IO_SUPPORT
        _pwm_led_two_io_user_define_mode(led_index);

        if (led_index == 0) {
            led_index = 1;
            led1_bright = led0_bright;
        }

        led_index = 0;
#endif /* #ifdef PWM_LED_TWO_IO_SUPPORT */
    }
    _pwm_led_double_flash_display(led_index, led0_bright, led1_bright,
                                  period, first_light_time, gap_time, second_light_time);

    __this->last_mode = PWM_LED_USER_DEFINE_MODE;
}


//==================================================================================//
//@brief: Customize breathing mode
//@input:
//		led_index: 0: led0, 1:led1, 2:led0 & led1 (mutual flash)
// 		led0_bright: led0 brightness,
// 		led1_bright: led1 brightness,
// 		period: flashing period (ms), how many ms it takes to flash,
// 		start_light_time: the time when the light starts to turn on in the cycle, -1: the last time the light turns on in the cycle
// 		light_time: light duration,
//		led0_bright, LED0 brightness: 0 ~ 500
// 		led1_bright, LED1 brightness: 0 ~ 500
//@return: void
//@note:
//==================================================================================//
void pwm_led_breathe_display(u8 led_index, u16 breathe_time, u16 led0_bright, u16 led1_bright,
                             u32 led0_light_delay_time, u32 led1_light_delay_time, u32 led_blink_delay_time)
{
    _pwm_led_close_irq();
    if (__this->user_data->io_mode == LED_TWO_IO_MODE) {
#ifdef PWM_LED_TWO_IO_SUPPORT
        _pwm_led_two_io_user_define_mode(led_index);
        if (led_index == 0) {
            led_index = 1;
            led1_bright = led0_bright;
        }

#endif /* #ifdef PWM_LED_TWO_IO_SUPPORT */
    }
    _pwm_led_breathe_display(led_index, breathe_time, led0_bright, led1_bright,
                             led0_light_delay_time, led1_light_delay_time, led_blink_delay_time);

    __this->last_mode = PWM_LED_USER_DEFINE_MODE;
}


//==================================================================================//
//@brief: Register the LED cycle interrupt function, which will be called once after each LED cycle ends. You can count how many times the specified status flashes.
//@input:
//@return: void
//@note:
//==================================================================================//
void pwm_led_register_irq(void (*func)(void))
{
    _pwm_led_register_irq(func, 1);
}

//==================================================================================//
//@brief: LED mode display parameter settings
//@input: display, display mode
//	   	  Para parameters displayed
//@return: void
//@note:
//==================================================================================//

static void pwm_led_para_set(u8 display, pwm_led_para para)
{
    switch (display) {
    case PWM_LED_ALL_OFF:
    case PWM_LED0_OFF:
    case PWM_LED1_OFF:
        break;

//Tojosuke
    case PWM_LED0_ON:
    case PWM_LED1_ON:
    case PWM_LED_ALL_ON:
        led_para.on = para.on;
        break;

//Single light single flash
    case PWM_LED0_SLOW_FLASH:
    case PWM_LED1_SLOW_FLASH:
    case PWM_LED0_FAST_FLASH:
    case PWM_LED1_FAST_FLASH:
    case PWM_LED0_ONE_FLASH_5S:
    case PWM_LED1_ONE_FLASH_5S:
//Double lights flashing each other
    case PWM_LED0_LED1_FAST_FLASH:
    case PWM_LED0_LED1_SLOW_FLASH:
        led_para.one_flash = para.one_flash;
        break;

//Single light double flash
    case PWM_LED0_DOUBLE_FLASH_5S:
    case PWM_LED1_DOUBLE_FLASH_5S:
        led_para.double_flash = para.double_flash;
        break;

//breathing pattern
    case PWM_LED0_BREATHE:
    case PWM_LED1_BREATHE:
    case PWM_LED0_LED1_BREATHE:
        led_para.breathe = para.breathe;
        break;

    default:
        return;
        break;
    }
}
//==================================================================================//
//@brief: LED mode display mode setting
//@input: display, display mode
//@return: void
//@note:
//==================================================================================//
void pwm_led_mode_set_with_para(u8 display, pwm_led_para para)
{
    pwm_led_para_set(display, para);
    pwm_led_mode_set(display);
}
//=================================================================================//
//@brief:
//@input:
//@return:
//@note:
//=================================================================================//
void _pwm_cycle_duty_set(struct pwm_cycle_pattern *pattern)
{
    u8 duty0 = 0;
    u8 duty1 = 0;
    u8 duty2 = 0;
    u8 duty3 = 0;

    duty0 = (256 * pattern->holdtime1_ms) / pattern->cycle_ms;
    if (duty0 == 0) {
        duty0 = 1;
    }
    duty1 = (256 * pattern->holdtime2_ms) / pattern->cycle_ms;
    if (duty1 == 0) {
        duty1 = 2;
    }
    duty2 = (256 * pattern->holdtime3_ms) / pattern->cycle_ms;
    if (duty2 == 0) {
        duty2 = 2;
    }
    duty3 = (256 * pattern->holdtime4_ms) / pattern->cycle_ms;
    if (duty3 == 0) {
        duty3 = 2;
    }

    duty1 += duty0;
    duty2 += duty1;
    duty3 += duty2;

    LED_PWM1_DUTY0_SET(duty0);
    LED_PWM1_DUTY0_EN;

    if (pattern->holdtime2_ms) {
        LED_PWM1_DUTY1_SET(duty1);
        LED_PWM1_DUTY1_EN;
    } else {
        LED_PWM1_DUTY1_DIS;
    }
    if (pattern->holdtime3_ms) {
        LED_PWM1_DUTY2_SET(duty2);
        LED_PWM1_DUTY2_EN;
    } else {
        LED_PWM1_DUTY2_DIS;
    }
    if (pattern->holdtime4_ms) {
        LED_PWM1_DUTY3_SET(duty3);
        LED_PWM1_DUTY3_EN;
    } else {
        LED_PWM1_DUTY3_DIS;
    }
}
//=================================================================================//
//@brief:
//@input:
//@return:
//@note:
//=================================================================================//
void pwm_cycle_pattern_init(struct pwm_cycle_pattern *pattern)
{
    u16 pwm0_prd = 500;
    u16 pwm0_div = 0;

    LED_PWM_DISABLE;
    LED_PWM_BREATHE_DISABLE;

    if (__this->clock == PWM_LED_CLK_RC32K) {
        _led_pwm0_clk_set(PWM0_CLK_32K);
        pwm0_div = (PWM0_RC_CLK32K_VALUE * pattern->cycle_ms) / (1000 * 256);
    } else {
        if (pattern->cycle_ms < 22000) {
            _led_pwm0_clk_set(PWM0_CLK_46K);
            pwm0_div = (PWM0_BT_CLK46K_VALUE * pattern->cycle_ms) / (1000 * 256);
        } else {
            _led_pwm0_clk_set(PWM0_CLK_23K);
            pwm0_div = (PWM0_BT_CLK23K_VALUE * pattern->cycle_ms) / (1000 * 256);
            pwm0_prd = 300;
            pattern->led_L_bright = (pattern->led_L_bright * 300) / 500;
            pattern->led_H_bright = (pattern->led_H_bright * 300) / 500;
        }
    }
    _led_pwm1_clk_set(pwm0_div);

    u8 out_inv = 0;
    switch (pattern->led_type) {
    case 0:
        out_inv = 1;
        break;
    case 1:
        break;
    }
    _led_pwm_bright_set(pwm0_prd, pattern->led_L_bright, pattern->led_H_bright);
    _led_pwm_output_logic_set(out_inv, pattern->shift_duty);
    LED_PWM1_INV_DISABLE;//The starting level is to turn off the light
    _pwm_cycle_duty_set(pattern);
    _led_pwm_module_enable(1, 0);
}
//=================================================================================//
//@brief:
//@input:
//@return:
//@note:
//=================================================================================//
void pwm_breathe_pattern_init(struct pwm_breathe_pattern *pattern)
{
    u16 led0_bri_duty = pattern->led_L_bright;
    u16 led1_bri_duty = pattern->led_H_bright;
    u16 pwm1_div = 0;
    u16 Tpwm1 = 0;
    pwm1_div = led0_bri_duty > led1_bri_duty ? led0_bri_duty : led1_bri_duty;

    LED_PWM_DISABLE;
    LED_PWM_BREATHE_DISABLE;
    u16 breathe_time = pattern->breathe_time / 2; //The total breathing time, the time from individual extinction to the brightest
    if (__this->clock == PWM_LED_CLK_RC32K) {
        _led_pwm0_clk_set(PWM0_CLK_32K);
        pwm1_div = breathe_time * 32 / pwm1_div;
        Tpwm1 = (pwm1_div * 1000 / 32000); //ms
    } else {
        _led_pwm0_clk_set(PWM0_CLK_46K);
        pwm1_div = breathe_time * 46 / pwm1_div;
        Tpwm1 = (pwm1_div * 1000 / 46000); //ms
    }
    _led_pwm1_clk_set(pwm1_div);

    u8 out_inv = 0;
    switch (pattern->led_type) {
    case 0://low light
        out_inv = 1;
        break;
    case 1://Highlight
        break;
    }
    _led_pwm_bright_set(500, led0_bri_duty, led1_bri_duty);
    _led_pwm_output_logic_set(out_inv, pattern->shift_duty * 2);

    u8 pwm1_duty0 = 0;
    u8 pwm1_duty1 = 0;
    u8 pwm1_duty2 = 0;
    u8 pwm1_duty3 = 0xFF;
    if (Tpwm1 == 0) {
        pattern->led_L_holdtime *= 2;
        pattern->led_H_holdtime *= 2;
        pattern->breathe_interval *= 2;
        Tpwm1 = 1;
    }
    pwm1_duty0 = pattern->led_L_holdtime / Tpwm1;
    pwm1_duty1 = pattern->led_H_holdtime / Tpwm1;
    pwm1_duty2 = (pattern->breathe_interval / Tpwm1) & 0xFF;
    pwm1_duty3 = ((pattern->breathe_interval / Tpwm1) >> 8) & 0xFF;

    _led_pwm1_duty_set(pwm1_duty3, pwm1_duty0, pwm1_duty1, pwm1_duty2, 1);
    _led_pwm_module_enable(1, 1);
}

void led_pwm_clear_pending()
{
    LED_PWM_CLR_PENDING;
}

void led_pwm_isr_en(u8 en)
{
    if (en) {
        LED_PWM_INT_EN;
    } else {
        LED_PWM_INT_DIS;
    }
}

void pwmled_pwm_init()
{
    memset(__this, 0, sizeof(struct pwm_led));
    LED_PWM_DISABLE;
    LED_PWM_BREATHE_DISABLE;  //Breathing light enable bit
    RESET_PWM_CON0;
    RESET_PWM_CON1;
    RESET_PWM_CON2;
    RESET_PWM_CON3;
    LED_PWM_OUT_LOGIC_SET;
    LED_PWM_CLR_PENDING;
    pwm_clock_set(PWM_LED_CLK_BTOSC_24M);
}


static u8 led_io_sus = 0;
u8 led_io_suspend(void)
{
    if (led_io_sus) {
        return 1;
    }
    led_io_sus = 1;
    return 0;
}

u8 led_io_resume(void)
{
    if (!led_io_sus) {
        return 0;
    }
    led_io_sus = 0;
    gpio_set_pull_up(__this->led_pin, 1);
    gpio_set_pull_down(__this->led_pin, 1);
    gpio_set_die(__this->led_pin, 1);
    gpio_set_output_value(__this->led_pin, 1);
    gpio_set_direction(__this->led_pin, 0);
    return 0;
}

