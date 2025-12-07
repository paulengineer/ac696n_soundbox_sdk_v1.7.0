
#ifndef _AUDIO_DEC_LINEIN_H_
#define _AUDIO_DEC_LINEIN_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "media/audio_decoder.h"

// Linein decoding release
void linein_dec_relaese();
// Linein decoding starts
int linein_dec_start();

// Turn on linein decoding
int linein_dec_open(u8 source, u32 sample_rate);
// Turn off linein decoding
void linein_dec_close(void);
// Linein decoding restarts
int linein_dec_restart(int magic);
// Push linein decoding restart command
int linein_dec_push_restart(void);

/*************************linein pcm enc*************************************/
// linein recording stops
void linein_pcm_enc_stop(void);
// Linein recording starts
int linein_pcm_enc_start(void);
// Check if linein is recording
bool linein_pcm_enc_check();

#endif
