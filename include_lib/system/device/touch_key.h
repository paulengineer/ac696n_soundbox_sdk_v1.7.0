#ifndef DEVICE_TOUCH_KEY_H
#define DEVICE_TOUCH_KEY_H

#include "typedef.h"
#include "asm/plcnt.h"

//Counting reference clock selection, the higher the frequency, the higher the accuracy
enum touch_key_clk {
    TOUCH_KEY_OSC_CLK = 0,
    TOUCH_KEY_MUX_IN_CLK,  //External input, ,generally not used, reserved
    TOUCH_KEY_PLL_192M_CLK,
    TOUCH_KEY_PLL_240M_CLK,
};

struct touch_key_port {
    u8 port; 			//touch button io
    u8 key_value; 		//Key return value
};

struct touch_key_platform_data {
    u8 num; 	//Number of touch buttons;
    u8 clock; 	//Touch the button to select the clock;
    u8 change_gain; 	//Change magnification
    s16 press_cfg;  	//Press the judgment threshold
    s16 release_cfg0; 	//Release judgment threshold 0
    s16 release_cfg1; 	//Release judgment threshold 1
    const struct touch_key_port *port_list; //Touch button list
};

/*=========== touch key API ============= */
//Touch button initialization
int touch_key_init(const struct touch_key_platform_data *touch_key_data);

//Get touch key value
u8 touch_key_get_value(void);


#endif

