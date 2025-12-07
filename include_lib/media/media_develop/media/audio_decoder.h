#ifndef AUDIO_DECODER_H
#define AUDIO_DECODER_H

#include "generic/typedef.h"
#include "generic/list.h"
#include "media/audio_base.h"
#include "media/audio_stream.h"
#include "os/os_api.h"



// decode event
enum {
    AUDIO_DEC_EVENT_CURR_TIME = 0x20,
    AUDIO_DEC_EVENT_END,
    AUDIO_DEC_EVENT_ERR,
    AUDIO_DEC_EVENT_SUSPEND,
    AUDIO_DEC_EVENT_RESUME,
    AUDIO_DEC_EVENT_START,
};

// Resource callback event
enum {
    AUDIO_RES_GET,
    AUDIO_RES_PUT,
};

// decoding status
enum {
    DEC_STA_TRY_START,
    DEC_STA_START,
    DEC_STA_WAIT_STOP,
    DEC_STA_WAIT_SUSPEND,
    DEC_STA_WAIT_RESUME,
    DEC_STA_WAIT_PAUSE,
};

// Ab point repeat mode
enum {
    AB_REPEAT_MODE_BP_A = 0x01,
    AB_REPEAT_MODE_BP_B,
    AB_REPEAT_MODE_CUR,
};

// Decoder command
enum {
    AUDIO_IOCTRL_CMD_SET_BREAKPOINT_A = 0x08,	// Set repeat point a
    AUDIO_IOCTRL_CMD_SET_BREAKPOINT_B,			// Set repeat point b
    AUDIO_IOCTRL_CMD_SET_BREAKPOINT_MODE,		// Set ab point repeat mode

    AUDIO_IOCTRL_CMD_REPEAT_PLAY = 0x90,		// Set loop playback
    AUDIO_IOCTRL_CMD_SET_DEST_PLAYPOS = 0x93,	// Set playback at a specified location
    AUDIO_IOCTRL_CMD_GET_PLAYPOS = 0x94,		// Get time in milliseconds
};

/*
 *Play at specified location
 *After setting, jump to start_time to start playing,
 *If callback_func exists after playing to dest_time, callback_func is called.
 *The corresponding required actions can be implemented in the callback_func callback
 */
struct audio_dest_time_play_param {
    u32 start_time;	// The starting time to jump to the past playback. Unit: ms
    u32 dest_time;	// The target time to jump to the past playback. Unit: ms
    u32(*callback_func)(void *priv);	// Callback after reaching the target time
    void *callback_priv;	// callback parameters
};

/*
 *Get decoding time in milliseconds
 */
struct audio_get_play_ms_time_param {
    u32 time_ms;
};

/*
 *ab point repeat mode structure
 */
struct audio_ab_repeat_mode_param {
    u32 value;
};

/*
 *Loop play fifo
 */
struct fixphase_repair_obj {
    short fifo_buf[18 + 12][32][2];
};

/*
 *Loop playback structure
 *Each playback will cut off some unnecessary frames based on headcut_frame and tailcut_frame.
 *You can control the number of playbacks independently in the repeat_callback() callback. Return non-0 to end the loop.
 */
struct audio_repeat_mode_param {
    int flag;
    int headcut_frame;	// Cut off the first few frames, only mp3 format is valid
    int tailcut_frame;	// Cut off the next few frames, only mp3 format is valid
    int (*repeat_callback)(void *);	// Loop playback callback, return 0 for normal loop; return non-0 to end loop
    void *callback_priv;
    struct fixphase_repair_obj *repair_buf;
};

/*
 *Decoding task CPU usage tracking:
 *Within the trace period trace_period, if the idle time statistics of the decoding task are less than
 *Expected value (idle_expect) will trigger the saturation protection mechanism. The default is to suspend from
 *pend_time. If you want to do the processing yourself, just register trace_hdl
 */
struct audio_decoder_occupy {
    u8 pend_time;		//Suspend time,os time dly(pend time)
    u16 idle_expect;	//Expected idle time during tracking period
    u16 trace_period;	//Tracking period, unit: ms
    int (*trace_hdl)(void *priv, u32 idle_total); //Trace callback function
};

