
#ifndef _AUDIO_VOCAL_REMOVE_API_H_
#define _AUDIO_VOCAL_REMOVE_API_H_

#include "system/includes.h"
#include "media/includes.h"

typedef struct _vocal_remove_open_parm {
    u8 channel;//Enter the number of audio channels
} vocal_remove_open_parm;


typedef struct _vocal_remove_hdl {
    u32 vocal_remove_dis: 1;
    vocal_remove_open_parm o_parm;
    struct audio_stream_entry entry;	// Audio streaming port
} vocal_remove_hdl;
/*----------------------------------------------------------------------------*/
/**@brief audio_vocal_remove_open Vocal removal is on
   @param *_parm: initialization parameters, see structure vocal_remove_open_parm for details
   @return handle
   @note
*/
/*----------------------------------------------------------------------------*/
vocal_remove_hdl *audio_vocal_remove_open(vocal_remove_open_parm *_parm);

/*----------------------------------------------------------------------------*/
/**@brief audio_vocal_remove_close vocal close processing
   @param _hdl: handle
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_vocal_remove_close(vocal_remove_hdl *_hdl);


/*----------------------------------------------------------------------------*/
/**@brief audio_vocal_remove_sw running process switch processing
   @param _hdl: handle
   @param dis: 0: Vocal cancellation is valid 1: Vocal cancellation is invalid
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_vocal_remove_sw(vocal_remove_hdl *_hdl, u32 dis);

#endif

