
#ifndef _AUDIO_DEC_APP_H_
#define _AUDIO_DEC_APP_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "media/audio_stream.h"
#include "system/includes.h"
#include "channel_switch.h"

//////////////////////////////////////////////////////////////////////////////
// Label
#define AUDIO_DEC_APP_MASK			(('A' << 24) | ('D' << 16) | ('P' << 8) | ('M' << 8))

//////////////////////////////////////////////////////////////////////////////
// decoding status
enum audio_dec_app_status {
    AUDIO_DEC_APP_STATUS_STOP = 0,
    AUDIO_DEC_APP_STATUS_PLAY,
    AUDIO_DEC_APP_STATUS_PAUSE,
};

// decode event
enum audio_dec_app_event {
    AUDIO_DEC_APP_EVENT_NULL = 0,
    /*
     *Description: Decoding preprocessing
     *Arguments: None.
     *Return: 0-normal, non-0-suspended
     *Note(s): Called in (struct audio_dec_app_hdl*)hdl->handler->dec_probe
     *After returning 0, execute the subsequent audio_dec_app_probe_evt_cb_after() weak function normally.
     */
    AUDIO_DEC_APP_EVENT_DEC_PROBE,
    /*
     *Description: Decoding output
     *Arguments: int parm[2]; param[0]:data, param[1]:len
     *Return: No judgment
     *Note(s): Called in (struct audio_dec_app_hdl*)hdl->decoder.entry.data_handler
     *Only used to view the changed content, does not change the data length, and subsequently executes audio_stream_run() normally
     */
    AUDIO_DEC_APP_EVENT_DEC_OUTPUT,
    /*
     *Description: Post-decoding processing
     *Arguments: None.
     *Return: Same as .dec_post interface return
     *Note(s): Called in (struct audio_dec_app_hdl*)hdl->handler->dec_post
     */
    AUDIO_DEC_APP_EVENT_DEC_POST,
    /*
     *Description: Decoding stopped
     *Arguments: None.
     *Return: Same as .dec_stop interface return
     *Note(s): Called in (struct audio_dec_app_hdl*)hdl->handler->dec_stop
     */
    AUDIO_DEC_APP_EVENT_DEC_STOP,
    /*
     *Description: Decoding initialization completed
     *Arguments: None.
     *Return: No judgment
     *Note(s): Called before the audio_decoder_start() function in the decoding start() function
     */
    AUDIO_DEC_APP_EVENT_START_INIT_OK,
    /*
     *Description: Decoding and playback are normal
     *Arguments: None.
     *Return: No judgment
     *Note(s): Called after the audio_decoder_start() function in the decoding start() function
     */
    AUDIO_DEC_APP_EVENT_START_OK,
    /*
     *Description: Decoding and playback failed
     *Arguments: None.
     *Return: No judgment
     *Note(s): Called after decoding fails in the decoding start() function
     */
    AUDIO_DEC_APP_EVENT_START_ERR,
    /*
     *Description: Decoding is off
     *Arguments: None.
     *Return: No judgment
     *Note(s): After each function in the audio_dec_app_close() function is closed, it is called before audio_stream_close()
     */
    AUDIO_DEC_APP_EVENT_DEC_CLOSE,
    /*
     *Description: Decoding end message
     *Arguments: None.
     *Return: No judgment
     *Note(s):
     */
    AUDIO_DEC_APP_EVENT_PLAY_END,
    /*
     *Description: Open the custom data flow node
     *Arguments: struct audio_dec_stream_entries_hdl *entries_hdl
     *Return: No judgment
     *Note(s): Entries_hdl->entries_cnt needs to be updated after adding nodes
     */
    AUDIO_DEC_APP_EVENT_STREAM_OPEN,
    /*
     *Description: Close the custom data flow node
     *Arguments: None.
     *Return: No judgment
     *Note(s):
     */
    AUDIO_DEC_APP_EVENT_STREAM_CLOSE,
};

/*
 *File operation structure
 */
struct audio_dec_app_file_hdl {
    int (*read)(void *hdl, void *buf, u32 len);
    int (*seek)(void *hdl, int offset, int orig);
    int (*len)(void *hdl);
};

