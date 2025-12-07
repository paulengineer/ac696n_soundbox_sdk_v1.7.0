
#ifndef _AUDIO_DEC_FM_H_
#define _AUDIO_DEC_FM_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "media/audio_decoder.h"
#include "mic_effect.h"

// Fm data filling
void fm_sample_output_handler(s16 *data, int len);
// Fm decoding release
void fm_dec_relaese();

// Fm decoding starts
int fm_dec_start();
// Open fm decoding
int fm_dec_open(u8 source, u32 sample_rate);
// Turn off fm decoding
void fm_dec_close(void);
// Fm decoding restarts
int fm_dec_restart(int magic);
// Push fm decoding restart command
int fm_dec_push_restart(void);
// Pause/start FM decoding mix ch output
void fm_dec_pause_out(u8 pause);

/*************************inein pcm enc*************************************/
// fm recording stops
void fm_pcm_enc_stop(void);
// Fm recording starts
int fm_pcm_enc_start(void);
// Check if fm is recording
bool fm_pcm_enc_check();

#endif
