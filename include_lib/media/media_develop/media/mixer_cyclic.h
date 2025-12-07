#ifndef AUDIO_MIXER_CYCLIC_H
#define AUDIO_MIXER_CYCLIC_H

#include "generic/typedef.h"
#include "generic/list.h"
#include "media/audio_stream.h"
#include "application/audio_buf_sync.h"

#ifdef CONFIG_MIXER_CYCLIC

#define MIXER_AUDIO_CASK_EFFECT_EN	1 //Short board effect
#define MIXER_AUDIO_CHANNEL_NUM		4 //Maximum number of channels
#define MIXER_AUDIO_ENDDING_DCC     0
#define MIXER_AUDIO_DIRECT_OUT		1 //Thru output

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

// Mixer sampling rate determination method
typedef enum {
    MIXER_SR_MAX = 0,	// The maximum sampling rate in the linked list
    MIXER_SR_MIN,		// Minimum sampling rate in linked list
    MIXER_SR_FIRST,		// The sampling rate of the first channel in the linked list
    MIXER_SR_LAST,		// The sampling rate of the last channel in the linked list
    MIXER_SR_SPEC,		// Set specifies the sampling rate; get the current mixer sampling rate
} MIXER_SR_TYPE;

/*
 *The mixer channel changes the sampling rate processing parameters according to the cache data size.
 *This method gradually adjusts the sampling rate by judging whether the cached data exceeds the specified range, because changing sampling requires a certain amount of time.
 *Only when the amount of data can be adjusted to within the specified range, the variable sampling at this time may exceed the actual sampling rate, and all subsequent steps will be gradually adjusted back.
 *Therefore, samples may float around. One optimization method is to increase the buf size, reduce the adjustment pace, etc. to achieve
 *Slowly changing effects.
 */
struct audio_mixer_ch_sync_info {
    int begin_per;		// Starting percentage, default 60
    int top_per;		// Maximum percentage, default 80
    int bottom_per;		// Minimum percentage, default 30
    u8 inc_step;		// Each adjustment increases the pace, default 5
    u8 dec_step;		// Each adjustment reduces the pace, default is 5
    u16 max_step;		// Maximum adjustment pace, default 80
    void *priv;			// Get total,get size private handle
    int (*get_total)(void *priv);	// Get the total length of buf
    int (*get_size)(void *priv);	// Get buf data length
};

struct audio_mixer;

/*
 *Mixer outputs the task structure separately
 *The data of each channel of the mixer is only written to buf after being merged, and is not immediately pushed to subsequent data streams. It is pushed separately by the task.
 *Valid when config_mixer_task is enabled
 */
struct audio_mixer_task {
    struct list_head head;	// Linked list header
    OS_SEM sem;
    volatile u8	busy;
    volatile u8	start;
    const char *task_name;
};

/*
 *mixer processing
 *Mainly used to merge the data of each channel into the data of the specified sampling rate and specified channel, and then push it to the subsequent data stream
 *Supports automatic sampling change, automatic channel change, automatic ignoring of the channel when timeout, etc.
 *Supports long board effect and short board effect: short board effect -wait for all channels to be counted before output;
 *Long board effect -output as long as a certain channel has numbers, regardless of whether other channels have numbers
 *Supports pass-through processing: when there is only one valid channel output and no channel change is required, it will be output directly to the subsequent data stream without going through the mixer's buf.
 */
struct audio_mixer {
    struct list_head head;	// Linked list header
    OS_MUTEX mutex;		// mutually exclusive
    struct audio_mixer_task *task;	// Mixer processing tasks
    struct list_head list_entry;	// Task list