/*
 *dec_app decoding
 */
struct audio_dec_app_hdl {
    u32 mask;	// Fixed to audio dec app mask
    u32 id;		// Unique identifier, random value
    struct list_head list_entry;	// linked list
    struct audio_stream *stream;	// audio stream
    struct audio_decoder decoder;
    struct audio_res_wait wait;
    struct channel_switch *ch_switch;//vocal tract transformation
    struct audio_mixer_ch mix_ch;
    enum audio_channel ch_type;
    volatile enum audio_dec_app_status status;
    u32 ch_num : 4;		// Channel number
    u32 out_ch_num : 4;	// Number of output channels
    u32 tmp_pause : 1;
    u32 dec_mix : 1;	// 1: Overlay mode
    u32 remain : 1;
    u32 frame_type : 1;	// 1: frame format; 0: file format
    u32 close_by_res_put : 1; //Automatically close if interrupted

    u16 frame_pkt_len;	// Frame format frame length
    u16 frame_data_len;	// Frame format current data length
    u8 *frame_buf;		// Frame format frame buf

    u32 dec_type;		// Specify the decoding format, and the actual decoding format after start
    u16 sample_rate;	// Specify the sampling rate. After start, it is the actual decoding sampling rate.
    u16 resume_tmr_id;

    struct audio_decoder_task 	*p_decode_task;	// Decode task handle
    // Need to assign value in audio_dec_app_create_param_init() weak function
    struct audio_mixer 			*p_mixer;	// mixer handle, when using mixer
    // Need to assign value in audio_dec_app_create_param_init() weak function

    struct audio_stream_entry 	**entries;	// Custom data flow node, used before the AUDIO_DEC_APP_EVENT_STREAM_OPEN node
    // Values can be assigned in the audio_dec_app_create_param_init() weak function

    int (*evt_cb)(void *, enum audio_dec_app_event event, int *param); // event callback
    void *evt_priv;

    struct audio_dec_input dec_input;
    struct audio_dec_input *input;		// Specify the use of the input interface
    struct audio_dec_handler *handler;	// Specify the use of handler interface

    void *file_hdl;
    struct audio_dec_app_file_hdl *file;

    int sync_confirm_time;	// Tws synchronization time, 0: not synchronized
    void *sync;

    void *app_hdl;	// Points to the upper level handle
};

// Type of decoding. For example, use this value to distinguish volume, etc.
#define AUDIO_DEC_FILE_FLAG_AUDIO_STATE_TONE		(0)
#define AUDIO_DEC_FILE_FLAG_AUDIO_STATE_MUSIC		(1)
#define AUDIO_DEC_FILE_FLAG_AUDIO_STATE_MASK		(0x000000ff)

/*
 *Match the decoding type through the file suffix name
 */
struct audio_dec_format_hdl {
    const char *fmt;	// suffix
    u32 coding_type;	// Decoding type
};

/*
 *File decoding
 */
struct audio_dec_file_app_hdl {
    struct audio_dec_app_hdl *dec;
    struct audio_dec_format_hdl	*format;
    u32   flag;		// Label, which can be used to set audio channels, etc.
    void *file_hdl;
    void *priv;		// private parameters
};

/*
 *Sine wave parameter header
 */
struct audio_sine_param_head {
    u16 repeat_time;
    u8  set_cnt;
    u8  cur_cnt;
};

/*
 *Sine wave parameters
 */
struct audio_sin_param {
    //int idx_increment;
    int freq;
    int points;
    int win;
    int decay;
};

/*
 *Sine wave decoding
 */
#define AUDIO_DEC_SINE_APP_NUM_MAX		8
struct audio_dec_sine_app_hdl {
    struct audio_dec_app_hdl *dec;
    void *sin_maker;
    struct audio_sin_param sin_parm[AUDIO_DEC_SINE_APP_NUM_MAX];
    struct audio_sin_param *sin_src;
    u8	  sin_num;
    u8	  sin_repeat;
    u16   sin_default_sr;
    u32   sin_volume;
    u32   flag;		// Label, which can be used to set audio channels, etc.
    void *file_hdl;
    void *priv;
};

