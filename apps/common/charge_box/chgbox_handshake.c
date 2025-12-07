#include "gpio.h"
#include "app_config.h"
#include "system/includes.h"
#include "chgbox_ctrl.h"
#include "asm/adc_api.h"
#include "chgbox_box.h"
#include "device/chargebox.h"
#include "chgbox_handshake.h"

#if (TCFG_CHARGE_BOX_ENABLE && TCFG_HANDSHAKE_ENABLE)

#define LOG_TAG_CONST       APP_CHGBOX
#define LOG_TAG             "[CHG_HS]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

void chgbox_timer_delay_us(u8 us);
static u8  hs_cur_sys_clk = 0;   //Current clock match value
static u32 hs_small_clk = 0;     //System clock less than 48m, recorded, used for recovery
static u8 chgbox_hs_repeat_times = 0;  //Repeat times
static int hs_timer;

static struct _hs_hdl hs_ctrl = {
    .port = TCFG_HANDSHAKE_IO,                //initializeio
    .send_delay_us = chgbox_timer_delay_us,   //Register delay function
};

/*------------------------------------------------------------------------------------*/
/**@brief lighting handshake initialization
   @param None
   @return None
   @note initialization io and registration delay
*/
/*------------------------------------------------------------------------------------*/
void chgbox_handshake_init(void)
{
    handshake_ctrl_init(&hs_ctrl);
}

static u16 delay_tap[HS_DELAY_240M + 1][HS_DELAY_16US + 1] = {
    19, 39, 52, 141, 158, 309, 355,//48m
    23, 45, 59, 146, 165, 315, 359,//60m
    27, 51, 66, 148, 170, 318, 367,//80m
    30, 55, 73, 151, 173, 320, 369,//96 m
    32, 58, 75, 154, 177, 323, 370,//120m
    37, 60, 79, 157, 178, 325, 374,//160m
    38, 62, 82, 158, 179, 327, 376,//192m
    40, 64, 84, 159, 184, 328, 378,//240m
};

/*------------------------------------------------------------------------------------*/
/**@brief Get the current clock and set the corresponding table value
   @param None
   @return None
   @note This value matches delay_tap
*/
/*------------------------------------------------------------------------------------*/
static void set_hs_cur_sys_clk(void)
{
    u32 cur_clock = 0;
    cur_clock = clk_get("sys");
#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    if (cur_clock != 48000000) { //Convert to 48m and restore the original clock after completion
        hs_small_clk = cur_clock;
        clk_set("sys", 48 * 1000000L);
        hs_cur_sys_clk = HS_DELAY_48M;
        puts("rest 48m\n");
        if (clk_get("lsb") != 48000000L) {
            ASSERT(0, "clock err: %d", clk_get("lsb"));
        }
    }
#else
    if (cur_clock < 48000000) { //When it is less than 48m, it will be converted to 48m, and the original clock will be restored after the end.
        hs_small_clk = cur_clock;
        clk_set("sys", 48 * 1000000L);
        hs_cur_sys_clk = HS_DELAY_48M;
        puts("rest 48m\n");
    } else {
        switch (cur_clock) {
        case 48000000:
            hs_cur_sys_clk = HS_DELAY_48M;
            break;
        case 60000000:
            hs_cur_sys_clk = HS_DELAY_60M;
            break;
        case 80000000:
            hs_cur_sys_clk = HS_DELAY_80M;
            break;
        case 96000000:
            hs_cur_sys_clk = HS_DELAY_96M;
            break;
        case 120000000:
            hs_cur_sys_clk = HS_DELAY_120M;
            break;
        case 160000000:
            hs_cur_sys_clk = HS_DELAY_160M;
            break;
        case 192000000:
            hs_cur_sys_clk = HS_DELAY_192M;
            break;
        case 240000000:
            hs_cur_sys_clk = HS_DELAY_240M;
            break;
        }
    }
#endif
}