/*
 *Resource processing structure
 *res will be mounted into the linked list first, and then executed sequentially according to the following rules:
 *When protect is set to 1, playback will start immediately (overlay playback) and other res will not end.
 *When preemption is set to 1, playback will start immediately (preemptive playback), which will end the current non-protect mode res
 *When protect and preemption are 0, play according to priority priority
 *When sorted by priority, snatch_same_prio determines whether to put it in front of the same priority
 *Preemption mode and priority mode, there will only be one decoding at the same time
 *Start playing after all preemption modes are played, sorted by priority
 */
struct audio_res_wait {
    struct list_head list_entry;	// linked list. Used for multiple decoding preemption/ordering, etc.
    u8 priority;		// priority
    u8 preemption : 1;	// seize
    u8 protect : 1;		// Protection (overlay)
    u8 only_del : 1; 	// Delete only
    u8 snatch_same_prio : 1; // Put it in front of the same priority
    u8 is_work : 1; 	// Already running
    u32 format;			// format lock
    int (*handler)(struct audio_res_wait *, int event); // callback
};

/*
 *Decoding task structure
 *Link all decodes and execute them in a loop according to the list
 */
struct audio_decoder_task {
    struct list_head head;	// Used for polling processing in decoding tasks
    struct list_head wait;	// Used for multiple decoding preemption/ordering, etc.
    struct audio_decoder_occupy occupy;//
    const char *name;	// Decoding task name
    int wakeup_timer;	// Wake up regularly
    int fmt_lock;		// format lock
    u16 is_add_wait : 1;	// Adding res resources
    u16 step_cnt : 8;
    u16 step_timer;
    void *out_task;		// Use separate tasks for output
};


/*
 *Decode breakpoint structure
 */
struct audio_dec_breakpoint {
    int len;
    u32 fptr;
    int data_len;
    u8 data[0];
    // u8 data[128];
};

struct audio_decoder;


/*
 *Decoding input interface
 *Used to obtain audio data, divided into audio files and audio streams
 */
struct audio_dec_input {
    u32 coding_type;
    // The decoders defined in the p_more_coding_type array will be detected in order.
    // Detect coding_type first and then p_more_coding_type
    u32 *p_more_coding_type;
    u32 data_type : 8;
    union {
        struct { // data_type == AUDIO_INPUT_FILE
            int (*fread)(struct audio_decoder *, void *buf, u32 len);
            int (*fseek)(struct audio_decoder *, u32 offset, int seek_mode);
            int (*ftell)(struct audio_decoder *);
            int (*flen)(struct audio_decoder *);
        } file;

        struct { // data_type == AUDIO_INPUT_FRAME
            int (*fget)(struct audio_decoder *, u8 **frame);
            void (*fput)(struct audio_decoder *, u8 *frame);
            int (*ffetch)(struct audio_decoder *, u8 **frame);
        } frame;
    } ops;
};

/*
 *Callback during decoding process
 */
struct audio_dec_handler {
    int (*dec_probe)(struct audio_decoder *);	// preprocessing. Return a non-zero value and do not run subsequent decoding runs.
    // Decoded output. Decoding will be automatically output to the data stream, and the upper layer does not need to implement this function.
    int (*dec_output)(struct audio_decoder *, s16 *data, int len, void *priv);
    int (*dec_post)(struct audio_decoder *);	// Post-processing
    int (*dec_stop)(struct audio_decoder *);	// Decoding ends
};

/*
 *Data stream decoding information
 */
struct stream_codec_info {
    int  time;
    int  frame_num;
    u32  frame_len;
    int  frame_points;
    int  sequence_number;
    u32  sample_rate;
    u8   channel;
};

/*
 *Decoder structure
 *All decoders mounted to decode require this structure
 *At least functions such as open/start/run/close need to be implemented
 */
