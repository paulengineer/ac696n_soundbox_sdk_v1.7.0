#include "touch_key.h"
#include "key_driver.h"
#include "app_config.h"


#if TCFG_TOUCH_KEY_ENABLE


/*=========== Touch key usage instructions ============= */
//1. Use the plcnt module for counting;
//2. When configuring parameters, after configuring the clock, you need to debug the values of no_touch_cnt and touch_cnt;

static const struct touch_key_platform_data *__this = NULL;

//Button driver scan parameter list
struct key_driver_para touch_key_scan_para = {
    .scan_time 	  	  = 10,				//Key scanning frequency, unit: ms
    .last_key 		  = NO_KEY,  		//The last get_value key value is initialized to NO_KEY;
    .filter_time  	  = 1,				//Button debounce delay;
    .long_time 		  = 75,  			//Key press to determine the number of long presses
    .hold_time 		  = (75 + 15),  	//Key press to determine the number of holds
    .click_delay_time = 20,				//The number of delays to wait for combos after the button is lifted
    .key_type		  = KEY_DRIVER_TYPE_TOUCH,
    .get_value 		  = touch_key_get_value,
};

#define TOUCH_KEY_DEBUG 		0

#if TOUCH_KEY_DEBUG
#define touch_key_debug(fmt, ...) printf("[TOUCH] "fmt, ##__VA_ARGS__)
#else
#define touch_key_debug(fmt, ...)
#endif


u8 touch_key_get_value(void)
{
    u8 key = get_plcnt_value();

    if (key != NO_KEY) {
        touch_key_debug("key = %d", key);
        return __this->port_list[key].key_value;
    }

    return NO_KEY;
}


int touch_key_init(const struct touch_key_platform_data *touch_key_data)
{
    __this = touch_key_data;
    printf("touch_key_init >>>> ");

    return plcnt_init((void *)touch_key_data);
}


#endif  	/* #if TCFG_TOUCH_KEY_ENABLE */




