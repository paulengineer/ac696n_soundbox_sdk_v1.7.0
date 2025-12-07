#ifndef _MCPWM_H_
#define _MCPWM_H_


#include "typedef.h"


/* Alignment selection */
typedef enum {
    pwm_edge_aligned,                                   ///< Edge alignment mode
    pwm_center_aligned,                                 ///< Center alignment mode
} pwm_aligned_mode_type;

/* Pwm channel selection */
typedef enum {
    pwm_ch0,
    pwm_ch1,
    pwm_ch2,
    pwm_ch3,
    pwm_ch4,
    pwm_ch5,
    pwm_ch_max,
} pwm_ch_num_type;

/* pwm timer channel selection */
typedef enum {
    pwm_timer0,
    pwm_timer1,
    pwm_timer2,
    pwm_timer3,
    pwm_timer4,
    pwm_timer5,
    pwm_timer_max,
} pwm_timer_num_type;

/* MCPWM TIMER register */
typedef struct _pwm_timer_reg {
    volatile u32 tmr_con;
    volatile u32 tmr_cnt;
    volatile u32 tmr_pr;
} PWM_TIMER_REG;

/* Mcpwm channel register */
typedef struct _pwm_ch_reg {
    volatile u32 ch_con0;
    volatile u32 ch_con1;
    volatile u32 ch_cmph;
    volatile u32 ch_cmpl;
} PWM_CH_REG;

/* Parameter structure to be used for initialization */
struct pwm_platform_data {
    u32 frequency;                               		///<Initial common frequency, CH0, CH, CH2, CH3, CH4
    pwm_ch_num_type pwm_ch_num;                         ///< Select pwm channel
    pwm_timer_num_type pwm_timer_num;                   ///< Select timer time base
    u16 duty;                                           ///<Initial duty cycle, 0~10000 corresponds to 0%~100%. Each channel can have a different duty cycle. The complementary mode duty cycle is reflected in the waveform of the high pin.
    pwm_aligned_mode_type pwm_aligned_mode;             ///< PWM alignment selection
    u8 h_pin;                                           ///<High pin of a channel, it is recommended to choose hardware pin. Filling in -1 means there is no such pin. When a non-hardware pin is selected, not only the pin will output a waveform, but the corresponding hardware pin will also output a waveform.
    u8 l_pin;                                           ///< The low pin of a channel, it is recommended to select the hardware pin. Filling in -1 means there is no such pin. When a non-hardware pin is selected, not only the pin will output a waveform, but the corresponding hardware pin will also output a waveform.
    u8 h_pin_output_ch_num;                             ///< This parameter is only valid when the high pin selects a non-hardware pin. Select which gpio_output_channle to use, value: 0~2.
    u8 l_pin_output_ch_num;                             ///< This parameter is only valid when the high pin selects a non-hardware pin. Select which gpio_output_channle to use, value: 0~2. It cannot be the same as the value of h_pin_output_ch_num.
    u8 complementary_en;                                ///<Whether the waveforms output by the two pins of this channel need to be complementary. 1: Synchronous, 0: Complementary
};




#endif

