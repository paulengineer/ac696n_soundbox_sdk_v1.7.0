#ifndef AUDIO_MIXER_H
#define AUDIO_MIXER_H

#include "generic/typedef.h"
#include "generic/list.h"
#include "media/audio_stream.h"
#include "application/audio_buf_sync.h"

#ifdef CONFIG_MIXER_CYCLIC

#include "mixer_cyclic.h"

#else /*CONFIG_MIXER_CYCLIC*/

// Mixer event callback
enum {
    MIXER_EVENT_OPEN,		// open a channel
    MIXER_EVENT_CLOSE,		// close a channel
    MIXER_EVENT_SR_CHANGE,	// Mixer sampling rate changes
};

// mixer channel event callback
enum {
    MIXER_EVENT_CH_OPEN,	// channel open
    MIXER_EVENT_CH_CLOSE,	// channel closed
    MIXER_EVENT_CH_RESET,	// Channel restarts
    MIXER_EVENT_CH_LOSE,	// Channel loss
    MIXER_EVENT_CH_OUT_SR_CHANGE,	// Mixer sampling rate changes
};

typedef enum {
    MIXER_SR_MAX = 0,	// Maximum sampling rate
    MIXER_SR_MIN,		// Minimum sampling rate
    MIXER_SR_FIRST,		// Sample rate of first channel
    MIXER_SR_LAST,		// Sample rate of the last channel
    MIXER_SR_SPEC,		// Set specifies the sampling rate; get the current mixer sampling rate
} MIXER_SR_TYPE;

struct audio_mixer_ch_sync_info {
    int begin_per;		// starting percentage
    int top_per;		// maximum percentage
    int bottom_per;		// minimum percentage
    u8 inc_step;		// Each adjustment increases the pace
    u8 dec_step;		// Decrease pace with each adjustment
    u16 max_step;		// maximum adjustment pace
    void *priv;			// Get total,get size private handle
    int (*get_total)(void *priv);	// Get the total length of buf
    int (*get_size)(void *priv);	// Get buf data length
};

struct audio_mixer;

struct audio_mixer {
    struct list_head head;	// Linked list header
    OS_MUTEX mutex;		// mutually exclusive
    s16 *output;		// output buf
    u16 points;			// Output the total points of buf
    u16 remain_points;	// Output remaining points
    u32 process_len;	// How much is output
    u8  channel_num;	// Number of channels
    u8  change_sr_limit_ch_num;	// When the Mixer active channel is smaller than this value, the sampling rate will be rechecked.
    u8  sample_sync : 1;// Sample sync mark
    volatile u8 active;	// Activity tag. 1 running
    u16 lose_to_id; 	// timeout activation id
    void *remain_ch;	// Directly output channels without output completion
    u32 sample_rate;	// The sampling rate of the current mixer
    int need_sr;		// The sample rate Mixer wants to become
    MIXER_SR_TYPE sr_type;	// Sample rate setting type
    void (*evt_handler)(struct audio_mixer *, int);	// Event return interface
    u32(*check_sr)(struct audio_mixer *, u32 sr);	// Check sample rate

    struct audio_stream *stream;		// audio stream
    struct audio_stream_entry entry;	// Audio stream inlet, rear stage connected to DAC, etc.
    // struct audio_stream_group group; //used to link preamplifier
};

struct audio_mixer_ch {
    u32 start : 1;		// Start tag. 1 has been started. Mark once on output
    u32 open : 1;		// Open the tag. 1 is already open. Output is marked as 1 and reset is marked as 0
    u32 pause : 1;		// Pause mark. 1 pause
    u32 no_wait : 1;	// Countless without waiting
    u32 lose : 1;		// Lost number mark
    u32 src_en : 1;		// Variable sampling enable
    u32 src_always : 1;	// Regardless of whether the sampling rate is the same, variable sampling is performed
    u32 sample_sync : 1;// Sample sync mark
    u32 data_sync : 1;	// Sample synchronization and temporary saving
    u32 sync_en : 1;	// Buf synchronization enable
    u32 sync_always : 1;// Regardless of whether the sampling rate is the same, buf synchronization is performed.
    u32 check_sr : 1;	// Need to check sampling rate
    u32 src_running : 1;// Perform variable sampling processing
    u32 wait_resume : 1;
    u32 follow_resample : 1;
    u32 sample_rate;	// Current channel sampling rate
    u16 offset;			// The offset position of the current channel in the output buf
    u16 lose_time;		// If there is no data after this time, it is considered that the number can be lost. no wait is set to 1 to be effective
    unsigned long lose_limit_time;	// Lost number timeout intermediate operation variable
    struct list_head list_entry;	// linked list
    struct audio_mixer *mixer;	// Mixer handle
    struct audio_src_handle *src;	// variable sampling
    struct audio_buf_sync_hdl sync;	// synchronous
    struct audio_mixer_ch_sync_info sync_info;	// Synchronization parameters
    void *priv;		// Event callback private handle
    void (*event_handler)(void *priv, int event, int param);	// Event callback interface
    void *follow_priv;
    int (*follow_sample_rate)(void *priv);

