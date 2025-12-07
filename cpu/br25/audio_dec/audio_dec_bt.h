
#ifndef _AUDIO_DEC_BT_H_
#define _AUDIO_DEC_BT_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "media/audio_decoder.h"

// A2dp or esco is playing
u8 bt_audio_is_running(void);
// A2dp is playing
u8 bt_media_is_running(void);
// Esco is playing
u8 bt_phone_dec_is_running();;

// Turn on a2dp decoding
int a2dp_dec_open(int media_type);
// Turn off a2dp decoding
int a2dp_dec_close();

// Open esco decoding
int esco_dec_open(void *, u8);
// Turn off esco decoding
void esco_dec_close();

// A2dp transfer aborted
void __a2dp_drop_frame(void *p);

#endif

