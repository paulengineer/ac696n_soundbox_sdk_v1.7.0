
#ifndef _DRC_API_H_
#define _DRC_API_H_

#include "typedef.h"
#include "sw_drc.h"

struct audio_drc_filter_info {
    struct drc_ch *pch;         //left channel coefficient
    struct drc_ch *R_pch;       //Right channel coefficient
};

typedef int (*audio_drc_filter_cb)(void *drc, struct audio_drc_filter_info *info);

struct audio_drc_param {
    u32 channels : 2;           //Number of channels
    u32 online_en : 1;          //Whether to support online debugging
    u32 remain_en : 1;          //write 1
    u32 stero_div : 1;          //Whether the left and right channels are split into DRC effects, generally write 0
    u32 reserved : 22;
    audio_drc_filter_cb cb;     //Callback function for coefficient update, assigned by user
    u8 drc_name;                //Online debugging is to distinguish the update coefficient according to the drc name, generally write 0
    u8 out_32bit;               //Whether to support 32bit input data processing 1: Enabled 0: Disabled
    u32 sr;                     //Data sampling rate
};

struct audio_drc {
    struct drc_ch sw_drc[2];    //Software drc coefficient address
    u32 sr;                     //Sampling rate
    u32 channels : 2;           //Number of channels
    u32 remain_flag : 1;        //Output data supports remain
    u32 updata : 1;             //Coefficient update flag
    u32 online_en : 1;          //Whether to support online update coefficients
    u32 remain_en : 1;          //Whether to support remain output
    u32 start : 1;              //invalid
    u32 run32bit : 1;           //Whether to enable 32-bit wide data processing 1: Enable 0: Disable
    u32 need_restart : 1;       //Whether it is necessary to re-update the coefficient 1: Yes 0: No
    u32 stero_div : 1;          //Whether to split the left and right channel drc effect, 1: yes 0: no
    audio_drc_filter_cb cb;     //Coefficient update callback
    void *hdl;                  //software drc handle
    void *output_priv;          //Output callback private pointer
    int (*output)(void *priv, void *data, u32 len);//Output callback function
    u32 drc_name;               //Drc logo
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

#endif

