#ifndef PCM_DECODER_H
#define PCM_DECODER_H


#include "media/includes.h"


struct pcm_decoder {
    u16 ch_num : 4;			// Number of channels
    u16 output_ch_num : 4;	// Number of output channels
    u16 output_ch_type : 4;	// Output channel type
    u16 dec_no_out_sound : 1;	// Decoding does not directly output sound (for tws forwarding)
    u16 sample_rate;	// Sampling rate
    struct audio_decoder decoder;	// Decode handle
    void *read_priv;	// Data acquisition private handle
    int (*read_data)(void *priv, void *buf, int len);	// data acquisition
};

// Turn on pcm decoding
int pcm_decoder_open(struct pcm_decoder *, struct audio_decoder_task *decode_task);
// Turn off pcm decoding
void pcm_decoder_close(struct pcm_decoder *dec);
// Set the pcm decoding event callback interface
void pcm_decoder_set_event_handler(struct pcm_decoder *dec,
                                   void (*handler)(struct audio_decoder *, int, int *), u32 maigc);
// Set the pcm decoding data acquisition interface
void pcm_decoder_set_read_data(struct pcm_decoder *dec, int (*read_data)(void *priv, void *buf, int len), void *read_priv);
// Set the pcm decoding data processing interface
void pcm_decoder_set_data_handler(struct pcm_decoder *dec,
                                  int (*data_handler)(struct audio_stream_entry *,  struct audio_data_frame *in, struct audio_data_frame *out));

#endif /*PCM_DECODER_H*/

