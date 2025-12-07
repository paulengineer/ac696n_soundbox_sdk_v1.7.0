#ifndef A2DP_DECODER_H
#define A2DP_DECODER_H


#include "media/includes.h"



#define A2DP_CODEC_SBC			0x00
#define A2DP_CODEC_MPEG12		0x01
#define A2DP_CODEC_MPEG24		0x02


struct a2dp_decoder {
    u8 start;			// Decoding starts
    u8 ch;				// Number of decoded channels
    u8 output_ch_num;	// Number of decoded output channels
    u8 output_ch_type;	// Decoding output channel type
    u8 header_len;		// Frame header length
    u8 sync_step;
    u8 fetch_lock;
    u8 join_tws;
    u8 state;
    u8 wait_bt_resume;
    u16 seqn;			// Frame number
    s16 drop_samples;
    u16 sample_rate;
    u16 resume_tmr_id;
    u32 resume_time;
    u32 pending_time;
    int wait_time;
    int delay_time;
    int coding_type;	// Decoding type
    enum audio_channel ch_type;	// Channel type
    struct audio_decoder decoder;	// decoder
    void *sync;
};

// Turn on a2dp decoding
int a2dp_decoder_open(struct a2dp_decoder *, struct audio_decoder_task *decode_task);
// Turn off a2dp decoding
void a2dp_decoder_close(struct a2dp_decoder *dec);
// Set a2dp decoding output channel
void a2dp_decoder_set_output_channel(struct a2dp_decoder *dec, u8 ch_num, u8 ch_type);
// Start a2dp transfer aborted
void a2dp_drop_frame_start();
// stop a2dp transfer aborted
void a2dp_drop_frame_stop();

void a2dp_decoder_stream_sync_enable(struct a2dp_decoder *dec, void *sync, int sample_rate, int delay_time);

void a2dp_decoder_join_tws(struct a2dp_decoder *dec);

void a2dp_decoder_resume_from_bluetooth(struct a2dp_decoder *dec);



#endif
