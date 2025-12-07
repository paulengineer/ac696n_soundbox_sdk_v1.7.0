#ifndef FILE_DECODER_H
#define FILE_DECODER_H


#include "media/includes.h"

enum {
    FILE_DEC_STATUS_STOP = 0,	// decoding stopped
    FILE_DEC_STATUS_PLAY,		// Decoding
    FILE_DEC_STATUS_PAUSE,		// decoding pause
    FILE_DEC_STATUS_WAIT_PAUSE,
    FILE_DEC_STATUS_WAIT_PLAY,
    FILE_DEC_STATUS_PAUSE_SUCCESS,
};


struct file_decoder {
    u32 ch_num : 4;			// Number of channels
    u32 output_ch_num : 4;	// Number of output channels
    u32 output_ch_type : 4;	// Output channel type
    u32 status : 3;		// decoding status
    u32 dec_no_out_sound : 1;	// Decoding does not directly output sound (for tws forwarding)
    u32 tmp_pause : 1;	// Interrupted by other decoding, temporarily suspended
    u32 wait_pause : 8;
    u32 dec_total_time;	// How long can it play in total?
    u32 dec_cur_time;	// Current play time
    u32 once_out_cnt;	// Output statistics of decoding once
    u16 resume_tmr_id;
    u16 sample_rate;
    enum audio_channel ch_type;		// Output type
    struct audio_decoder decoder;	// Decode handle
    int remain_len;
    s16 fade_step;
    s16 fade_value;
};

int file_decoder_open(struct file_decoder *dec,
                      const struct audio_dec_input *input,
                      struct audio_decoder_task *decode_task,
                      struct audio_dec_breakpoint *bp,
                      u8 pick);

void file_decoder_close(struct file_decoder *dec);

void file_decoder_set_output_channel(struct file_decoder *dec);

void file_decoder_set_event_handler(struct file_decoder *dec,
                                    void (*handler)(struct audio_decoder *, int, int *), u32 maigc);

bool file_decoder_is_stop(struct file_decoder *file_dec);
bool file_decoder_is_play(struct file_decoder *file_dec);
bool file_decoder_is_pause(struct file_decoder *file_dec);
int file_decoder_pp(struct file_decoder *file_dec);
int file_decoder_FF(struct file_decoder *file_dec, int step);
int file_decoder_FR(struct file_decoder *file_dec, int step);
int file_decoder_get_breakpoint(struct file_decoder *file_dec, struct audio_dec_breakpoint *bp);
int file_decoder_get_total_time(struct file_decoder *file_dec);
int file_decoder_get_cur_time(struct file_decoder *file_dec);
int file_decoder_get_cur_ms_time(struct file_decoder *file_dec);
int file_decoder_get_decoder_type(struct file_decoder *file_dec);

#endif /*FILE_DECODER_H*/

