#ifndef ESCO_DECODER_H
#define ESCO_DECODER_H


#include "media/includes.h"


struct esco_decoder {
    u32 coding_type;	// Decoding type
    u16 sample_rate;	// Decoding sample rate
    u16 start : 1;		// Decoding starts
    u16 enc_start : 1; 	// Picking up mic starts
    u8 ch_num;			// Number of decoded channels
    u8 out_ch_num;		// Number of decoded output channels
    u8 offset;			// frame data offset
    u8 data_len;		// Frame data length
    u8 frame_len;		// Total length of frame data parsing
    u8 esco_len;		// Frame packet length
    u8 frame_get;		// Frame data is obtained
    u8 sync_step;
    u8 join_tws;
    u8 preempt_state;
    volatile u8 wait_resume;
    u16 resume_tmr_id;
    u8 *frame;			// frame data
    u32 hash;			// frame data tag
    int data[15];		// Frame data cache /*ALIGNED(4)*/
    struct audio_decoder decoder;	// decoder
    struct audio_decoder_task *decode_task;	// decoding task
    void *sync;
};

// Open esco decoding
int esco_decoder_open(struct esco_decoder *, struct audio_decoder_task *decode_task);
// Turn off esco decoding
void esco_decoder_close(struct esco_decoder *dec);
// Esco decoding output (if the output is two-channel, there will be channel conversion)
int esco_decoder_output_handler(struct esco_decoder *dec, struct audio_data_frame *in);

void esco_decoder_stream_sync_enable(struct esco_decoder *dec, void *sync, int sample_rate, int delay_time);

void esco_decoder_join_tws(struct esco_decoder *dec);
#endif /*ESCO_DECODER_H*/