    s16 *output;		// output buf
    u16 points;			// Output the total points of buf
    u16 remain_points;	// Output remaining points
    u16 read_points;	// read address
    volatile u16 points_len;		// Data length
    u16 min_points;		// The minimum number of output points, the default is 1/4 of the total buf
    u16 no_sync_points;	// Remaining points of non-sync data
    u32 process_len;	// How much is output
    volatile u8 output_state;	// Output status
    u32 aud_ch_mask;	// channel number mask
    u32 change_sr_limit_ch_num : 4;	// When the Mixer active channel is smaller than this value, the sampling rate will be rechecked.
    u32 aud_ch_num : 4;	// Number of channels
    u32 sample_sync : 1;// Sample sync mark
    u32 ending_ch_dcc : 1;
#if MIXER_AUDIO_CASK_EFFECT_EN
    u32 cask_effect : 1;// Short board effect. Default is 1, wait until all channels are counted before outputting. Turn off this function and output as long as a channel has a number
    u16 lose_to_id; 	// timeout activation id
    u16 lose_to_once_ms;// The time counted for each timeout
#endif
#if MIXER_AUDIO_DIRECT_OUT
    void *remain_ch;	// Directly output channels without output completion
    u8  direct_out;		// Passthrough enabled. Default 1
    u8  cur_is_direct_out;	// Currently pass-through output
#endif
#if MIXER_AUDIO_ENDDING_DCC
    u16 dcc_mixed_samples;
    u32 dcc_sum[MIXER_AUDIO_CHANNEL_NUM];
    s16 end_sample[MIXER_AUDIO_CHANNEL_NUM];
#endif
    u32 sample_rate;	// The sampling rate of the current mixer
    int need_sr;		// The sample rate Mixer wants to become
    MIXER_SR_TYPE sr_type;	// Sample rate setting type
    u32(*check_sr)(struct audio_mixer *, u32 sr);	// Check sample rate
    void (*evt_handler)(struct audio_mixer *, int);	// Event return interface

    struct audio_stream *stream;		// audio stream
    struct audio_stream_entry entry;	// Audio stream inlet, rear stage connected to DAC, etc.
};

/*
 *mixer channel processing
 *Supports fixed variable sampling src_en, variable sampling following cache data size sync_en, following external set sampling follow_resample
 *Supports separate output configuration aud_ch_out for each channel
 *Support no_wait to automatically ignore the channel when timeout
 *Support fade in and fade out, etc.
 */
struct audio_mixer_ch {
    u32 start : 1;		// Start tag. 1 has been started. Mark once on output
    u32 open : 1;		// Open the tag. 1 is already open. Output is marked as 1 and reset is marked as 0
    u32 pause : 1;		// Pause mark. 1 pause
    u32 src_en : 1;		// Variable sampling enable
    u32 src_always : 1;	// Regardless of whether the sampling rate is the same, variable sampling is performed
    u32 sync_en : 1;	// Buf synchronization enable
    u32 sync_always : 1;// Regardless of whether the sampling rate is the same, buf synchronization is performed.
    u32 sample_sync : 1;// Sample sync mark
    u32 data_sync : 1;	// Sample synchronization and temporary saving
    u32 check_sr : 1;	// Need to check sampling rate
    u32 master_sr_change : 1;	// Master sampling rate change
    u32 src_running : 1;// Perform variable sampling processing
    u32 aud_ch_num : 4;	// Number of channels
    u32 fade_dir : 2;	// Fade in and out status
    u32 follow_resample : 1;	// Follow variable sampling flag
#if MIXER_AUDIO_CASK_EFFECT_EN
    u32 no_wait : 1;	// Countless without waiting
    u16 lose_time;		// If there is no data after this time, it is considered that the number can be lost. no wait is set to 1 to be effective
    u16 lose_cnt;		// timeout count
    volatile u8 lose;	// Lost number mark
#endif
    volatile u8 need_resume;	// Requires activation
    s16 fade_vol;		// fade value
    s16 fade_step;		// fade step
    u16 fade_time;		// Fade duration
    OS_SEM *sem_fadeout;// fade out wait semaphore
    // Channel output control. For example, the 1st channel of the current channel is output to the 0th and 1st channels of the mixer, aud_ch_out[1] = BIT(0) | BIT(1);
    // Mixer mono default value: aud_ch_out[n] = BIT(0); For example, aud_ch_out[1] = BIT(0);
    // Default values for other mixer channels: aud_ch_out[n] = BIT(n)|BIT(n+2); For example, aud_ch_out[1] = BIT(1)|BIT(3);
    u8  aud_ch_out[MIXER_AUDIO_CHANNEL_NUM];
#if MIXER_AUDIO_ENDDING_DCC
    s16 end_sample[MIXER_AUDIO_CHANNEL_NUM];
#endif
    u16 points_len;		// Data length
    u16 start_points;	// Initialize data length. The default is mixer >points/2
    u32 sample_rate;	// Current channel sampling rate
    u32 sample_rate_follow;	// Current channel follow sampling rate. follow resample==1valid
    struct list_head list_entry;	// linked list
    struct audio_mixer *mixer;	// Mixer handle
    struct audio_src_handle *src;	// variable sampling
    struct audio_buf_sync_hdl sync;	// Buf sync
    struct audio_mixer_ch_sync_info sync_info;	// Buf synchronization parameters
    void *priv;		// Event callback private handle
    void (*event_handler)(void *priv, int event, int param);	// Event callback interface
    void *follow_priv;	// Follow variable sampling private parameters
    int (*follow_sample_rate)(void *priv);	// Follow variable sampling callback

