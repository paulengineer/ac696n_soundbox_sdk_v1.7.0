#ifndef __VOICE_CHANGER_DEMO_H_
#define __VOICE_CHANGER_DEMO_H_

#include "system/includes.h"
#include "media/includes.h"
#include "media/audio_voice_changer.h"
#include "media/effects_adj.h"

//The trend of parameter adjustment: the smaller the shiftv, the higher the pitch; the smaller the formant_shift, the brighter the tone.
typedef enum {
    VOICE_CHANGER_NONE,//original sound
    VOICE_CHANGER_UNCLE,//uncle
    VOICE_CHANGER_GODDESS,//goddess
    VOICE_CHANGER_BABY,//Baby sound
    VOICE_CHANGER_MAGIC,//Magical female voice
    VOICE_CHANGER_MONSTER,//monster sound
    VOICE_CHANGER_DONALD_DUCK,//donald duck
    VOICE_CHANGER_MINIONS,//Minions
    VOICE_CHANGER_ROBOT,//Machine sound
    VOICE_CHANGER_WHISPER,//breath sounds
    VOICE_CHANGER_MELODY,//Fixed melody tone
    VOICE_CHANGER_FEEDBACK,//modulated tone

    VOICE_CHANGER_MAX,

} VOICE_CHANGER_MODE;


voice_changer_hdl *audio_voice_changer_open_demo(u32 voice_changer_name, u32 sample_rate);
void audio_voice_changer_close_demo(voice_changer_hdl *hdl);
void audio_voice_changer_update_demo(u32 voice_changer_name, VOICECHANGER_PARM *parm, u32 bypass);
void audio_voice_changer_mode_switch(u32 voice_changer_name, VOICE_CHANGER_MODE voice_changer_mode);



#endif