    struct audio_stream_entry entry;	// Audio stream entrance. No other audio streams should be connected after the channel. Finally, the mixer will merge it and output it.
};


// Open a mixer
int audio_mixer_open(struct audio_mixer *mixer);

// Close mixer
void audio_mixer_close(struct audio_mixer *mixer);

// Set event callback
void audio_mixer_set_event_handler(struct audio_mixer *mixer,
                                   void (*handler)(struct audio_mixer *, int));

// Set sampling rate detection callback
void audio_mixer_set_check_sr_handler(struct audio_mixer *mixer,
                                      u32(*check_sr)(struct audio_mixer *, u32));

// Set output buf
void audio_mixer_set_output_buf(struct audio_mixer *mixer, s16 *buf, u16 len);

// Set the number of channels
void audio_mixer_set_channel_num(struct audio_mixer *mixer, u8 channel_num);

// Set sample rate type
void audio_mixer_set_sample_rate(struct audio_mixer *mixer, MIXER_SR_TYPE type, u32 sample_rate);
// Get the sampling rate according to conditions (original sampling rate, do not call check sr detection)
int audio_mixer_get_original_sample_rate_by_type(struct audio_mixer *mixer, MIXER_SR_TYPE type);
// Get the sampling rate according to conditions (check sr is called for detection)
int audio_mixer_get_sample_rate_by_type(struct audio_mixer *mixer, MIXER_SR_TYPE type);
// Get the sampling rate (acquire by mixer >sr type)
int audio_mixer_get_sample_rate(struct audio_mixer *mixer);
// Get the sampling rate currently used by mixer
int audio_mixer_get_cur_sample_rate(struct audio_mixer *mixer);

// Get the total number of channels
int audio_mixer_get_ch_num(struct audio_mixer *mixer);

// Get the total number of non-paused channels
int audio_mixer_get_active_ch_num(struct audio_mixer *mixer);

// Get the remaining length of mixer
int audio_mixer_data_len(struct audio_mixer *mixer);

// Mixer sends stop to data stream
void audio_mixer_output_stop(struct audio_mixer *mixer);

// Mixer data stream activation processing
void audio_mixer_stream_resume(void *p);

// Open a mixer channel (placed at the end of the linked list)
int audio_mixer_ch_open(struct audio_mixer_ch *ch, struct audio_mixer *mixer);
// Open a mixer channel (place it at the beginning of the linked list)
int audio_mixer_ch_open_head(struct audio_mixer_ch *ch, struct audio_mixer *mixer);

// Close channel
void audio_mixer_ch_close(struct audio_mixer_ch *ch);

// Set channel event callback
void audio_mixer_ch_set_event_handler(struct audio_mixer_ch *ch, void *priv, void (*handler)(void *, int, int));

// Set channel sampling rate/variable sampling
void audio_mixer_ch_set_sample_rate(struct audio_mixer_ch *ch, u32 sample_rate);

// Set channel variable sampling
void audio_mixer_ch_set_src(struct audio_mixer_ch *ch, u8 src_en, u8 always);

// Set up channel synchronization
void audio_mixer_ch_set_sync(struct audio_mixer_ch *ch, struct audio_mixer_ch_sync_info *info, u8 sync_en, u8 always);

// Set the channel not to wait when there is no data (the number will be lost directly after timeout)
void audio_mixer_ch_set_no_wait(struct audio_mixer_ch *ch, u8 no_wait, u16 time_ms);

// Channel paused
void audio_mixer_ch_pause(struct audio_mixer_ch *ch, u8 pause);

// channel restart
int audio_mixer_ch_reset(struct audio_mixer_ch *ch);

// Get the remaining length of the channel
int audio_mixer_ch_data_len(struct audio_mixer_ch *ch);

// Channel data output
int audio_mixer_ch_write(struct audio_mixer_ch *ch, s16 *data, int len);

void audio_mixer_ch_sample_sync_enable(struct audio_mixer_ch *ch, u8 enable);

void audio_mixer_ch_follow_resample_enable(struct audio_mixer_ch *ch, void *priv, int (*follow_sample_rate)(void *));
#endif /*CONFIG_MIXER_CYCLIC*/

#endif

