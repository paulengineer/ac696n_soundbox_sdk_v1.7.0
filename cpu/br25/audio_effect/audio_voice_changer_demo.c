#include "audio_voice_changer_demo.h"
#include "app_config.h"
#include "audio_effect/audio_eff_default_parm.h"

#undef AUDIO_VOICE_CHANGER_ENABLE
#if defined(TCFG_MIC_VOICE_CHANGER_ENABLE) && TCFG_MIC_VOICE_CHANGER_ENABLE
#define AUDIO_VOICE_CHANGER_ENABLE 1
#else
#define AUDIO_VOICE_CHANGER_ENABLE 0
#endif

#if AUDIO_VOICE_CHANGER_ENABLE
VoiceChangerParam_TOOL_SET music_voice_changer = {//Uncle voice
    .is_bypass = 0,
    .parm.effect_v = EFFECT_VOICECHANGE_PITCHSHIFT,
    .parm.shiftv = 130,
    .parm.formant_shift = 100,
};

voice_changer_hdl *audio_voice_changer_open_demo(u32 voice_changer_name, u32 sample_rate)
{
    VOICECHANGER_PARM parm = {0};
    u32 bypass = 0;
    if (voice_changer_name == AEID_MIC_VOICE_CHANGER) {
#if defined(TCFG_MIC_VOICE_CHANGER_ENABLE) && TCFG_MIC_VOICE_CHANGER_ENABLE
#if defined(TCFG_MIC_EFFECT_ENABLE) && TCFG_MIC_EFFECT_ENABLE
        u8 mode = get_mic_eff_mode();
        memcpy(&parm, &eff_mode[mode].voicechanger_parm.parm, sizeof(VOICECHANGER_PARM));
        bypass = eff_mode[mode].voicechanger_parm.is_bypass;
#endif
#endif
    } else if (voice_changer_name == AEID_MUSIC_VOICE_CHANGER) {
        memcpy(&parm, &music_voice_changer.parm, sizeof(VOICECHANGER_PARM));
        bypass = music_voice_changer.is_bypass;
    }
    voice_changer_hdl *hdl = audio_voice_changer_open(&parm, sample_rate, voice_changer_name);
    audio_voice_changer_bypass(voice_changer_name, bypass);
    return hdl;
}


void audio_voice_changer_close_demo(voice_changer_hdl *hdl)
{
    audio_voice_changer_close(hdl);
}

void audio_voice_changer_update_demo(u32 voice_changer_name, VOICECHANGER_PARM *parm, u32 bypass)
{
    audio_voice_changer_update_parm(voice_changer_name, parm);
    audio_voice_changer_bypass(voice_changer_name, bypass);
}

//Voice changing mode switch
void audio_voice_changer_mode_switch(u32 voice_changer_name, VOICE_CHANGER_MODE voice_changer_mode)
{
    VOICECHANGER_PARM parm = {0};
    switch (voice_changer_mode) {
    case VOICE_CHANGER_NONE://original sound
        audio_voice_changer_bypass(voice_changer_name, RUN_BYPASS);
        break;
    case VOICE_CHANGER_UNCLE://uncle
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 130;
        parm.formant_shift = 100;//Invalid parameter
        parm.effect_v = EFFECT_VOICECHANGE_PITCHSHIFT;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_GODDESS://goddess
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 56;
        parm.formant_shift = 90;
        parm.effect_v = EFFECT_VOICECHANGE_SPECTRUM;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_BABY://Baby sound
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 50;
        parm.formant_shift = 100;//Invalid parameter
        parm.effect_v = EFFECT_VOICECHANGE_PITCHSHIFT;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_MAGIC://Magical female voice
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 75;
        parm.formant_shift = 80;
        parm.effect_v = EFFECT_VOICECHANGE_PITCHSHIFT;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_MONSTER://monster sound
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 160;
        parm.formant_shift = 100;//Invalid parameter
        parm.effect_v = EFFECT_VOICECHANGE_PITCHSHIFT;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_DONALD_DUCK://donald duck
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 60;
        parm.formant_shift = 170;
        parm.effect_v = EFFECT_VOICECHANGE_CARTOON;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_MINIONS://Minions
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 50;
        parm.formant_shift = 60;
        parm.effect_v = EFFECT_VOICECHANGE_CARTOON;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_ROBOT://Machine sound
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 70;
        parm.formant_shift = 80;
        parm.effect_v = EFFECT_VOICECHANGE_ROBORT;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_WHISPER://breath sounds
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 70;
        parm.formant_shift = 80;
        parm.effect_v = EFFECT_VOICECHANGE_WHISPER;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_MELODY://Fixed melody tone
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 70;
        parm.formant_shift = 80;
        parm.effect_v = EFFECT_VOICECHANGE_MELODY;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    case VOICE_CHANGER_FEEDBACK://modulated tone
        audio_voice_changer_bypass(voice_changer_name, RUN_NORMAL);
        parm.shiftv = 150;
        parm.formant_shift = 80;
        parm.effect_v = EFFECT_VOICECHANGE_FEEDBACK;
        audio_voice_changer_update_parm(voice_changer_name, &parm);
        break;
    default:
        break;
    }
}
#endif