/*
 *Custom data flow node
 */
struct audio_dec_stream_entries_hdl {
    struct audio_stream_entry **entries_addr;
    u16 entries_cnt;
    u16 entries_total;
};

//////////////////////////////////////////////////////////////////////////////
/*
*********************************************************************
*Audio Decoder App Get Format By Name
*Description: Determine the decoding type by name
*Arguments: *name name
**format decoding type mapping
*Return: decoding type
*Note(s): If the query cannot be found, AUDIO_CODING_UNKNOW will be returned.
*********************************************************************
*/
u32 audio_dec_app_get_format_by_name(char *name, struct audio_dec_format_hdl *format);

/*
*********************************************************************
*Audio Decoder App Create
*Description: Create a dec_app decoding
*Arguments: *priv event callback private parameters
**evt_cb event callback interface
*mix 1-overlay playback, 0-preemption playback
*Return: dec_app handle
*Note(s): mix==1 default parameter: dec->wait.protect = 1;
*mix==0 default parameter: dec->wait.preemption = 1;
*********************************************************************
*/
struct audio_dec_app_hdl *audio_dec_app_create(void *priv, int (*evt_cb)(void *, enum audio_dec_app_event event, int *param), u8 mix);

/*
*********************************************************************
*Audio Decoder App Open
*Description: Open dec_app decoding
*Arguments: *dec dec_app handle
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_dec_app_open(struct audio_dec_app_hdl *dec);

/*
*********************************************************************
*Audio Decoder App Close
*Description: Turn off dec_app decoding
*Arguments: *dec dec_app handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_dec_app_close(struct audio_dec_app_hdl *dec);

/*
*********************************************************************
*Audio Decoder App Set File Info
*Description: Set dec_app file information
*Arguments: *dec dec_app handle
**file_hdl file handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_dec_app_set_file_info(struct audio_dec_app_hdl *dec, void *file_hdl);

/*
*********************************************************************
*Audio Decoder App Set Frame Info
*Description: Set dec_app stream data information
*Arguments: *dec dec_app handle
*pkt_len frame length
*coding_type stream data type
*Return: None.
*Note(s): A space of length pkt_len will be allocated for caching.
*********************************************************************
*/
void audio_dec_app_set_frame_info(struct audio_dec_app_hdl *dec, u16 pkt_len, u32 coding_type);

/*
*********************************************************************
*Audio Decoder App Pause/Play
*Description: dec_app decode pause playback
*Arguments: *dec dec_app handle
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_dec_app_pp(struct audio_dec_app_hdl *dec);

/*
*********************************************************************
*Audio Decoder App Get Status
*Description: Get dec_app decoding status
*Arguments: *dec dec_app handle
*Return: enum audio_dec_app_status
*Note(s): Return a negative number on error
*********************************************************************
*/
int audio_dec_app_get_status(struct audio_dec_app_hdl *dec);

/*
*********************************************************************
*Audio Decoder App Check Handler Live
*Description: Check whether the decoding handle exists
*Arguments: *dec dec_app handle
*Return: true handle exists
*Note(s): None.
*********************************************************************
*/
int audio_dec_app_check_hdl(struct audio_dec_app_hdl *dec);

/*
*********************************************************************
*Audio Decoder App File Decoder Create
*Description: Create a file to decode
*Arguments: *name file name
*mix 1 -overlay playback, 0 -steal playback
*Return: file decoding handle
*Note(s): The automatic close function is enabled by default, hdl->dec->close_by_res_put=1;
*Enabled by default to snatch decoding with the same priority, hdl->dec->wait.snatch_same_prio=1;
*For other default configurations, see audio_dec_app_create() function description
*********************************************************************
*/
struct audio_dec_file_app_hdl *audio_dec_file_app_create(char *name, u8 mix);