    struct audio_stream_entry entry;	// Audio stream entrance. No other audio streams should be connected after the channel. Finally, the mixer will merge it and output it.
};


/*
*********************************************************************
*Audio Mixer Open
*Description: Open a mixer
*Arguments: *mixer handle
*Return: 0 success
*Note(s): The default sampling rate type is to obtain the sampling rate of the first channel; the default channel number is 1;
*The short board effect is used by default; the pass-through function is enabled by default
*********************************************************************
*/
int audio_mixer_open(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Close
*Description: Close a mixer
*Arguments: *mixer handle
*Return: None.
*Note(s): close only after all channels are closed
*********************************************************************
*/
void audio_mixer_close(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Set Event Callback Handler
*Description: Set event callback
*Arguments: *mixer handle
**handler event callback handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_set_event_handler(struct audio_mixer *mixer,
                                   void (*handler)(struct audio_mixer *, int));

/*
*********************************************************************
*Audio Mixer Set Check Sample Callback Handler
*Description: Set sampling rate detection callback
*Arguments: *mixer handle
**check_sr sampling rate detection callback handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_set_check_sr_handler(struct audio_mixer *mixer,
                                      u32(*check_sr)(struct audio_mixer *, u32));

/*
*********************************************************************
*Audio Mixer Set Output Buf
*Description: Set output buf
*Arguments: *mixer handle
**buf output buf
*len output buf length
*Return: None.
*Note(s): The default setting min_points is 1/4 of the total buf
*********************************************************************
*/
void audio_mixer_set_output_buf(struct audio_mixer *mixer, s16 *buf, u16 len);

/*
*********************************************************************
*Audio Mixer Set Channel Number
*Description: Set the number of channels
*Arguments: *mixer handle
*channel_num number of channels
*Return: None.
*Note(s): Channels may undergo variable sampling, etc., and the number of channels needs to be set.
*********************************************************************
*/
void audio_mixer_set_channel_num(struct audio_mixer *mixer, u8 channel_num);

/*
*********************************************************************
*Audio Mixer Set Output Min Lenght
*Description: Set the minimum limit value for mixer data output
*Arguments: *mixer handle
*min_len minimum limit value
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_set_min_len(struct audio_mixer *mixer, u16 min_len);

/*
*********************************************************************
*Audio Mixer Set Cask Effect
*Description: Shortcoming effect
*Arguments: *mixer handle
*cask_effect short board effect
*Return: None.
*Note(s): 1 Short board effect. Wait until all channels are counted before outputting
*0 long board effect. As long as a channel has a number, it will be output, regardless of whether other channels have a number.
*********************************************************************
*/
void audio_mixer_set_cask_effect(struct audio_mixer *mixer, u8 cask_effect);

/*
*********************************************************************
*Audio Mixer Set Direct Output Enable
*Description: Direct function
*Arguments: *mixer handle
*direct_out_en direct output enable
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_set_direct_out(struct audio_mixer *mixer, u8 direct_out_en);

/*
*********************************************************************
*Audio Mixer Set Sample Rate
*Description: Set sampling rate
*Arguments: *mixer handle
*type sampling rate type
*sample_rate sampling rate
*Return: None.
*Note(s): When the sampling rate type is MIXER_SR_SPEC, the sampling is fixed. For other types, the sampling rate is reacquired when the channel sampling rate is set.
*********************************************************************
*/
void audio_mixer_set_sample_rate(struct audio_mixer *mixer, MIXER_SR_TYPE type, u32 sample_rate);

/*
*********************************************************************
*Audio Mixer Get Original Sample Rate By Type
*Description: Get the sampling rate according to conditions
*Arguments: *mixer handle
*type sampling rate type
*Return: sampling rate
*Note(s): Original sampling rate, check_sr detection is not called
*********************************************************************
*/
int audio_mixer_get_original_sample_rate_by_type(struct audio_mixer *mixer, MIXER_SR_TYPE type);

/*
*********************************************************************
*Audio Mixer Get Sample Rate By Type
*Description: Get the sampling rate according to conditions
*Arguments: *mixer handle
*type sampling rate type
*Return: sampling rate
*Note(s): After obtaining the original sampling rate, call check_sr() for detection.
*********************************************************************
*/
int audio_mixer_get_sample_rate_by_type(struct audio_mixer *mixer, MIXER_SR_TYPE type);

/*
*********************************************************************
*Audio Mixer Get Sample Rate
*Description: Get sampling rate
*Arguments: *mixer handle
*Return: sampling rate
*Note(s): Internally call audio_mixer_get_sample_rate_by_type(mixer, mixer->sr_type);
*********************************************************************
*/
int audio_mixer_get_sample_rate(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Get Cur Sample Rate
*Description: Get the value of mixer->sample_rate directly
*Arguments: *mixer handle
*Return: sampling rate
*Note(s): None.
*********************************************************************
*/
int audio_mixer_get_cur_sample_rate(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Get Channel Number
*Description: Get the total number of channels
*Arguments: *mixer handle
*Return: Number of channels
*Note(s): None.
*********************************************************************
*/
int audio_mixer_get_ch_num(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Get Active Channel Number
*Description: Get the total number of active channels
*Arguments: *mixer handle
*Return: Number of channels
*Note(s): None.
*********************************************************************
*/
int audio_mixer_get_active_ch_num(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Get Data Length
*Description: Get the remaining length of mixer
*Arguments: *mixer handle
*Return: remaining data length
*Note(s): None.
*********************************************************************
*/
int audio_mixer_data_len(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Push Stop To Stream
*Description: Send stop to data stream
*Arguments: *mixer handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_output_stop(struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Stream Resume
*Description: Data flow activation processing
*Arguments: *priv (struct audio_mixer *) type handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_stream_resume(void *p);


/*
*********************************************************************
*Audio Mixer Channel Open
*Description: Open a mixer channel
*Arguments: *ch mixer channel handle
**mixer mixer handle
*Return: 0 success
*Note(s): placed at the end of the linked list
*********************************************************************
*/
int audio_mixer_ch_open(struct audio_mixer_ch *ch, struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Channel Open Head
*Description: Open a mixer channel
*Arguments: *ch mixer channel handle
**mixer mixer handle
*Return: 0 success
*Note(s): placed at the beginning of the linked list
*********************************************************************
*/
int audio_mixer_ch_open_head(struct audio_mixer_ch *ch, struct audio_mixer *mixer);

/*
*********************************************************************
*Audio Mixer Channel Close
*Description: Close channel
*Arguments: *ch mixer channel handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_close(struct audio_mixer_ch *ch);

/*
*********************************************************************
*Audio Mixer Channel Set Event Callback Handler
*Description: Set channel event callback
*Arguments: *ch mixer channel handle
**priv event callback private handle
**handler event callback interface
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_set_event_handler(struct audio_mixer_ch *ch, void *priv, void (*handler)(void *, int, int));

/*
*********************************************************************
*Audio Mixer Channel Set Sample Rate
*Description: Set channel sampling rate
*Arguments: *ch mixer channel handle
*sample_rate sampling rate
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_set_sample_rate(struct audio_mixer_ch *ch, u32 sample_rate);

/*
*********************************************************************
*Audio Mixer Channel Set SRC Enable
*Description: Set channel variable sampling
*Arguments: *ch mixer channel handle
*src_en variable sampling enable
*always perform variable sampling processing regardless of whether the input and output samples are the same.
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_set_src(struct audio_mixer_ch *ch, u8 src_en, u8 always);

/*
*********************************************************************
*Audio Mixer Channel Set Buf Sync Enable
*Description: Set the channel to follow the buffer size and change the sampling process
*Arguments: *ch mixer channel handle
**info synchronization parameters
*sync_en synchronization enable
*always perform synchronization processing regardless of whether the input and output samples are the same.
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_set_sync(struct audio_mixer_ch *ch, struct audio_mixer_ch_sync_info *info, u8 sync_en, u8 always);

/*
*********************************************************************
*Audio Mixer Channel Set Audio Output Channel
*Description: Set channel audio output
*Arguments: *ch mixer channel handle
*aud_ch sets the channel number of the channel, which is smaller than MIXER_AUDIO_CHANNEL_NUM
*aud_out sets which channels to output to, such as outputting to the 0th and 3rd channels, aud_out=BIT(0)|BIT(3)
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_set_aud_ch_out(struct audio_mixer_ch *ch, u8 aud_ch, u8 aud_out);

/*
*********************************************************************
*Audio Mixer Channel Set No Wait
*Description: Set not to wait when the channel has no data
*Arguments: *ch mixer channel handle
*no_wait does not wait for enable
*time_ms timeout
*Return: None.
*Note(s): Lose the number directly after timeout
*********************************************************************
*/
void audio_mixer_ch_set_no_wait(struct audio_mixer_ch *ch, u8 no_wait, u16 time_ms);

/*
*********************************************************************
*Audio Mixer Channel Set Start Len
*Description: Set the starting fill length of the channel
*Arguments: *ch mixer channel handle
*start_len starting length
*Return: None.
*Note(s): The setting length does not exceed the mixer space size
*********************************************************************
*/
void audio_mixer_ch_set_start_len(struct audio_mixer_ch *ch, u16 start_len);

/*
*********************************************************************
*Audio Mixer Channel Pause
*Description: Channel paused
*Arguments: *ch mixer channel handle
*pause pause
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_pause(struct audio_mixer_ch *ch, u8 pause);

/*
*********************************************************************
*Audio Mixer Channel Reset
*Description: Channel restart
*Arguments: *ch mixer channel handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_mixer_ch_reset(struct audio_mixer_ch *ch);

/*
*********************************************************************
*Audio Mixer Channel Get Data Length
*Description: Get the remaining length of the channel
*Arguments: *ch mixer channel handle
*Return: remaining data length of channel
*Note(s): None.
*********************************************************************
*/
int audio_mixer_ch_data_len(struct audio_mixer_ch *ch);

/*
*********************************************************************
*Audio Mixer Channel Write Data
*Description: Channel data output
*Arguments: *ch mixer channel handle
**data data
*len data length
*Return: actual output length
*Note(s): Variable sampling/synchronization processing will be done according to the configuration before output.
*********************************************************************
*/
int audio_mixer_ch_write(struct audio_mixer_ch *ch, s16 *data, int len);

/*
*********************************************************************
*Audio Mixer Channel Sample Sync Enable
*Description: Set channel sync flag
*Arguments: *ch mixer channel handle
*enable enable
*Return: None.
*Note(s): Bluetooth tws synchronization use
*********************************************************************
*/
void audio_mixer_ch_sample_sync_enable(struct audio_mixer_ch *ch, u8 enable);

/*
*********************************************************************
*Audio Mixer Channel Try Fadein
*Description: Channel fade in
*Arguments: *ch mixer channel handle
*time fade-in duration
*Return: 0 success
*Note(s): Invalid under pause, pass-through, etc.
*********************************************************************
*/
int audio_mixer_ch_try_fadein(struct audio_mixer_ch *ch, u16 time);

/*
*********************************************************************
*Audio Mixer Channel Try Fadeout
*Description: Channel fade out
*Arguments: *ch mixer channel handle
*time fade out duration
*Return: 0 success
*Note(s): Invalid under pause, pass-through, etc. situations. The channel pauses after fading out.
*********************************************************************
*/
int audio_mixer_ch_try_fadeout(struct audio_mixer_ch *ch, u16 time);

/*
*********************************************************************
*Audio Mixer Channel Fade Close
*Description: Close channel fade
*Arguments: *ch mixer channel handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_ch_fade_close(struct audio_mixer_ch *ch);

/*
*********************************************************************
*Audio Mixer Channel Follow Resample Enable
*Description: Set channel follow variable sampling
*Arguments: *ch mixer channel handle
**priv variable sampling parameters
**follow_sample_rate variable sampling callback
*Return: None.
*Note(s): Sampling rate changes are determined by callbacks
*********************************************************************
*/
void audio_mixer_ch_follow_resample_enable(struct audio_mixer_ch *ch, void *priv, int (*follow_sample_rate)(void *));

/*
*********************************************************************
*Audio Mixer Output Task Init
*Description: mixer task initialization
*Arguments: *mtask mixer task handle
**task_name task name
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_mixer_task_init(struct audio_mixer_task *mtask, const char *task_name);

/*
*********************************************************************
*Audio Mixer Output Task Destroy
*Description: mixer task deletion
*Arguments: *mtask mixer task handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_task_destroy(struct audio_mixer_task *mtask);

/*
*********************************************************************
*Audio Mixer Output Task Channel Open
*Description: mixer is added to the mixer task
*Arguments: *mixer mixer handle
**mtask mixer task handle
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_mixer_task_ch_open(struct audio_mixer *mixer, struct audio_mixer_task *mtask);

/*
*********************************************************************
*Audio Mixer Output Task Channel Close
*Description: Remove mixer from mixer task
*Arguments: *mixer mixer handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_mixer_task_ch_close(struct audio_mixer *mixer);


#endif /*CONFIG_MIXER_CYCLIC*/

#endif /*AUDIO_MIXER_CYCLIC_H*/

