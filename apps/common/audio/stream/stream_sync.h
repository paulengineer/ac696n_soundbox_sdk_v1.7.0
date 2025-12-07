#ifndef __STREAM_SYNC_H__
#define __STREAM_SYNC_H__

#include "system/includes.h"
#include "media/includes.h"

struct stream_sync_info {
    u16 i_sr;
    u16 o_sr;
    u8	ch_num;
    int begin_per;		// starting percentage
    int top_per;		// maximum percentage
    int bottom_per;		// minimum percentage
    u8 inc_step;		// Each adjustment increases the pace
    u8 dec_step;		// Decrease pace with each adjustment
    u8 max_step;		// maximum adjustment pace
    void *priv;			// Get total,get size private handle
    int (*get_total)(void *priv);	// Get the total length of buf
    int (*get_size)(void *priv);	// Get buf data length
};

struct __stream_sync_cb {
    void *priv;			// Get total,get size private handle
    int (*get_total)(void *priv);	// Get the total length of buf
    int (*get_size)(void *priv);	// Get buf data length
};


struct __stream_sync {
    s16 *out_buf;
    int out_points;
    int out_total;
    u16 sample_rate;
    struct __stream_sync_cb cb;
    struct audio_buf_sync_hdl sync;
    struct audio_stream_entry entry;
};

struct __stream_sync *stream_sync_open(struct stream_sync_info *info, u8 always);
void stream_sync_close(struct __stream_sync **hdl);
void stream_sync_resume(struct __stream_sync *hdl);

#endif// Stream sync h

