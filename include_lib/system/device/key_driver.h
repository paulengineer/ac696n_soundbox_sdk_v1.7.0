#ifndef SYS_KEY_DRIVER_H
#define SYS_KEY_DRIVER_H

#include "typedef.h"



typedef enum __KEY_DRIVER_TYPE {
    KEY_DRIVER_TYPE_IO = 0x0,
    KEY_DRIVER_TYPE_AD,
    KEY_DRIVER_TYPE_RTCVDD_AD,
    KEY_DRIVER_TYPE_IR,
    KEY_DRIVER_TYPE_TOUCH,
    KEY_DRIVER_TYPE_CTMU_TOUCH,
    KEY_DRIVER_TYPE_RDEC,
    KEY_DRIVER_TYPE_SLIDEKEY,
    KEY_DRIVER_TYPE_SOFTKEY,
    KEY_DRIVER_TYPE_BRIGHTNESS,

    KEY_DRIVER_TYPE_MAX,
} KEY_DRIVER_TYPE;



#define NO_KEY 		0xff


#define KEY_NOT_SUPPORT  0x01


struct key_driver_para {
    const u32 scan_time;	//Key scanning frequency, unit ms
    u8 last_key;  			//Last get_value key value
//== used for debounce parameters
    u8 filter_value; 		//Used for button debounce
    u8 filter_cnt;  		//Accumulated value used for key debounce
    const u8 filter_time;	//When filter_cnt accumulates to the base_cnt value, debouncing is effective
//== Used to determine long press and HOLD event parameters
    const u8 long_time;  	//Key press to determine the number of long presses
    const u8 hold_time;  	//Key press to determine the number of holds
    u8 press_cnt;  		 	//Compare with long_time and hold_time, judge long_event and hold_event
//== used to determine combo event parameters
    u8 click_cnt;  			//Clicks
    u8 click_delay_cnt;  	//Delay count of waiting for combo events after the button is lifted
    const u8 click_delay_time;	////The number of delays to wait for combo events after the button is lifted
    u8 notify_value;  		//Delayed key value to be sent
    u8 key_type;
    u8(*get_value)(void);
};

//Combination key mapping key value
struct key_remap {
    u8 bit_value;
    u8 remap_value;
};

struct key_remap_data {
    u8 remap_num;
    const struct key_remap *table;
};

// key_driver API:
extern int key_driver_init(void);



#endif


