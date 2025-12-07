/***********************************Jieli tech******************************************************
  File: audio_buf_sync.c
  By: Huxi
  brief: Dynamically adjust the sampling rate following buf changes
  Email: huxi@zh-jieli.com
  date: 2020-06-11
********************************************************************************************/

#ifndef _AUDIO_BUF_SYNC_H_
#define _AUDIO_BUF_SYNC_H_

#include "asm/includes.h"
#include "generic/includes.h"
#include "system/includes.h"
// #include "media/includes.h"
#include "asm/cpu_includes.h"
#include "asm/audio_src.h"
#include "media/audio_decoder.h"
#include "media/audio_encoder.h"


// Buf sync adjustment parameters
struct audio_buf_sync_open_param {
    int total_len;		// Buf total length
    int begin_per;		// Starting percentage, default 60
    int top_per;		// Maximum percentage, default 80
    int bottom_per;		// Minimum percentage, default 30
    int in_sr;			// Input sample rate
    int out_sr;			// Output sample rate
    u8 inc_step;		// Each adjustment increases the pace, default 5
    u8 dec_step;		// Each adjustment reduces the pace, default is 5
    u16 max_step;		// Maximum adjustment pace, default 80
    u8 check_in_out;	// Check whether in and out are the same, not checked by default
    u8 ch_num;			// Number of channels
    void *output_hdl;
    int (*output_handler)(void *hdl, void *, int);
};

/*
 *Dynamically adjust according to the amount of data in buf
 *When the amount of data is less than bottom_size, the output sampling rate increases by inc_step, and the maximum adjustment is max_step.
 *When the amount of data is greater than top_size, the output sampling rate is reduced by dec_step, and the maximum adjustment is max_step.
 *When the amount of data is between bottom_size and top_size, adjust_step gradually returns to 0
 *It is recommended that buf use a large space to avoid always exceeding bottom_size and top_size.
 */
struct audio_buf_sync_hdl {
    int begin_size;		// Data volume starting size
    int top_size;		// Maximum data volume limit range
    int bottom_size;	// Minimum value of data volume limit range
    int sample_rate;	// Input sample rate
    int audio_new_rate;	// Output sample rate
    int rate_offset;	// Sample offset
    s16 adjust_step;	// Dynamic sampling adjustment value
    u16 max_step;		// Sampling rate adjustment maximum value
    u8 inc_step;		// Sampling rate adjustment to increase replay
    u8 dec_step;		// Sampling rate adjustment reduces rereading
    u8 start;			// Enable sample rate adjustment flag
    struct audio_src_handle *src_sync;
};

/*
*********************************************************************
*Audio Buf Sync Open
*Description: Create handle according to parameter configuration
*Arguments: *sync buf synchronization handle
**param parameter
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_buf_sync_open(struct audio_buf_sync_hdl *sync, struct audio_buf_sync_open_param *param);
/*
*********************************************************************
*Audio Buf Sync Close
*Description: Close handle
*Arguments: *sync buf synchronization handle
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_buf_sync_close(struct audio_buf_sync_hdl *sync);

/*
*********************************************************************
*Audio Buf Sync Adjust
*Description: Dynamically adjust according to data volume
*Arguments: *sync buf synchronization handle
*data_size current data size
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_buf_sync_adjust(struct audio_buf_sync_hdl *sync, int data_size);
/*
*********************************************************************
*Audio Buf Sync Follow Rate
*Description: Dynamically adjust following input and output sampling changes
*Arguments: *sync buf synchronization handle
*in_rate follows the input sampling rate
*out_rate follows the output sampling rate
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_buf_sync_follow_rate(struct audio_buf_sync_hdl *sync, int in_rate, int out_rate);

/*
*********************************************************************
*Audio Buf Sync Update out Sample Rate
*Description: Reset the output sampling rate
*Arguments: *sync buf synchronization handle
*out_rate output sampling rate
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_buf_sync_update_out_sr(struct audio_buf_sync_hdl *sync, int out_sr);

#endif /*_AUDIO_BUF_SYNC_H_*/

