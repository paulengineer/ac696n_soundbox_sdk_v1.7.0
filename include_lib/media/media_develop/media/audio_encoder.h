#ifndef AUDIO_ENCODER_H
#define AUDIO_ENCODER_H

#include "generic/typedef.h"
#include "generic/list.h"
#include "generic/circular_buf.h"
#include "media/audio_base.h"


// encoding event
enum {
    AUDIO_ENC_EVENT_CURR_TIME = 0x20,
    AUDIO_ENC_EVENT_END,
    AUDIO_ENC_EVENT_ERR,
    AUDIO_ENC_EVENT_SUSPEND,
    AUDIO_ENC_EVENT_RESUME,
};


/*
 *Coding task structure
 *Link all codes and execute them in a loop according to the list
 */
struct audio_encoder_task {
    struct list_head head;
    const char *name;
};


struct audio_encoder;


/*
 *Coding input interface
 *Used to obtain PCM data
 */
struct audio_enc_input {
    int (*fget)(struct audio_encoder *, s16 **frame, u16 frame_len);
    void (*fput)(struct audio_encoder *, s16 *frame);
};

/*
 *Callback during encoding processing
 */
struct audio_enc_handler {
    int (*enc_probe)(struct audio_encoder *);
    int (*enc_output)(struct audio_encoder *, u8 *data, int len);
    int (*enc_post)(struct audio_encoder *);
    int (*enc_close)(struct audio_encoder *);//add by wuxu 20200221
};

/*
 *Encoder structure
 *All encoders mounted to the encoding require this structure
 *At least functions such as open/start/run/close need to be implemented
 */
struct audio_encoder_ops {
    u32 coding_type;
    void *(*open)(void *priv);
    int (*start)(void *);
    int (*set_fmt)(void *, struct audio_fmt *fmt);
    int (*run)(void *);
    int (*stop)(void *);
    int (*close)(void *);
    int (*ioctrl)(void *, int argc, int argv[]);
};

#define REGISTER_AUDIO_ENCODER(ops) \
        const struct audio_encoder_ops ops SEC(.audio_encoder)

extern const struct audio_encoder_ops audio_encoder_begin[];
extern const struct audio_encoder_ops audio_encoder_end[];

#define list_for_each_audio_encoder(p) \
    for (p = audio_encoder_begin; p < audio_encoder_end; p++)


#define AUDIO_ENC_OS_MUTEX_EN     1

#if (AUDIO_ENC_OS_MUTEX_EN)
#include "os/os_api.h"
#endif//AUDIO_ENC_OS_MUTEX_EN

/*
 *Encoding channel
 */
struct audio_encoder {
    struct list_head entry;				// linked list. Used for polling processing in encoding tasks
    struct audio_encoder_task *task;	// coding tasks
    struct audio_fmt fmt;				// encoding format
    const char *evt_owner;				// Task name used to receive messages
    const struct audio_enc_input *input;			// Coding input interface
    const struct audio_encoder_ops *enc_ops;		// Encoder interface
    const struct audio_enc_handler *enc_handler;	// Encoding processing callback
    void (*evt_handler)(struct audio_encoder *enc, int, int *);	// event callback
    void *enc_priv;		// Encoder corresponding handle
    // u32 pend_timeout;
    s16 *pcm_frame;		// encoded frame data
    u16 pcm_remain;		// Frame data remaining length
    u16 pcm_len;		// Frame data length
    s16 *output_buffs;		// buf for output
    u16 output_buff_size;	// Output buf size
    u8 output_buff_num;		// Output buf quantity
    u8 curr_output_buff;	// The currently used output buf
    // u8 output_channel;
    u8 state;		// encoding status
    u8 err;		// End of encoding error type tag
    volatile u8 resume_flag;// encoding activation tag
    u32 magic;	// Private tag for event callback
#if (AUDIO_ENC_OS_MUTEX_EN)
    OS_MUTEX mutex;	// mutually exclusive
#endif//AUDIO_ENC_OS_MUTEX_EN
};

// Encoder commands
enum {
    AUDIO_ENCODER_IOCTRL_CMD_GET_HEAD_INFO = 0x0,
    AUDIO_ENCODER_IOCTRL_CMD_GET_TIME,
};

