
#ifndef _DRC_API_H_
#define _DRC_API_H_

#include "typedef.h"
#include "media/sw_drc.h"
#include "media/audio_stream.h"
#include "system/init.h"

#define CROSSOVER_EN BIT(0)   //Multiband divider enable
#define MORE_BAND_EN BIT(1)   //After multi-band frequency division, perform full-band processing again to enable
struct audio_drc_filter_info {
    CrossOverParam_TOOL_SET *crossover;
    wdrc_struct_TOOL_SET *wdrc;
    // struct drc_ch *pch; //Left channel coefficient
    // struct drc_ch *R_pch; //Right channel coefficient
};

typedef int (*audio_drc_filter_cb)(void *drc, struct audio_drc_filter_info *info);

struct audio_drc_param {
    audio_drc_filter_cb cb;     //Callback function for coefficient update, assigned by user
    u32 sr;                     //Data sampling rate
    u8 drc_name;                //Online debugging logo
    u8 out_32bit;               //Whether to support 32bit input data processing 1: Enabled 0: Disabled
    u8 nband;                   //After multi-banding, enable full-band processing again.
    u8 channels;           //Number of channels (channels|(L_wdrc)) or (channels|(R_wdrc))
    CrossOverParam_TOOL_SET *crossover;
    wdrc_struct_TOOL_SET *wdrc;//[0]low  [1]mid  [2]high  [3]whole
};

struct audio_drc {
    CrossOverParam_TOOL_SET *crossover_inside;//
    wdrc_struct_TOOL_SET *wdrc_inside;
    CrossOverParam_TOOL_SET *crossover;//
    wdrc_struct_TOOL_SET *wdrc;

    u32 sr;                     //Sampling rate
    u8 channels;           //Number of channels (channels|(l wdrc)) or (channels|(r wdrc))
    u8 updata;             //Coefficient update flag
    u8 run32bit;           //Whether to enable 32-bit wide data processing 1: Enable 0: Disable
    u8 need_restart;       //Whether it is necessary to re-update the coefficient 1: Yes 0: No
    u8 other_band;
    audio_drc_filter_cb cb;     //Coefficient update callback
    void *hdl;                  //software drc handle
    void *output_priv;          //Output callback private pointer
    int (*output)(void *priv, void *data, u32 len);//Output callback function
    u32 drc_name;               //Drc logo
    struct list_head hentry;                         //

    struct audio_stream_entry entry;	// Audio streaming port
};



/*----------------------------------------------------------------------------*/
/**@brief drcOpen
   @param drc: handle
   @param param:drc opens the incoming parameters
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_drc_open(struct audio_drc *drc, struct audio_drc_param *param);
/*----------------------------------------------------------------------------*/
/**@brief drc sets the output data callback
   @param drc: handle
   @param *output: output callback
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_drc_set_output_handle(struct audio_drc *drc, int (*output)(void *priv, void *data, u32 len), void *output_priv);
/*----------------------------------------------------------------------------*/
/**@brief drc sets the sampling rate
   @param drc: handle
   @param sr: sampling rate
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_drc_set_samplerate(struct audio_drc *drc, int sr);
/*----------------------------------------------------------------------------*/
/**@brief drc sets whether to process 32bit input data
   @param drc: handle
   @param run_32bit:1：32bit 0:16bit
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_drc_set_32bit_mode(struct audio_drc *drc, u8 run_32bit);
/*----------------------------------------------------------------------------*/
/**@brief drc start
   @param drc: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_drc_start(struct audio_drc *drc);
/*----------------------------------------------------------------------------*/
/**@brief drc data processing
   @param drc: handle
   @param *data: input data address
   @param len: input data length
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_drc_run(struct audio_drc *drc, s16 *data, u32 len);
/*----------------------------------------------------------------------------*/
/**@brief drcClose
   @param drc: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_drc_close(struct audio_drc *drc);


/*----------------------------------------------------------------------------*/
/**@brief audio_drc_open is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param *parm: drc parameter handle, see the structure struct audio_drc_param for parameters details
   @return eq handle
   @note
*/
/*----------------------------------------------------------------------------*/
struct audio_drc *audio_dec_drc_open(struct audio_drc_param *parm);
/*----------------------------------------------------------------------------*/
/**@brief audio_drc_close is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param drc handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_dec_drc_close(struct audio_drc *drc);

/*----------------------------------------------------------------------------*/
/**@brief audio_drc_run is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param drc handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_dec_drc_run(struct audio_drc *drc, s16 *data, u32 len);
/*
 *Frequency divider coefficient update interface
 * */
void cur_crossover_set_update(u32 drc_name, CrossOverParam_TOOL_SET *crossover_parm);
/*
 *drc coefficient update interface
 *type: 0, 1, 2, 3 (default low\min\high\whole), use 0 for all bands
 *wdrc_parm:drc coefficient
 * */
void cur_drc_set_update(u32 drc_name, u8 type, void *wdrc_parm);
/*
 *drc Whether to bypass the interface
 *type: 0, 1, 2, 3 (default low\min\high\whole), use 0 for all bands
 *bypass:1 drc does not run, 0: runs normally
 * */
void cur_drc_set_bypass(u32 drc_name, u8 tar, u8 bypass);
/*
 *Internal function
 * */
void audio_drc_init(void);
/*
 *drc coefficient callback
 * */
int drc_get_filter_info(void *_drc, struct audio_drc_filter_info *info);
/*
 *Get the currently running drc pointer through drc_name
 * */
struct audio_drc *get_cur_drc_hdl_by_name(u32 drc_name);
#endif

