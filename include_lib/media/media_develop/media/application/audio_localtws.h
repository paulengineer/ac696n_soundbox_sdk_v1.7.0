/***********************************Jieli tech************************************************
  File : audio_localtws.c
  By   : Huxi
  brief:
  Email: huxi@zh-jieli.com
  date : 2020-06
********************************************************************************************/

#ifndef _AUDIO_LOCALTWS_H_
#define _AUDIO_LOCALTWS_H_

#include "asm/includes.h"
#include "system/includes.h"
#include "media/mixer.h"

#define LOCALTWS_SBC_ENC_IN_SIZE	512
#define LOCALTWS_SBC_ENC_OUT_SIZE	256

#define LOCALTWS_CODE_CONVERT_BUF_LEN		(2 * 1024)

#define LOCALTWS_MEDIA_INFO_LEN		(1)
#define LOCALTWS_MEDIA_FMT_LEN		(LOCALTWS_MEDIA_INFO_LEN+sizeof(u16))	// B0:INFO, B[1-2]:SEQN

#define LOCALTWS_MEDIA_INFO_STOP	(0)		// Special package, stop
#define LOCALTWS_MEDIA_INFO_PAUSE	(0xff)	// Special package, suspended


enum {
    LOCALTWS_GLOBLE_EVENT_MEDIA_START = 1,	// Localtws start event
    LOCALTWS_GLOBLE_EVENT_MEDIA_STOP,		// Localtws stop event
    LOCALTWS_GLOBLE_EVENT_MEDIA_TIMEOUT,	// Localtws timeout event
};

enum {
    LOCALTWS_MEDIA_SEND_PAUSE_START = 1,	// Send pause command
    LOCALTWS_MEDIA_SEND_PAUSE_END,			// Send completed
    LOCALTWS_MEDIA_DEC_PAUSE,				// pause
    LOCALTWS_MEDIA_DEC_PAUSE_RECOVER,		// Pause resume
};

extern const u16 LOCALTWS_MEDIA_BUF_LEN;
extern const u16 LOCALTWS_MEDIA_BUF_LIMIT_LEN;
extern const u16 LOCALTWS_MIXER_BUF_LEN;
extern const u16 LOCALTWS_MEDIA_TO_MS;


// Push data to tws
struct localtws_push_hdl {
    u16 resume_tmr_id;
    u8  wait_resume;
    struct audio_stream_entry entry;	// Audio streaming port
};

// localtws
struct localtws_globle_hdl {
    u16 tmrout;		// Accept timeout
    u16 drop_timer;	// Abort transmission timing
    u16 seqn;		// Transport packet sequence number
    u32 media_value;		// Current localtws media information
    u32 drop_frame_start : 1;	// Abort data transfer
    u32 tws_send_pause : 3;	// Localtws is sending pause command
    u32 tws_stop : 1;		// localtws is stopping
    // u32 mixer_init : 1; //mixer initialization ok
    u32 media_buf_malloc : 1;	// 1: Use malloc. 0: Use fixed address
    u8  fade_ms;			// Fade duration
    u8  fade_out_mute_ms;	// Silence duration after fade-out
    void *media_buf;		// Buf address
    int (*event_cb)(int event, int *parm);
    int (*check_active)();	// Check if it is an active device
    void (*resume)(); 		// Activate decoding
    int (*dec_restart)(); 	// Decoding restarts
    int (*data_abandon)();	// throw away data
    int (*frame_drop)();	// Interrupt transfer
    OS_MUTEX mutex;			// mutually exclusive

    u8 *mixer_buf;			// Mixed buf
    struct audio_mixer mixer;	// mixed output

    struct localtws_push_hdl push;	// Data push
};
extern struct localtws_globle_hdl g_localtws;

// localtws compressed to sbc or mp3
// sbc direct transmission; mp3 will be converted into a format available for localtws and then transmitted
struct localtws_enc_hdl {
    struct audio_encoder encoder;	// encoder
    struct audio_encoder_task *encode_task;	// coding tasks
    s16 *output_frame;		// Encoded output frame
    int output_frame_len;	// Encoding output frame length
    int pcm_frame[LOCALTWS_SBC_ENC_IN_SIZE / 4]; // Audio encoding read data cache
    u8 *output_buf;			// audio cache
    int output_buf_len;		// audio buffer length
    cbuffer_t output_cbuf;	// Audio buffer cbuf
    u32 status : 1;			// encoding status
    u32 dec_is_start : 1;	// Has the subsequent stage started decoding?
    u32 dec_check_start_ok : 1;	// Determine the completion of post-stage decoding