/*
*********************************************************************
*Audio Encoder Task Create
*Description: Create a coding task
*Arguments: *task task handle
**name task name
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_task_create(struct audio_encoder_task *task, const char *name);

/*
*********************************************************************
*Audio Encoder Delete Task
*Description: Delete coding task
*Arguments: *task task handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_task_del(struct audio_encoder_task *task);

/*
*********************************************************************
*Audio Encoder Resume All Encoder Channel
*Description: Activate all codes in the coding task list
*Arguments: *task task handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_resume_all(struct audio_encoder_task *task);

/*
*********************************************************************
*Audio Encoder Get Output Buff
*Description: Get the encoding output buf
*Arguments: *_enc encoding handle
***buf output buf
*Return: output buf length
*Note(s): None.
*********************************************************************
*/
int audio_encoder_get_output_buff(void *_enc, s16 **buf);

/*
*********************************************************************
*Audio Encoder Put Output Buff
*Description: Encoding output
*Arguments: *_enc encoding handle
***buf output buf
*len output length
*Return: How much data was output
*Note(s): None.
*********************************************************************
*/
int audio_encoder_put_output_buff(void *_enc, void *buff, int len);

/*
*********************************************************************
*Audio Encoder Get Frame
*Description: Get frame data
*Arguments: *_enc encoding handle
***frame returns frame information
*frame_len gets the maximum frame length
*Return: actual frame length
*Note(s): None.
*********************************************************************
*/
int audio_encoder_get_frame(void *_enc, s16 **frame, u16 len);

/*
*********************************************************************
*Audio Encoder Put Frame
*Description: The data frame is used up
*Arguments: *_enc encoding handle
**frame frame information
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_encoder_put_frame(void *_enc, s16 *frame);

/*
*********************************************************************
*Audio Encoder Open Channel
*Description: Open an encoding channel
*Arguments: *enc encoding handle
**input encoded input parameter information
**task encoding task handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_open(struct audio_encoder *enc, const struct audio_enc_input *input,
                       struct audio_encoder_task *task);

/*
*********************************************************************
*Audio Encoder Get Format
*Description: Get encoder format information
*Arguments: *enc encoding handle
***Format information obtained by fmt
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_get_fmt(struct audio_encoder *enc, struct audio_fmt **fmt);

/*
*********************************************************************
*Audio Encoder Set Format
*Description: Set encoding format information
*Arguments: *enc encoding handle
**fmt format information
*Return: 0 success
*Note(s): When the encoder is not open, try to open the encoder
*********************************************************************
*/
int audio_encoder_set_fmt(struct audio_encoder *enc, struct audio_fmt *fmt);

/*
*********************************************************************
*Audio Encoder Set Deal Handler
*Description: Set encoding processing handler
*Arguments: *enc encoding handle
**handler encoding processing handler
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_encoder_set_handler(struct audio_encoder *enc, const struct audio_enc_handler *handler);


/*
*********************************************************************
*Audio Encoder Set Event Handler
*Description: Set encoding event callback
*Arguments: *enc encoding handle
**handler callback function
*maigc private identifier
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_encoder_set_event_handler(struct audio_encoder *enc,
                                     void (*handler)(struct audio_encoder *, int, int *), u32 maigc);

/*
*********************************************************************
*Audio Encoder Set Output Buff
*Description: Set encoding output buf
*Arguments: *enc encoding handle
**buffs output buf
*buff_size single buf size
*buff_num How many bufs are there in total?
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_encoder_set_output_buffs(struct audio_encoder *enc, s16 *buffs,
                                    u16 buff_size, u8 buff_num);

/*
*********************************************************************
*Audio Encoder Start
*Description: Start coding
*Arguments: *enc encoding handle
*Return: 0 success
*Note(s): Call the encoder start() interface in the function
*********************************************************************
*/
int audio_encoder_start(struct audio_encoder *enc);

/*
*********************************************************************
*Audio Encoder Stop
*Description: Stop encoding
*Arguments: *enc encoding handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_stop(struct audio_encoder *enc);

/*
*********************************************************************
*Audio Encoder Suspend
*Description: Encoding pending
*Arguments: *enc encoding handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_suspend(struct audio_encoder *enc, int timeout_ms);

/*
*********************************************************************
*Audio Encoder Resume
*Description: Encoding pending activation
*Arguments: *enc encoding handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_resume(struct audio_encoder *enc);

/*
*********************************************************************
*Audio Encoder Close
*Description: Turn off encoding
*Arguments: *enc encoding handle
*Return: 0 success
*Note(s): None.
*********************************************************************
*/
int audio_encoder_close(struct audio_encoder *enc);

/*
*********************************************************************
*Audio Encoder Ioctrl
*Description: Encoder control
*Arguments: *enc encoding handle
*argc control parameters
*Return: -EINVAL error. Other controller returns
*Note(s): Call the encoder ioctrl() interface in the function
*********************************************************************
*/
int audio_encoder_ioctrl(struct audio_encoder *enc, int argc, ...);


#endif