/*------------------------------------------------------------------------------------*/
/**@brief reset the clock after handshake
   @param None
   @return None
   @note I have to change the clock before resetting it.
*/
/*------------------------------------------------------------------------------------*/
static void after_handshake_resume_small_clk(void)
{
    u32 cur_clock = 0;
    if (hs_small_clk) {
        clk_set("sys", hs_small_clk);
        hs_small_clk = 0;//Clear to 0
        cur_clock = clk_get("sys");
        printf("after handshake app :%d\n", cur_clock);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief lighting handshake delay
   @param None
   @return None
   @note provides different ms-level delays
*/
/*------------------------------------------------------------------------------------*/
static void chgbox_timer_delay_ms(u8 ms)
{
    //The delay value should be adjusted according to different frequencies. If it is less than 48m, set 48m first to facilitate delay.
    JL_TIMER2->CNT = 0;
#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    JL_TIMER2->PRD = ms * clk_get("lsb") / (2 * 1000);
    JL_TIMER2->CON = BIT(0) | BIT(6) | BIT(14); //system clock,lsb,div 2
#else
    JL_TIMER2->PRD = ms * clk_get("timer") / 1000;
    JL_TIMER2->CON = BIT(0) | BIT(3) | BIT(14); //1 division, osc clock, 24m, 24 times is 1us
#endif
    while (!(JL_TIMER2->CON & BIT(15))); //wait pending
    JL_TIMER2->CON = 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief lighting handshake delay
   @param None
   @return None
   @note provides different us-level delays
*/
/*------------------------------------------------------------------------------------*/
SEC(.chargebox_code)
void chgbox_timer_delay_us(u8 us)
{
    //The delay value should be adjusted according to different frequencies. If it is less than 48m, set 48m first to facilitate delay.
    JL_TIMER2->CNT = 0;
#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    JL_TIMER2->PRD = delay_tap[hs_cur_sys_clk][us];//Multiplication and division are not allowed here
    JL_TIMER2->CON = BIT(0) | BIT(6) | BIT(14); //System clock, lsb, div 2, must be 24M
#else
    JL_TIMER2->PRD = delay_tap[hs_cur_sys_clk][us];
    JL_TIMER2->CON = BIT(0) | BIT(3) | BIT(14); //1 division, osc clock, 24m, 24 times is 1us
#endif
    while (!(JL_TIMER2->CON & BIT(15))); //wait pending
    JL_TIMER2->CON = 0;
}

/*------------------------------------------------------------------------------------*/
/**@brief lighting handshake
   @param None
   @return None
   @note Note: For precise timing, other interrupts are turned off
*/
/*------------------------------------------------------------------------------------*/
void chgbox_handshake_run_app(void)
{
    set_hs_cur_sys_clk();

    local_irq_disable();
    chgbox_timer_delay_ms(2);
    handshake_send_app(HS_CMD0);
    chgbox_timer_delay_ms(2);
    handshake_send_app(HS_CMD1);
    chgbox_timer_delay_ms(2);
    handshake_send_app(HS_CMD2);
    chgbox_timer_delay_ms(2);
    handshake_send_app(HS_CMD3);
    local_irq_enable();

    after_handshake_resume_small_clk();
}

/*------------------------------------------------------------------------------------*/
/**@brief lighting repeats handshake
   @param null
   @return None
   @note Use a timer to implement repeated handshakes to increase the probability of handshake success
*/
/*------------------------------------------------------------------------------------*/
static void chgbox_handshake_deal(void *priv)
{
    chgbox_handshake_run_app();
    chgbox_hs_repeat_times--;
    if (chgbox_hs_repeat_times == 0) {
        sys_timer_del(hs_timer);
        hs_timer = 0;
        app_chargebox_event_to_user(CHGBOX_EVENT_HANDSHAKE_OK);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief lighting repeated handshake initialization
   @param times: number of repetitions
   @return None
   @note Initialize the number of multiple handshakes
*/
/*------------------------------------------------------------------------------------*/
void chgbox_handshake_set_repeat(u8 times)
{
    chgbox_hs_repeat_times = times;
    if (chgbox_hs_repeat_times) {
        if (hs_timer == 0) {
            hs_timer = sys_timer_add(NULL, chgbox_handshake_deal, 200);
        }
    } else {
        if (hs_timer) {
            sys_timer_del(hs_timer);
            hs_timer = 0;
        }
    }
}

#endif
