
#ifndef _AUDIO_VOICE_CHANGER_API_H_
#define _AUDIO_VOICE_CHANGER_API_H_

#include "media/voiceChanger_api.h"
#include "media/audio_stream.h"
typedef struct _voice_changer_hdl {
    VOICECHANGER_FUNC_API *ops;
    void *workbuf;
    VOICECHANGER_PARM parm;

    struct audio_stream_entry entry;	// Audio streaming port
    struct list_head hentry;                        //
    u32 sample_rate;
    u32 voice_changer_name;
    u8 update;
    u8 status;
} voice_changer_hdl;
/*
 *Get the default parameters of the voice changing module; if the default parameters are not passed when opening, the internal default parameters will be used.
 *Only used to get the initial value. Real-time parameters are stored in the return handle parm of open
 */
extern VOICECHANGER_FUNC_API *get_voiceChanger_func_api();
/*
 *Open the voice changing module
 */
voice_changer_hdl *audio_voice_changer_open(VOICECHANGER_PARM *param, u32 sample_rate, u32 voice_changer_name);
/*
 *Voice changing module is closed
 */
void audio_voice_changer_close(voice_changer_hdl *hdl);
/*
 *Voice changing module parameter update
 */
void audio_voice_changer_update_parm(u32 voice_changer_name, VOICECHANGER_PARM *parm);
/*
 *Voice changing module data processing
 */
int audio_voice_changer_run(voice_changer_hdl *hdl, s16 *indata, s16 *outdata, int len, u8 ch_num);
/*
 *Voice changing module pause processing
 */
void audio_voice_changer_bypass(u32 voice_changer_name, u32 bypass);
#endif

#ifndef RUN_NORMAL
#define RUN_NORMAL  0
#endif

#ifndef RUN_BYPASS
#define RUN_BYPASS  1
#endif

