#ifndef _PLCNT_DRV_H_
#define _PLCNT_DRV_H_

#define TOUCH_KEY_CH_MAX		3

typedef struct _CTM_KEY_VAR {
    s32 touch_release_buf[TOUCH_KEY_CH_MAX]; 		//Key release value filter buffer
    u16 touch_cnt_buf[TOUCH_KEY_CH_MAX];			//Key count value filter buffer
    s16 FLT1CFG1;					//Filter 1 configuration parameter 1
    s16 FLT1CFG2;					//Filter 1 configuration parameter 2, equal to (-RELEASECFG0)<<FLT1CFG0
    s16 PRESSCFG;					//Press the judgment threshold
    s16 RELEASECFG0;				//Release judgment threshold 0
    s16 RELEASECFG1;				//Release judgment threshold 1
    s8  FLT0CFG;					//Filter 0 configuration parameters (0/1/2/3)
    s8  FLT1CFG0;					//Filter 1 configuration parameter 0
    u16 touch_key_state;			//The key status flag may be interrupted and rewritten at any time. The key processing program needs to copy this flag before processing.
    u8  touch_init_cnt[TOUCH_KEY_CH_MAX];				//Initialize the counter, initialize when it is not 0
} sCTM_KEY_VAR;

/*=========== pclcnt API ============= */
//plcnt initialization
int plcnt_init(void *_data);

//Get plcnt key status
u8 get_plcnt_value(void);


#endif  /* _PLCNT_DRV_H_ */


