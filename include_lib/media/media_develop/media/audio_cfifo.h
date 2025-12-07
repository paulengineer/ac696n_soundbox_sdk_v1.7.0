/*****************************************************************
>file name : audio_cfifo.h
>author : lichao
>create time : Tue 10 Nov 2020 02:22:37 PM CST
*****************************************************************/
#ifndef _AUDIO_CFIFO_H_
#define _AUDIO_CFIFO_H_
#include "generic/list.h"
#include "typedef.h"

#define WRITE_MODE_BLOCK            0
#define WRITE_MODE_FORCE            1

struct audio_cfifo {
    u8 sample_channel;          /*Number of Fifo sampling channels*/
    s16 *addr;                  /*Fifo first address*/
    u16 sample_size;            /*Fifo sample length*/
    u16 wp;                     /*Fifo write offset*/
    u16 rp;                     /*Fifo read offset*/
    u16 lock_rp;                /*Fifo non-erasable read offset*/
    u16 free_samples;           /*Fifo can write the number of sample points*/
    s16 unread_samples;         /*Number of unread sample points in Fifo*/
    int sample_rate;            /*Audio sampling rate corresponding to Fifo*/
    u32 sw_ptr;
    u32 hw_ptr;
    struct list_head head;      /*Subchannel data link table header*/
};

struct audio_cfifo_channel {
    u8  write_mode;             /*write mode*/
    u16 delay_time;             /*Maximum delay (ms)*/
    u16 rsp;                    /*Read offset*/
    u16 wsp;                    /*write offset*/
    s16 unread_samples;         /*The number of unread sample points in the channel*/
    u16 max_samples;            /*Maximum number of sample points in channel buffer*/
    u32 sw_ptr;
    u32 hw_ptr;
    struct audio_cfifo *fifo;   /*main fifo pointer*/
    struct list_head entry;     /*Channel access entry*/
};

/*************************************************************************
 *Audio cfifo main fifo initialization
 *INPUT: fifo -main fifo structure pointer,
 *buf -fifo buffer address
 *len -fifo buffer length
 *sample_rate -fifo audio sample rate
 *channel -number of fifo audio channels
 *OUTPUT: 0 -success, non-0 -failure.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_init(struct audio_cfifo *fifo, void *buf, int len, int sample_rate, u8 channel);

/*************************************************************************
 *Audio cfifo main fifo reset
 *INPUT: fifo -main fifo structure pointer,
 *buf -fifo buffer address
 *len -fifo buffer length
 *sample_rate -fifo audio sample rate
 *channel -number of fifo audio channels
 *OUTPUT: 0 -success, non-0 -failure.
 *WARNINGS: This is similar to audio_cfifo_init but has different meanings and cannot be used as init.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_reset(struct audio_cfifo *fifo, void *buf, int len, int sample_rate, u8 channel);

/*************************************************************************
 *Add fifo sub-channel
 *INPUT: fifo -main fifo structure pointer,
 *ch -fifo sub-channel
 *delay_time -sub-channel delay
 *write_mode -subchannel write mode
 *OUTPUT: 0 -success, non-0 -failure.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_add(struct audio_cfifo *fifo, struct audio_cfifo_channel *ch, int delay_time, u8 write_mode);

/*************************************************************************
 *Delete fifo sub-channel
 *INPUT: ch -fifo sub-channel
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
void audio_cfifo_channel_del(struct audio_cfifo_channel *ch);

/*************************************************************************
 *Main fifo readings updated
 *INPUT: fifo -main fifo structure pointer, samples -the number of sample points read
 *OUTPUT: The number of successfully updated sample points.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_read_update(struct audio_cfifo *fifo, int samples);

/*************************************************************************
 *Fifo sub-channel data writing
 *INPUT: ch -fifo subchannel, data -data pointer, len -data length
 *OUTPUT: Write the length of fifo.
 *WARNINGS: Forced write mode will return the expected write length regardless of whether it can be written.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_write(struct audio_cfifo_channel *ch, void *data, int len);

/*************************************************************************
 *FIFO sub-channel writes DC data
 *INPUT: ch -fifo sub-channel, data -DC value, len -length
 *OUTPUT: Write the length of fifo.
 *WARNINGS: Forced write mode will return the expected write length regardless of whether it can be written.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_write_fixed_data(struct audio_cfifo_channel *ch, s16 data, int len);

/*************************************************************************
 *fifo subchannel erasure
 *INPUT: ch -fifo sub-channel
 *OUTPUT: Unknown.
 *WARNINGS: To be developed.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_clear(struct audio_cfifo_channel *ch);

/*************************************************************************
 *The main fifo gets the write offset
 *INPUT: fifo -main fifo structure pointer
 *OUTPUT: fifo write offset.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_get_write_offset(struct audio_cfifo *fifo);

/*************************************************************************
 *Main fifo obtains unread sample point query
 *INPUT: fifo -main fifo structure pointer
 *OUTPUT: Number of sample points.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_get_unread_samples(struct audio_cfifo *fifo);

/*************************************************************************
 *The difference in the number of unread sample points between the main fifo and the sub-fifo
 *INPUT: ch -fifo sub-channel
 *OUTPUT: Number of sample points.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_unread_diff_samples(struct audio_cfifo_channel *ch);

/*************************************************************************
 *Number of main fifo channels
 *INPUT: fifo -main fifo structure pointer
 *OUTPUT: Number of channels.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_num(struct audio_cfifo *fifo);

/*************************************************************************
 *The main fifo sets the non-erasable area of the read sample points
 *INPUT: fifo -main fifo structure pointer, samples -the number of non-erasable sample points
 *OUTPUT : None.
 *WARNINGS: Special processing, no need to understand, only used as a developer.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
void audio_cfifo_set_readlock_samples(struct audio_cfifo *fifo, int samples);

/*************************************************************************
 *fifo uses callback to read the valid mixed data of the channel
 *INPUT: fifo -main fifo structure pointer
 *offset -read offset
 *samples -read the number of sample points
 *priv -callback private pointer
 *read_callback -read callback
 *OUTPUT: Read length.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_read_with_callback(struct audio_cfifo *fifo, int offset, int samples,
                                   void *priv, int (*read_callback)(void *priv, void *data, int len));

/*************************************************************************
 *FIFO sub-channel unread sample point query
 *INPUT: ch -fifo sub-channel
 *OUTPUT: Number of sample points.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_unread_samples(struct audio_cfifo_channel *ch);

/*************************************************************************
 *FIFO sub-channel gets the write offset
 *INPUT: ch -fifo sub-channel
 *OUTPUT: offset.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_cfifo_channel_write_offset(struct audio_cfifo_channel *ch);

/*************************************************************************
 *fifo gets the sub-channel with the smallest buffer
 *INPUT: fifo -main fifo structure pointer
 *OUTPUT: fifo sub-channel pointer.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
struct audio_cfifo_channel *audio_cfifo_min_samples_channel(struct audio_cfifo *fifo);

int audio_cfifo_get_sw_ptr(struct audio_cfifo *fifo);

int audio_cfifo_get_hw_ptr(struct audio_cfifo *fifo);
#endif
