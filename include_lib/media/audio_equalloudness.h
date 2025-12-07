
#ifndef _AUDIO_LOUDNESS_API_H_
#define _AUDIO_LOUDNESS_API_H_

#include "system/includes.h"
#include "media/includes.h"
#include "equalloudness/loudness_api.h"

typedef struct _equalloudness_open_parm {
    u16 sr;               //Sampling rate
    u8 channel;           //Number of channels
    u8 threadhold_vol;    //Trigger equal loudness software digital volume threshold

    int (*alpha_cb)(float *alpha, u8 *volume, u8 threadhold_vol);//This function returns the alpha value based on the digital volume of the system software.
} equalloudness_open_parm;

typedef struct _equalloudness_update_parm {
    u8 threadhold_vol;    //Trigger equal loudness software digital volume threshold
} equalloudness_update_parm;


typedef struct _equalloudness_hdl {
    void *work_buf;       //Software equal loudness running handle and buf
    OS_MUTEX mutex;       //mutex lock

    /*output offset*/
    u32 out_buf_size;     //Output buf size
    s16 *out_buf;         //Output buf address
    u32 out_points;       //The number of points currently output
    u32 out_total;        //Output the total points of buf

    void *buf;            //Enter buf
    cbuffer_t cbuf;       //The software equals loudness and processes fixed-length data each time. Here, cbuf is used to manage the input.
    u8 init_ok: 1;        //Is initialization completed?
    u8 prev_vol;          //Record the digital volume of the current data flowing in

    equalloudness_open_parm o_parm;   //When opening, pass in parameters

    struct audio_stream_entry entry;	// Audio streaming port
} equal_loudness_hdl;

/*----------------------------------------------------------------------------*/
/**@brief audio_equal_loudness_open, equal loudness open
   @param *_parm: equal loudness initialization parameters, see the structure equalloudness_open_parm for details
   @return equal loudness handle
   @note
*/
/*----------------------------------------------------------------------------*/
equal_loudness_hdl *audio_equal_loudness_open(equalloudness_open_parm *_parm);
/*----------------------------------------------------------------------------*/
/**@brief audio_equal_loudness_parm_update equal loudness parameter update
   @param cmd: command
   @param *_parm: parameter pointer
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_equal_loudness_parm_update(equal_loudness_hdl *_hdl, u32 cmd, equalloudness_update_parm *_parm);
/*----------------------------------------------------------------------------*/
/**@brief audio_equal_loudness_close equal loudness close processing
   @param _hdl: handle
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_equal_loudness_close(equal_loudness_hdl *_hdl);
#endif

