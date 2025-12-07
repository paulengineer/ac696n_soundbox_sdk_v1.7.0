
#ifndef _AUDIO_LOUDNESS_EQ_API_H_
#define _AUDIO_LOUDNESS_EQ_API_H_

#include "media/audio_eq.h"

/*
 *Equal loudness is implemented using eq. In the same data stream, if you need to turn on equal loudness, please turn on the eq total enable and turn off other eqs, such as Bluetooth mode eq.
 * */
typedef struct _equalloudness_open_parm {
    u16 sr;                //Sampling rate
    u8 ch_num;             //Number of channels
    u8 threadhold_vol;     //Trigger equal loudness software digital volume threshold
    int (*vol_cb)(void);   //This function obtains the digital volume of the system software
} loudness_open_parm;


#define LOUDNESS_THREADHOLD_VOL   (15)

typedef struct _equalloudness_hdl {
    struct audio_eq *loudness;   //Use eq to implement equal loudness handle
    u16 loudness_timer;              //Periodically query whether equal loudness timer needs to be triggered
    u8 loudness_en;                  //Equal loudness enable
    u8 prev_status;                  //Record the previous status of the module

    loudness_open_parm o_parm;       //Open the passed parameters
} loudness_hdl;

/*----------------------------------------------------------------------------*/
/**@brief audio_equal_loudness_open, equal loudness open
   @param *_parm: Equal loudness initialization parameters, see the structure loudness_open_parm for details
   @return equal loudness handle
   @note
*/
/*----------------------------------------------------------------------------*/
loudness_hdl *audio_equal_loudness_open(loudness_open_parm *parm);

/*----------------------------------------------------------------------------*/
/**@brief audio_equal_loudness_close equal loudness close processing
   @param _hdl: handle
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_equal_loudness_close(loudness_hdl *hdl);
#endif