struct audio_decoder_ops {
    u32 coding_type;
    void *(*open)(void *priv);	// Open the decoder and get the handle
    int (*start)(void *);		// Start decoding
    int (*get_fmt)(void *, struct audio_fmt *fmt);			// Get decoding information
    int (*set_output_channel)(void *, enum audio_channel);	// Set output channel
    int (*get_play_time)(void *);				// Get the current decoding time
    int (*fast_forward)(void *, int step_s);	// Fast forward, step unit: seconds
    int (*fast_rewind)(void *, int step_s);		// Fast rewind, step unit: seconds
    int (*get_breakpoint)(void *, struct audio_dec_breakpoint *);	// Get breakpoint information
    int (*set_breakpoint)(void *, struct audio_dec_breakpoint *);	// Set breakpoint buf
    int (*stream_info_scan)(void *, struct stream_codec_info *info, void *data, int len);	// Data flow information detection
    int (*set_tws_mode)(void *, int);			// Set tws decoding mode
    int (*run)(void *, u8 *);					// Run decode
    int (*stop)(void *);						// Stop decoding
    int (*close)(void *);						// Turn off decoding to free up space
    int (*reset)(void *);						// Restart decoding
    int (*ioctrl)(void *, u32 cmd, void *parm);	// Decoding control. Such as setting ab point repeat, etc.
};

#define REGISTER_AUDIO_DECODER(ops) \
        const struct audio_decoder_ops ops SEC(.audio_decoder)

extern const struct audio_decoder_ops audio_decoder_begin[];
extern const struct audio_decoder_ops audio_decoder_end[];

#define list_for_each_audio_decoder(p) \
    for (p = audio_decoder_begin; p < audio_decoder_end; p++)


/*
 *Decoding channel
 */
struct audio_decoder {
    struct list_head list_entry;		// linked list. Used for polling processing in decoding tasks
    struct audio_decoder_task *task;	// decoding task
    struct audio_fmt fmt;				// decoding format
    const char *evt_owner;				// Task name used to receive messages
    const struct audio_dec_input *input;			// Decoding input interface
    const struct audio_decoder_ops *dec_ops;		// Decoder interface
    const struct audio_dec_handler *dec_handler;	// Decoding processing callback
    void (*evt_handler)(struct audio_decoder *dec, int, int *);	// event callback
    void *dec_priv;		// Decoder corresponding handle
    void *bp;			// breakpoint
    // u16 id; //ID number
    u16 pick : 1;		// Local unpacking and decoding markers
    u16 tws : 1;		// Local tws decoding mark
    u16 output_err : 1;	// Decoding output error
    u16 read_err : 1;	// decoding read error
    u16 open_step : 4;
    u8 run_max;			// Maximum number of normal decodes
    // u8 output_channel; //Output channel
    u8 state;			// decoding status
    u8 err;				// Decoding end error type flag
    u8 remain;			// Decoding output completion flag
    volatile u8 resume_flag;// Decode activation flag
    u32 magic;			// Private tag for event callback
    u32 process_len;	// Data stream processing length
    struct audio_stream_entry entry;	// Audio streaming port
    void *out_task_ch;	// Use separate tasks for output
};

// Decoding output channel type
#define AUDIO_DEC_ORIG_CH       AUDIO_CH_LR
#define AUDIO_DEC_L_CH          AUDIO_CH_L
#define AUDIO_DEC_R_CH          AUDIO_CH_R
#define AUDIO_DEC_MONO_LR_CH    AUDIO_CH_DIFF
#define AUDIO_DEC_DUAL_L_CH     AUDIO_CH_DUAL_L
#define AUDIO_DEC_DUAL_R_CH     AUDIO_CH_DUAL_R
#define AUDIO_DEC_DUAL_LR_CH    AUDIO_CH_DUAL_LR

#define AUDIO_DEC_IS_MONO(ch)	(((ch)==AUDIO_DEC_L_CH) || ((ch)==AUDIO_DEC_R_CH) || ((ch)==AUDIO_DEC_MONO_LR_CH))

/*
*********************************************************************
*Audio Decoder Task Create
*Description: Create decoding task
*Arguments: *task task handle
**name task name
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_decoder_task_create(struct audio_decoder_task *task, const char *name);

/*
*********************************************************************
*Audio Decoder Task Add ResWait
*Description: Add decoding channel resources to the decoding task
*Arguments: *task decoding task handle
**wait decode resource handle
*Return: 0 success
*Note(s): After adding to the linked list, press *wait to configure information playback
*********************************************************************
*/
int audio_decoder_task_add_wait(struct audio_decoder_task *task, struct audio_res_wait *wait);

