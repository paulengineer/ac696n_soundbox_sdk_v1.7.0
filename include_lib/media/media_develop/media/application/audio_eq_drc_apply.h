#ifndef _EQ_APPLY_H_
#define _EQ_APPLY_H_


#include "system/includes.h"
#include "media/audio_stream.h"
#if 0
#include "application/eq_config.h"

#define DECREASE_MEM  1  //Reduce output buf usage
struct audio_eq_drc_parm {
    u8 eq_en: 1;				//Whether eq is enabled 1: Enabled 0: Disabled
    u8 drc_en: 1;           //Whether drc is enabled 1: Enable 0: Disable
    u8 high_bass: 1;        //Whether high and bass are enabled, 1: Enabled 0: Disabled
    u8 async_en: 1;         //Whether to enable asynchronous eq 1: Enable 0: Disable
    u8 out_32bit: 1;        //Whether to output 32bit after eq 1: enable: 0 close
    u8 divide_en: 1;        //Whether the eq drc effect of each channel is independent, 0: use the same effect
    u8 mode_en: 1;          //Whether it is supported to use the default coefficient table for eq when there is no offline file
    u8 online_en: 1;        //Whether online debugging is supported 1: Supported 0: Not supported
    u8 ch_num: 3;           //Input data channel number
    u8 eq_name;             //eq_name of FL FR channel. Normal music eq uses song_eq_mode, call downlink eq uses call_eq_mode.
    u32 sr;                 //sampling rate

    audio_eq_filter_cb eq_cb; //Callback function to get the eq coefficient
    audio_drc_filter_cb drc_cb;//Get the callback of drc coefficient
};
/*
*cmd:
*/
#define AUDIO_EQ_SET_CH        0
#define AUDIO_EQ_CLR_DAT       1
#define AUDIO_EQ_HIGH          2
#define AUDIO_EQ_BASS          3
#define AUDIO_EQ_GET_DATA_LEN  4
#define AUDIO_EQ_HIGH_BASS_DIS 5


struct high_bass {
    int freq;     //Write 0 for frequency, the default 125hz and 12khz will be used internally
    int gain;    //Gain range -12~12
};

typedef struct eq_fade {
    u16 tmr;
    int cur_gain[2];
    int use_gain[2];
} audio_eq_fade_cfg;


struct audio_eq_drc {
    struct audio_eq *eq;
    struct audio_drc *drc;
    struct eq_fade *fade_cfg;//Treble and bass coefficient table

    s16 *eq_out_buf;
    int out_buf_size;
    int eq_out_points;
    int eq_out_total;
    u8 high_bass_dis;

    struct audio_eq_drc_parm parm;
    struct audio_stream_entry entry;	//Audio stream entry
};


/*------------------------------------------------------------------------------------------*/
/**@brief Open eq drc and support access to audio_stream
   @param parm: function parameters, see structure definition for details
   @return returns eq drc handle
   @note
*/
/*------------------------------------------------------------------------------------------*/
struct audio_eq_drc *audio_eq_drc_open(struct audio_eq_drc_parm *parm);
/*------------------------------------------------------------------------------------------*/
/**@brief eq drc accesses the audio stream and data processing callback
   @param entry: data flow node
   @param in: input data structure
   @param out: output data structure
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
void audio_eq_drc_close(struct audio_eq_drc *hdl);

/*------------------------------------------------------------------------------------------*/
/**@brief parameter update
   @param hdl: handle
   @param cmd: command
   @param parm: parameter
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
int  audio_eq_drc_parm_update(struct  audio_eq_drc  *hdl,  u32 cmd, void  *parm);




/*------------------------------------------------------------------------------------------*/
/**@brief audio_eq_open is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param *parm: eq parameter handle, see the structure struct audio_eq_param for parameters details
   @return eq handle
   @note
*/
/*------------------------------------------------------------------------------------------*/
struct audio_eq *audio_dec_eq_open(struct audio_eq_param *parm);
/*------------------------------------------------------------------------------------------*/
/**@brief audio_eq_close is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param eq handle
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
void audio_dec_eq_close(struct audio_eq *eq);

/*------------------------------------------------------------------------------------------*/
/**@brief audio_drc_open is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param *parm: drc parameter handle, see the structure struct audio_drc_param for parameters details
   @return eq handle
   @note
*/
/*------------------------------------------------------------------------------------------*/
struct audio_drc *audio_dec_drc_open(struct audio_drc_param *parm);
/*------------------------------------------------------------------------------------------*/
/**@brief audio_drc_close is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param drc handle
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
void audio_dec_drc_close(struct audio_drc *drc);
#endif
#endif
