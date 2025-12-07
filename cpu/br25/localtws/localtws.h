#ifndef __LOCALTWS_H_
#define __LOCALTWS_H_

#include "application/audio_localtws.h"
#include "media/localtws_decoder.h"

#define LOCALTWS_ENC_FLAG_STREAM		BIT(0)	// The data source is streaming data


// Localtws detects whether it is enabled
int localtws_check_enable(void);

// Localtws Bluetooth event handling
int localtws_bt_event_deal(struct bt_event *evt);

// Turn on localtws encoding
int localtws_enc_api_open(struct audio_fmt *pfmt, u32 flag);
// Turn off localtws encoding
void localtws_enc_api_close(void);
// Localtws encoding writing
int localtws_enc_api_write(s16 *data, int len);

// Localtws settings wait for a2dp status
void localtws_set_wait_a2dp_start(u8 flag);

// Localtws startup (actively called by active devices)
void localtws_start(struct audio_fmt *pfmt);
// Localtws stops (actively called by active device)
void localtws_stop(void);

// Turn on localtws decoding
int localtws_dec_open(u32 value);
// Turn off localtws decoding
int localtws_dec_close(u8 drop_frame_start);
// Localtws has been opened
u8 localtws_dec_is_open(void);
// Localtws decoding activation
void localtws_dec_resume(void);
// Localtws discards data
int localtws_media_dat_abandon(void);
// Localtws suspended
void localtws_dec_pause(void);
// Localtws has started decoding
int localtws_dec_out_is_start(void);

// Localtws pause control
void localtws_decoder_pause(u8 pause);


#endif /*__LOCALTWS_H_*/