/*
*********************************************************************
*Audio Decoder Task Delete ResWait
*Description: Decoding task deletes decoding channel resources
*Arguments: *task decoding task handle
**wait decode resource handle
*Return: None.
*Note(s): After the current one is deleted, if there is still res in the linked list, playback will continue according to the rules.
*********************************************************************
*/
void audio_decoder_task_del_wait(struct audio_decoder_task *task, struct audio_res_wait *wait);

/*
*********************************************************************
*Audio Decoder Get Task ResWait state
*Description: Get the number of resources in the decoding task list
*Arguments: *task decoding task handle
*Return: ResWait quantity
*Note(s): None.
*********************************************************************
*/
int audio_decoder_task_wait_state(struct audio_decoder_task *task);

/*
*********************************************************************
*Audio Decoder Resume All Decoder Channel
*Description: Activate all decodes in the decoding task list
*Arguments: *task decoding task handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_decoder_resume_all(struct audio_decoder_task *task);

/*
*********************************************************************
*Audio Decoder Add Format Lock
*Description: Add format lock to decoding task resources
*Arguments: *task decoding task handle
*fmt decoding format
*Return: 0 success
*Note(s): After locking, subsequent decoding will not be able to use this decoding
*********************************************************************
*/
int audio_decoder_fmt_lock(struct audio_decoder_task *task, int fmt);

/*
*********************************************************************
*Audio Decoder Add Format Unlock
*Description: Unlock decoding task resource format lock
*Arguments: *task decoding task handle
*fmt decoding format
*Return: 0 success
*Note(s): After unlocking, subsequent decoding can use this decoding
*********************************************************************
*/
int audio_decoder_fmt_unlock(struct audio_decoder_task *task, int fmt);


/*
*********************************************************************
*Audio Decoder Output
*Description: Decoding output
*Arguments: *_dec decoding handle
**buf output buf
*len output length
**priv private parameters
*Return: How much data was output
*Note(s): If the decoding output cannot be output, it will be suspended. You need to call resume to activate the decoding.
*********************************************************************
*/
int audio_decoder_put_output_buff(void *_dec, void *buff, int len, void *priv);

/*
*********************************************************************
*Audio Decoder Read Data
*Description: Decoded reading
*Arguments: *_dec decoding handle
**buf output buf
*len output length
*offset reading offset
*Return: How long it was read (negative number returned on error)
*Note(s): Only file decoding is available
*********************************************************************
*/
int audio_decoder_read_data(void *_dec, u8 *data, int len, u32 offset);

/*
*********************************************************************
*Audio Decoder Get Input Len
*Description: Get the decoded file length
*Arguments: *_dec decoding handle
*Return: file length
*Note(s): Only file decoding is available
*********************************************************************
*/
int audio_decoder_get_input_data_len(void *_dec);

/*
*********************************************************************
*Audio Decoder Get Frame Data
*Description: Get the content of the streaming data frame
*Arguments: *_dec decoding handle
***frame returns frame information
*Return: frame length
*Note(s): Only stream data decoding is available
*********************************************************************
*/
int audio_decoder_get_frame(void *_dec, u8 **frame);

/*
*********************************************************************
*Audio Decoder Fetch Frame
*Description: Check the content of the stream data frame
*Arguments: *_dec decoding handle
***frame returns frame information
*Return: frame length
*Note(s): Only stream data decoding is available. The data is not read, only the content is viewed
*********************************************************************
*/
int audio_decoder_fetch_frame(void *_dec, u8 **frame);

/*
*********************************************************************
*Audio Decoder Put Frame
*Description: The stream data frame is used up
*Arguments: *_dec decoding handle
**frame frame information
*Return: None.
*Note(s): Only stream data decoding is available
*********************************************************************
*/
void audio_decoder_put_frame(void *_dec, u8 *frame);

/*
*********************************************************************
*Audio Decoder Open Channel
*Description: Open a decoding channel
*Arguments: *dec decoding handle
**input: decode input parameter information
**task: decoding task handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_decoder_open(struct audio_decoder *dec, const struct audio_dec_input *input,
                       struct audio_decoder_task *task);

/*
*********************************************************************
*Audio Decoder Get Data Type
*Description: Get the configured decoding type
*Arguments: *_dec decoding handle
*Return: decoding type AUDIO_INPUT_FILE or AUDIO_INPUT_FRAME
*Note(s): None.
*********************************************************************
*/
int audio_decoder_data_type(void *_dec);