/*
*********************************************************************
*Audio Decoder App File Decoder Open
*Description: Open file for decoding
*Arguments: *file_dec file decoding handle
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_dec_file_app_open(struct audio_dec_file_app_hdl *file_dec);

/*
*********************************************************************
*Audio Decoder App File Decoder close
*Description: Turn off file decoding
*Arguments: *file_dec file decoding handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_dec_file_app_close(struct audio_dec_file_app_hdl *file_dec);

/*
*********************************************************************
*Audio Decoder App Sine File Decoder Create
*Description: Create a sine wave file to decode
*Arguments: *name file name
*mix 1 -overlay playback, 0 -steal playback
*Return: sine wave decoding handle
*Note(s): The automatic close function is enabled by default, hdl->dec->close_by_res_put=1;
*Enabled by default to snatch decoding with the same priority, hdl->dec->wait.snatch_same_prio=1;
*For other default configurations, see audio_dec_app_create() function description
*********************************************************************
*/
struct audio_dec_sine_app_hdl *audio_dec_sine_app_create(char *name, u8 mix);

/*
*********************************************************************
*Audio Decoder App Sine Param Decoder Create
*Description: Create a sine wave array to decode
*Arguments: *sin array address
*sin_num array number
*mix 1 -overlay playback, 0 -steal playback
*Return: sine wave decoding handle
*Note(s): The automatic close function is enabled by default, hdl->dec->close_by_res_put=1;
*Enabled by default to snatch decoding with the same priority, hdl->dec->wait.snatch_same_prio=1;
*For other default configurations, see audio_dec_app_create() function description
*********************************************************************
*/
struct audio_dec_sine_app_hdl *audio_dec_sine_app_create_by_parm(struct audio_sin_param *sin, u8 sin_num, u8 mix);

/*
*********************************************************************
*Audio Decoder App Sine Decoder Open
*Description: Turn on sine wave decoding
*Arguments: *sine_dec sine wave decoding handle
*Return: true success
*Note(s): None.
*********************************************************************
*/
int audio_dec_sine_app_open(struct audio_dec_sine_app_hdl *sine_dec);

/*
*********************************************************************
*Audio Decoder App Sine Decoder Close
*Description: Turn off sine wave decoding
*Arguments: *sine_dec sine wave decoding handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_dec_sine_app_close(struct audio_dec_sine_app_hdl *sine_dec);

/*
*********************************************************************
*Audio Decoder App Sine Probe Deal
*Description: Sine wave decoding parameter preprocessing
*Arguments: *sine_dec sine wave decoding handle
*Return: None.
*Note(s): Sine wave decoding requires preprocessing parameters first
*********************************************************************
*/
void audio_dec_sine_app_probe(struct audio_dec_sine_app_hdl *sine_dec);

/*
*********************************************************************
*Audio Decoder App Sync Open
*Description: Turn on the dec_app decoding synchronization function
*Arguments: *dec dec_app decoding handle
*sample_rate decoding sampling rate
*output_sample_rate output sampling rate
*channels number of channels
*confirm_time sync confirmation time
*Return: synchronization handle
*Note(s): None.
*********************************************************************
*/
void *audio_dec_app_sync_open(struct audio_dec_app_hdl *dec, int sample_rate, int output_sample_rate, u8 channels, int confirm_time);

/*
*********************************************************************
*Audio Decoder App Sync Close
*Description: Turn off the dec_app decoding synchronization function
*Arguments: *sync synchronization handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_dec_app_sync_close(void *sync);

/*
*********************************************************************
*Audio Decoder App Sync Get Entry
*Description: Get the synchronization data flow node
*Arguments: *sync synchronization handle
*Return: data flow node
*Note(s): None.
*********************************************************************
*/
struct audio_stream_entry *audio_dec_app_sync_get_entry(void *sync);

/*
*********************************************************************
*Audio Decoder App Sync Get Resample Entry
*Description: Get the synchronous variable sampling data stream node
*Arguments: *sync synchronization handle
*Return: variable sampling data flow node
*Note(s): None.
*********************************************************************
*/
struct audio_stream_entry *audio_dec_app_sync_get_resample_entry(void *sync);

/*
*********************************************************************
*Audio Decoder App Sync Probe Deal
*Description: Synchronization preprocessing
*Arguments: *sync synchronization handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_dec_app_sync_probe(void *sync);

#endif /*_AUDIO_DEC_APP_H_*/

