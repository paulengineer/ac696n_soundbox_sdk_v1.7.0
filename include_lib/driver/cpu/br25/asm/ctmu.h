#ifndef _CTMU_DRV_H_
#define _CTMU_DRV_H_

#include "typedef.h"

#define CTMU_KEY_CH_MAX		3

typedef struct _CTMU_KEY_VAR {
    s32 touch_release_buf[CTMU_KEY_CH_MAX]; 		//Key release value filter buffer
    u16 touch_cnt_buf[CTMU_KEY_CH_MAX];			//Key count value filter buffer
    s16 FLT1CFG1;					//Filter 1 configuration parameter 1
    s16 FLT1CFG2;					//Filter 1 configuration parameter 2, equal to (-RELEASECFG0)<<FLT1CFG0
    s16 PRESSCFG;					//Press the judgment threshold
    s16 RELEASECFG0;				//Release judgment threshold 0
    s16 RELEASECFG1;				//Release judgment threshold 1
    s8  FLT0CFG;					//Filter 0 configuration parameters (0/1/2/3)
    s8  FLT1CFG0;					//Filter 1 configuration parameter 0
    u16 touch_key_state;			//The key status flag may be interrupted and rewritten at any time. The key processing program needs to copy this flag before processing.
    u8  touch_init_cnt[CTMU_KEY_CH_MAX];				//Initialize the counter, initialize when it is not 0
} sCTMU_KEY_VAR;


struct ctmu_key_port {
    u8 port; 			//touch button io
    u8 key_value; 		//Key return value
};

struct ctmu_touch_key_platform_data {
    u8 num; 	//Number of touch buttons
    s16 press_cfg;  	//Press the judgment threshold
    s16 release_cfg0; 	//Release judgment threshold 0
    s16 release_cfg1; 	//Release judgment threshold 1
    const struct ctmu_key_port *port_list;
};

/*=========== ctmu API ============= */
//ctmu initialization
int ctmu_init(void *_data);

//Get plcnt key status
u8 get_ctmu_value(void);


#endif /* #ifndef _CTMU_DRV_H_ */

