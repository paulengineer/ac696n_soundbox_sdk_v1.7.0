
#ifndef _AUDIO_BFILT_API_H_
#define _AUDIO_BFILT_API_H_
#include "typedef.h"
#include "application/filtparm_api.h"

typedef struct _bfilt_open_parm {
    u32 sr; //Input audio sample rate
} bfilt_open_parm;

typedef struct _bfilt_update_parm {
    int freq;//Filter center frequency
    int bandwidth; //bandwidth
    s16 iir_type;//filter type
    s16 filt_num;//Which filter

    int *filt_tar_tab;//Filter coefficient table output target address
    int gain;//Gain
} audio_bfilt_update_parm;


typedef struct _bfilt_hdl {
    BFILT_FUNC_API *ops;
    void *work_buf;
    u8 bfilt_en: 1;
    u8 update: 1;
    bfilt_open_parm parm;
} audio_bfilt_hdl;

audio_bfilt_hdl *audio_bfilt_open(bfilt_open_parm *parm);
void audio_bfilt_close(audio_bfilt_hdl *hdl);
void audio_bfilt_init_cal(audio_bfilt_hdl *hdl, audio_bfilt_update_parm *parm);
void audio_bfilt_cal_coeff(audio_bfilt_hdl *hdl, audio_bfilt_update_parm *parm);
#endif