/*
*********************************************************************
*Audio Decoder Get Format
*Description: Get decoder format information
*Arguments: *_dec decoding handle
***Format information obtained by fmt
*Return: 0 success
*Note(s): When the decoder is not open, try to open the decoder
*********************************************************************
*/
int audio_decoder_get_fmt(struct audio_decoder *dec, struct audio_fmt **fmt);

/*
*********************************************************************
*Audio Decoder Set Format
*Description: Set decoding format information
*Arguments: *_dec decoding handle
**fmt format information
*Return: 0 success
*Note(s): Directly specify the decoding format, such as sbc decoding, etc.
*********************************************************************
*/
int audio_decoder_set_fmt(struct audio_decoder *dec, struct audio_fmt *fmt);

/*
*********************************************************************
*Audio Decoder Get Format Info
*Description: Get decoder format information in real time
*Arguments: *dec decoding handle
**Format information obtained by fmt
*Return: 0 success
*Note(s): Can only be called after successful decoding. The decoder get_fmt() interface is called in the function
*********************************************************************
*/
int audio_decoder_get_fmt_info(struct audio_decoder *dec, struct audio_fmt *fmt);

/*
*********************************************************************
*Audio Decoder Set Deal Handler
*Description: Set decoding processing handler
*Arguments: *dec decoding handle
**handler decoding processing handler
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_set_handler(struct audio_decoder *dec, const struct audio_dec_handler *handler);


/*
*********************************************************************
*Audio Decoder Set Event Handler
*Description: Set decoding event callback
*Arguments: *dec decoding handle
**handler callback function
*maigc private identifier
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_set_event_handler(struct audio_decoder *dec,
                                     void (*handler)(struct audio_decoder *, int, int *), u32 magic);


/*
*********************************************************************
*Audio Decoder Set Output Channel
*Description: Set the decoding output channel type
*Arguments: *dec decoding handle
*channel channel type
*Return: 0 success
*Note(s): The decoder set_output_channel() interface is called in the function
*********************************************************************
*/
int audio_decoder_set_output_channel(struct audio_decoder *dec, enum audio_channel);