    u8 sbc_fame_cnt;	// Sbc frame packing count
    u8 *sbc_out_buf;	// Sbc framebuffer
    u16 sbc_fame_len;	// Sbc frame length
    u16 sbc_fame_sn;	// SBC frame count
    void *p_sbc_param;	// Sbc encoding parameters

    int (*check_dec_start)(void);	// Check whether the subsequent stage starts decoding
    u32 dec_start_delay_ms;			// How long is the silence delay after starting decoding?
    unsigned long dec_start_time;	// delayed timestamp

    u8 *out_data;		// data flow
    int out_data_total;	// Total length of data stream
    int out_data_len;	// data stream output long
    struct audio_stream_entry entry;	// Audio streaming port
};
extern struct localtws_enc_hdl *localtws_enc;

// Convert data such as mp3 or wma into data that can be used by localtws
struct localtws_code_convert_hdl {
    struct audio_decoder decoder;	// decoder
    struct audio_decoder_task *decode_task;	// decoding task
    u8 file_buf[LOCALTWS_CODE_CONVERT_BUF_LEN];	// Decoded data cache
    cbuffer_t file_cbuf;	// Decode data cbuf
    u32 status : 1;			// decoding status

    u8 *out_data;		// data flow
    int out_data_total;	// Total length of data stream
    int out_data_len;	// data stream output long
    struct audio_stream_entry entry;	// Audio streaming port
};
extern struct localtws_code_convert_hdl *localtws_code_convert;


// Localtws bottom layer collection processing
int localtws_tws_rx_handler_notify(u8 *data, int len, u8 rx);

// Localtws sets the event callback interface (only callbacks are made for inactive devices. Active devices are actively controlled by the upper layer)
void localtws_globle_set_event_cb(int (*event_cb)(int event, int *parm));
// Localtws settings detect active device interface
void localtws_globle_set_check_active(int (*check_active)());
// Localtws settings activation interface
void localtws_globle_set_resume(void (*resume)());
// Localtws sets decoding restart interface
void localtws_globle_set_dec_restart(int (*dec_restart)());
// Localtws sets the data abandonment judgment interface (data abandon returns true to indicate abandoning the data)
void localtws_globle_set_data_abandon(int (*data_abandon)());
// Localtws sets the interruption transmission judgment interface (frame drop returns true to indicate interruption of transmission)
void localtws_globle_set_frame_drop(int (*frame_drop)());

// Localtws media enablement (apply for space and enable tws underlying transmission)
void localtws_media_enable(void);
// Localtws media shutdown enablement (turn off tws underlying transmission and free up space)
void localtws_media_disable(void);
// Localtws converts audio information into transmission information
int localtws_media_set_info(u8 *data, struct audio_fmt *pfmt);
// Localtws converts transmission information into audio information
int localtws_media_get_info(u8 *data, struct audio_fmt *pfmt);

// Localtws pushes audio data
int localtws_media_push_data(struct audio_fmt *pfmt, s16 *data, int len);
// Localtws pushes a byte (timeout waiting for push)
int localtws_media_push_byte(u8 info, int tmrout);
// Localtws pushes an end message (timeout waiting for push)
int localtws_media_send_end(int tmrout);
// Localtws pushes a pause message (timeout waiting for push)
int localtws_media_send_pause(int tmrout);

// Turn on localtws audio data push
int localtws_push_open(void);
// Turn off localtws audio data push
void localtws_push_close(void);

// Open localtws audio conversion and decoding
int localtws_code_convert_open(struct audio_fmt *pfmt);
// Turn off localtws audio conversion decoding
void localtws_code_convert_close(void);
// Localtws conversion activation
void localtws_code_convert_resume(void);
// Localtws converts and writes data
int localtws_code_convert_wfile(struct audio_fmt *pfmt, s16 *data, int len);

// Turn on localtws audio encoding
int localtws_enc_open(struct audio_fmt *pfmt);
// Turn off localtws audio encoding
void localtws_enc_close();
// Localtws encoding sets the data source to processing of stream data
// When the data source is streaming data, silent data needs to be transmitted first to avoid missing numbers when starting playback.
void localtws_enc_set_stream_data_ctrl(int (*check_dec)(void), u32 dly_ms);
// Localtws audio encoding activation
void localtws_enc_resume(void);
// Localtws encoded data writing
int localtws_enc_write(void *priv, s16 *data, int len);
// Localtws audio encoding clear data
void localtws_enc_clear(void);

// Localtws gets the sampling rate supported by sbc encoding
int localtws_enc_sbc_sample_rate_select(int rate, u8 high);

// Start localtws transfer abort
void localtws_drop_frame_start();
// Turn off localtws transmission abort
void localtws_drop_frame_stop();

#endif /*_AUDIO_LOCALTWS_H_*/

