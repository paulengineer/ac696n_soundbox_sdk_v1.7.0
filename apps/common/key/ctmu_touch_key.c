#include "key_driver.h"
#include "app_config.h"



#if TCFG_CTMU_TOUCH_KEY_ENABLE
#include "asm/ctmu.h"

#define LOG_TAG_CONST       CTMU
#define LOG_TAG             "[ctmu]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

/*=========== Touch key usage instructions ============= */
//1. Use the ctmu module for counting;

static const struct ctmu_touch_key_platform_data *__this = NULL;

static u8 ctmu_touch_key_get_value(void);
//Button driver scan parameter list
struct key_driver_para ctmu_touch_key_scan_para = {
    .scan_time 	  	  = 10,				//Key scanning frequency, unit: ms
    .last_key 		  = NO_KEY,  		//The last get_value key value is initialized to NO_KEY;
    .filter_time  	  = 2,				//Button debounce delay;
    .long_time 		  = 55,  			//Key press to determine the number of long presses
    .hold_time 		  = (55 + 15),  	//Key press to determine the number of holds
    .click_delay_time = 40,				//The number of delays to wait for combos after the button is lifted
    .key_type		  = KEY_DRIVER_TYPE_CTMU_TOUCH,
    .get_value 		  = ctmu_touch_key_get_value,
};



static u8 ctmu_touch_key_get_value(void)
{
    u8 key = get_ctmu_value();

    if (key != NO_KEY) {
        log_debug("key = %d %x", key, __this->port_list[key].key_value);
        return __this->port_list[key].key_value;
    }

    return NO_KEY;
}


int ctmu_touch_key_init(const struct ctmu_touch_key_platform_data *ctmu_touch_key_data)
{
    __this = ctmu_touch_key_data;
    log_info("ctmu touch_key_init >>>> ");

    return ctmu_init((void *)ctmu_touch_key_data);
}


#endif  /* #if TCFG_CTMU_TOUCH_KEY_ENABLE */