/*
*********************************************************************
*Audio Decoder Start
*Description: Start decoding
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): Call the decoder start() interface in the function
*********************************************************************
*/
int audio_decoder_start(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Stop
*Description: Stop decoding
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): None
*********************************************************************
*/
int audio_decoder_stop(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Pause
*Description: Decoding paused
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): None
*********************************************************************
*/
int audio_decoder_pause(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Suspend
*Description: Decoding pending
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): None
*********************************************************************
*/
int audio_decoder_suspend(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Resume
*Description: Decoding pending activation
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): None
*********************************************************************
*/
int audio_decoder_resume(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Close
*Description: Turn off decoding
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): None
*********************************************************************
*/
int audio_decoder_close(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Reset
*Description: decoder reset
*Arguments: *dec decoding handle
*Return: 0 success
*Note(s): Call the decoder reset() interface in the function
*********************************************************************
*/
int audio_decoder_reset(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Set Breakpoint Handler
*Description: Set decoding breakpoint handle
*Arguments: *dec decoding handle
**bp breakpoint handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_set_breakpoint(struct audio_decoder *dec, struct audio_dec_breakpoint *bp);

/*
*********************************************************************
*Audio Decoder Get Breakpoint
*Description: Get decoding breakpoint information
*Arguments: *dec decoding handle
**bp breakpoint handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_decoder_get_breakpoint(struct audio_decoder *dec, struct audio_dec_breakpoint *bp);

/*
*********************************************************************
*Audio Decoder Forward
*Description: Decoding fast forward
*Arguments: *dec decoding handle
*step_s fast forward step (counted in seconds)
*Return: 0 success
*Note(s): The decoder fast_forward() interface is called in the function
*********************************************************************
*/
int audio_decoder_forward(struct audio_decoder *dec, int step_s);

/*
*********************************************************************
*Audio Decoder Rewind
*Description: Decoding fast rewind
*Arguments: *dec decoding handle
*step_s rewind step (counted in seconds)
*Return: 0 success
*Note(s): The decoder fast_rewind() interface is called in the function
*********************************************************************
*/
int audio_decoder_rewind(struct audio_decoder *dec, int step_s);

/*
*********************************************************************
*Audio Decoder Get Total Time
*Description: Get the total decoding time
*Arguments: *dec decoding handle
*Return: total decoding time
*Note(s): None.
*********************************************************************
*/
int audio_decoder_get_total_time(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Get Play Time
*Description: Get the current time of decoding
*Arguments: *dec decoding handle
*Return: decode the current time
*Note(s): The decoder get_play_time() interface is called in the function
*********************************************************************
*/
int audio_decoder_get_play_time(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Set Pick Status
*Description: Set decoding and unpacking mode
*Arguments: *dec decoding handle
*pick unpacking enable
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_set_pick_stu(struct audio_decoder *dec, u8 pick);

/*
*********************************************************************
*Audio Decoder Get Pick Status
*Description: Get decoding and unpacking mode
*Arguments: *dec decoding handle
*Return: 1 Unpack
*Note(s): None.
*********************************************************************
*/
int audio_decoder_get_pick_stu(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Set Tws Status
*Description: Set decoding tws mode
*Arguments: *dec decoding handle
*tws tws mode enable
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_set_tws_stu(struct audio_decoder *dec, u8 tws);

/*
*********************************************************************
*Audio Decoder Get Tws Status
*Description: Get decoding tws mode
*Arguments: *dec decoding handle
*Return: 1 tws mode
*Note(s): None.
*********************************************************************
*/
int audio_decoder_get_tws_stu(struct audio_decoder *dec);

/*
*********************************************************************
*Audio Decoder Set Max Run Number
*Description: Set the maximum number of times that decoding can be executed per polling
*Arguments: *dec decoding handle
*run_max maximum number of times
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_set_run_max(struct audio_decoder *dec, u8 run_max);

/*
*********************************************************************
*Audio Decoder Dual Channel Switch To Other
*Description: Convert two channels to other channels
*Arguments: ch_type output channel type
*half_lr determines whether the combined channels are divided by 2
**data data
*len data length
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_dual_switch(u8 ch_type, u8 half_lr, s16 *data, int len);

/*
*********************************************************************
*Audio Decoder Find Coding Type Have Used
*Description: Check whether the decoder has been used
*Arguments: *task decoding task handle
*coding_type decoder type
*Return: 1 has been used
*Note(s): None.
*********************************************************************
*/
int audio_decoder_find_coding_type(struct audio_decoder_task *task, u32 coding_type);

/*
*********************************************************************
*Audio Decoder Check Running Decoder Number
*Description: Count the number of running decodes
*Arguments: *task decoding task handle
*Return: Number of decodes being run
*Note(s): The statistical decoding status is DEC_STA_START or DEC_STA_WAIT_RESUME
*********************************************************************
*/
int audio_decoder_running_number(struct audio_decoder_task *task);

/*
*********************************************************************
*Audio Decoder Ioctrl
*Description: Decoder control
*Arguments: *dec decoding handle
*cmd control command
**parm control parameters
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_decoder_ioctrl(struct audio_decoder *dec, u32 cmd, void *parm);


/*
*********************************************************************
*Audio Decoder Output Task Create
*Description: Create decoding output task
*Arguments: *task task handle
**out_task_name decode output task name
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_decoder_out_task_create(struct audio_decoder_task *task, const char *out_task_name);

/*
*********************************************************************
*Audio Decoder Output Task Destroy
*Description: Delete decoding output task
*Arguments: *task task handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_out_task_destroy(struct audio_decoder_task *task);

/*
*********************************************************************
*Audio Decoder Output Task Channel Enable
*Description: Set decoding output task enable
*Arguments: *dec decoding handle
*len output buffer length
*Return: 0 success
*Note(s): When the decoding output length is greater than the set length, the channel output task enable will be turned off.
*********************************************************************
*/
int audio_decoder_out_task_ch_enable(struct audio_decoder *dec, int len);

/*
*********************************************************************
*Audio Decoder Resume Output Task
*Description: Activate decoding output task
*Arguments: *dec decoding handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_decoder_resume_out_task(struct audio_decoder *dec);


#endif

