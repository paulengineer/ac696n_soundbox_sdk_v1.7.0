#ifndef LOCALTWS_DECODER_H
#define LOCALTWS_DECODER_H


#include "media/includes.h"

enum {
    LOCALTWS_DEC_STATUS_STOP = 0,	// decoding stopped
    LOCALTWS_DEC_STATUS_PLAY,		// Decoding
};

struct localtws_decoder {
    u32 ch_num : 4;			// Number of channels
    u32 output_ch_num : 4;	// Number of output channels
    u32 output_ch_type : 4;	// Output channel type
    u32 status : 3;			// decoding status
    u32 read_en : 1;		// Start decoding
    u32 tmp_pause : 1;		// Interrupted by other decoding, temporarily suspended
    u32 need_get_fmt : 1;	// Need to get audio information
    u32 sync_step : 3;
    u32 preempt_state : 4;
    u32 remain_flag : 1;	// Output remaining tokens
    u32 fade_out : 1;		// fade out
    s16 fade_step;			// Number of fade in and fade out steps
    s16 fade_value;			// Fade record values ​​in and out
    u32 fade_out_mute_points;	// Mute points after fading out
    u32 wait_time;
    int begin_delay_time;
    void *sync;
    u16 resume_timeout;
    // u16 drop_samples;
    u32 dec_type;			// Decoding type
    u16 sample_rate;		// Sampling rate
    u16 sbc_header_len;		// Sbc head length
    u8 *tws_ptr;			// Tws data
    u32 tws_len;			// Tws data length
    u32 tws_ulen;			// Tws data usage length
    struct audio_decoder_task *decode_task; // decoding task
    enum audio_channel ch_type;		// Output type
    struct audio_decoder decoder;	// Decode handle
    u8(*tws_master)(void);
};


int localtws_decoder_open(struct localtws_decoder *, struct audio_decoder_task *decode_task);

void localtws_decoder_close(struct localtws_decoder *dec);

void localtws_decoder_set_output_channel(struct localtws_decoder *dec);

void localtws_decoder_stream_sync_enable(struct localtws_decoder *dec,
        void *sync,
        int delay_time,
        u8(*master)(void));

void localtws_decoder_resume_pre(void);

#endif /*A2DP_DECODER_H*/

