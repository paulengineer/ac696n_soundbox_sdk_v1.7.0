#ifndef _SOUND_TRACK_2_P_X_H_
#define _SOUND_TRACK_2_P_X_H_

#include "app_config.h"
#include "clock_cfg.h"
#include "media/includes.h"
#include "asm/includes.h"
#include "media/eq_config.h"
#include "media/effects_adj.h"
#include "audio_effect/audio_eff_default_parm.h"
#include "application/audio_vocal_tract_synthesis.h"
#include "audio_config.h"

//Low pass total gain adjustment
void low_bass_set_global_gain(float left_global_gain, float right_global_gain);
//High-order low-pass filter coefficient callback
int low_bass_eq_get_filter_info_demo(void *_eq, int sr, struct audio_eq_filter_info *info);

//After adding the left and right channels, divide by 2, and then invert the left or right channels.
int stream_rl_rr_mix_data_handler(struct audio_stream_entry *entry,  struct audio_data_frame *in);
#endif/*_SOUND_TRACK_2_P_X_H_*/




