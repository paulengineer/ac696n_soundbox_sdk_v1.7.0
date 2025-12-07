#ifndef _COLOR_LED_TABLE_H
#define _COLOR_LED_TABLE_H
#include "color_led_app.h"

#define RED_EN		BIT(0)
#define GREEN_EN	BIT(1)
#define BLUE_EN		BIT(2)
/*
description:
	This step can set the RGB light to be in a specific color state and how long it can last.

parameter:
	led_io:
		Corresponds to int color_led_set(const color_cell_t table[], u32 numberofmembers, void (*led_select)(u32 led_io)) interface
	led_io parameters in the led_select callback interface
	show_time: the duration of this step, unit ms, 0 means this step lasts indefinitely
	color: The displayed color corresponds to the three primary colors. BIT(0) corresponds to red, BIT(1) corresponds to green, BIT(2) corresponds to blue, and BIT(3) is reserved and unused.
 * */
#define COLOR_TYPE_COLOR_INIT(led_io,show_time,color) {COLOR_TYPE_SET,led_io,show_time,color,0x11223344,0x11223344}
/*
description:
	This step allows the current control to jump to a specific step to achieve loop control.

parameter:
	back_step: Return to the step value relative to the starting position
	loop_num: Number of loops
 * */
#define COLOR_TYPE_LOOP_INIT(back_step,loop_num) {COLOR_TYPE_LOOP,0xffffffff,0,0x11223344,loop_num,back_step}
/*
description:
	This step can realize the breathing light effect control of RGB lights. You can select certain RGB colors for breathing light control, while other lights remain in the start_color state. You can also choose
	Each color of the RGB light starts with PWM increasing or PWM decreasing.

parameter:
	show_time: the duration of this step, unit ms, 0 means this step lasts indefinitely
	start_color: Start color setting
	color_sel: Select a specific light in the RGB light to change the breathing light effect. BIT(0) corresponds to red, BIT(1) corresponds to green, and BIT(2) corresponds to blue. '1' is for breathing light effect, and '0' is
		Maintain the state of start_color.
	start_direction: Whether each color light of RGB light starts with PWM increasing or PWM decreasing. BIT(0) corresponds to red, BIT(1) corresponds to green, BIT(2) corresponds to blue, ‘1’ is increasing, ‘0’
		for decreasing.
	step_time: The time for each increment or decrement of one step length.
	step: Increasing or decrementing RGB value for each step. For example, R is currently 0xA8, the direction is decreasing, the step is 2, and R will become 0xA6 at the next step_time.
	floor: the minimum value of decrement. When the decrement value is less than floor, the direction will automatically change to increasing.
	ceil: The maximum value of increment. When the increment is greater than ceil, the direction will automatically change to decrease.
	display_time_by_step: displayed time, the time unit is "step_time"
 * */
#define BREATH_RGB_SEL(R,G,B) (R|G|B)
#define BREATH_RGB_DIR_UP(R,G,B) (R|G|B)
#define COLOR_TYPE_BREATH_INIT(led_io,show_time,start_color,color_sel,start_direction,step_time,step,floor,ceil) \
			{COLOR_TYPE_PWM,led_io,show_time,0x11223344,0x11223344,0x11223344,\
				start_color,color_sel,start_direction,0,step_time,step,floor,ceil,0}
#define COLOR_TYPE_BREATH_MEASURE_BY_STEP_INIT(led_io,display_time_by_step,start_color,color_sel,start_direction,step_time,step,floor,ceil) \
			{COLOR_TYPE_PWM,led_io,0,0x11223344,0x11223344,0x11223344,\
				start_color,color_sel,start_direction,0,step_time,step,floor,ceil,display_time_by_step}

/*
description:
	Add an end sign, and the effect is black (all lights go out), which lasts forever. Prevent table irregularities from causing control out of bounds.

parameter:
 * */
#define COLOR_END() COLOR_TYPE_COLOR_INIT(0xffffffff,0,COLOR_BLACK)

#define COLOR_TABLE_REGISTER(name) const u32 name##_size = sizeof(name) / sizeof(name[0]);
#define COLOR_TABLE_EXTERN(name) \
	extern const color_cell_t name[];\
	extern const u32 name##_size;

COLOR_TABLE_EXTERN(color_table_demo1);
COLOR_TABLE_EXTERN(color_table_sunset);
COLOR_TABLE_EXTERN(color_table_nice_emotion);
COLOR_TABLE_EXTERN(color_table_blue_breath);
COLOR_TABLE_EXTERN(color_table_green_breath);
COLOR_TABLE_EXTERN(color_table_red_breath);
COLOR_TABLE_EXTERN(color_table_wonderful_breath);
COLOR_TABLE_EXTERN(color_table_nightlight);
COLOR_TABLE_EXTERN(color_table_candlelight);
COLOR_TABLE_EXTERN(color_table_heartbeat);
COLOR_TABLE_EXTERN(color_table_rainbow);
COLOR_TABLE_EXTERN(color_table_colorful_twinkle_slow);
COLOR_TABLE_EXTERN(color_table_colorful_twinkle_mid);
COLOR_TABLE_EXTERN(color_table_colorful_twinkle_fast);
COLOR_TABLE_EXTERN(color_table_twinkle_base);
COLOR_TABLE_EXTERN(color_table_light_base);
COLOR_TABLE_EXTERN(color_table_stage);
COLOR_TABLE_EXTERN(color_table_colorful_twinkle_pause);

#endif
