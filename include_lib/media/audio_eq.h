#ifndef _EQ_API_H_
#define _EQ_API_H_

#include "typedef.h"
#include "asm/hw_eq.h"
#include "media/audio_stream.h"
#include "system/timer.h"
#include "system/init.h"

#define EQ_CHANNEL_MAX      2

#define EQ_SR_IDX_MAX       9

#define AUDIO_EQ_HIGH          2
#define AUDIO_EQ_BASS          3

/*eq type*/
typedef enum {
    EQ_MODE_NORMAL = 0,
    EQ_MODE_ROCK,
    EQ_MODE_POP,
    EQ_MODE_CLASSIC,
    EQ_MODE_JAZZ,
    EQ_MODE_COUNTRY,
    EQ_MODE_CUSTOM,//Customize
    EQ_MODE_MAX,
} EQ_MODE;

/*eq type*/
typedef enum {
    EQ_TYPE_FILE = 0x01,
    EQ_TYPE_ONLINE,
    EQ_TYPE_MODE_TAB,
} EQ_TYPE;

#define audio_eq_filter_info 	eq_coeff_info

typedef int (*audio_eq_filter_cb)(void *eq, int sr, struct audio_eq_filter_info *info);

struct audio_eq_param {
    u8 no_wait : 1;     //Whether to enable asynchronous eq, 1: enabled 0: not enabled
    u8 max_nsection : 6;//The maximum number of eq sections, fill in according to use, should be less than or equal to eq section max
    u8 nsection : 6;    //The actual number of eq segments required must be less than or equal to max nsection
    u8 out_32bit : 1;    //Whether to support 32bit eq output, out_32bit can only write 1 when no_wait writes 1
    u8 channels : 2;    //Number of channels
    u8 fade: 1;         //Whether coefficient update needs to be faded in
    float fade_step;    //Fade in step (0.1f~1.0f)
    audio_eq_filter_cb cb;//Get the callback function of eq coefficient
    u32 eq_name;         //The eq name is used to distinguish different eq update coefficients during online debugging. When playing songs, it is generally written as song_eq_mode.
    u32 sr;              //Sampling rate, fill in based on the actual sampling rate of the current data

    float global_gain;
    struct eq_seg_info *seg;//
    float global_gain_r;
    struct eq_seg_info *seg_r;//


    void *priv;          //private pointer
    int (*output)(void *priv, void *data, u32 len);//Asynchronous eq output callback, when used in node mode, output is configured with NULL
    void (*irq_callback)(void *priv);//Total segment callback function, data flow activation
};
struct audio_eq_fade {
    u8 nsection;
    u16 timer;
    float cur_global_gain;
    float use_global_gain;
    struct eq_seg_info *cur_seg;
    struct eq_seg_info *use_seg;
} ;

struct high_bass {
    int freq;     //Write 0 for the frequency, and the default 125hz and 12khz will be used internally.
    int gain;    //Gain range -12~12
};


#ifdef CONFIG_EQ_SUPPORT_ASYNC
struct audio_eq_async {
    u16 ptr;
    u16 len;
    u16 buf_len;
    u8 clear;
    u8 out_stu;
    char *buf;
};
#endif

struct audio_eq {
    void *eq_ch;                               //Hardware eq handle
    u8 updata;                            //Whether the coefficient needs to be updated
    u8 start;                             //eqstartidentification
    u8 max_nsection;                      //EqMaximum number of segments
    u8 cur_nsection;                      //Current eq segment number
    u8 check_hw_running;                  //When detecting that the hardware is running, do not wait for it to complete 1: Set the check 0: Do not check
    u8 async_en;
    u8 out_32bit;
    u8 ch_num;
    u32 sr;                                    //Sampling rate
    u32 eq_name;                               //Eq identification
    u32 mask[2];
    float global_gain;
    float global_gain_r;
    s16 *eq_out_buf;//Synchronous mode, 32bit output, when out is null, internal application eq out buf
    int out_buf_size;
    int eq_out_points;
    int eq_out_total;
    struct audio_stream_entry entry;	// Audio streaming port

#ifdef CONFIG_EQ_SUPPORT_ASYNC
    void *run_buf;
    void *run_out_buf;
    int run_len;
    struct audio_eq_async async;                     //Asynchronous eq output management
#endif
    u32 mute_cnt_l;                                  //Left channel eq mem clear count
    u32 mute_cnt_r;                                  //Right channel eq mem clear count
    u32 mute_cnt_max;                                //Record the maximum number of points. If this number is exceeded, eq mem is cleared.

    audio_eq_filter_cb cb;                           //Coefficient callback
    void *output_priv;                               //private pointer
    int (*output)(void *priv, void *data, u32 len);  //Output callback

    struct eq_seg_info *eq_seg_tab;                 //Coefficient table before operation, can be used in special applications
    struct eq_seg_info *seg;                        //Coefficient table before operation, specified when initializing audio eq param
    struct eq_seg_info *seg_r;                      //Coefficient table before operation, specified when initializing audio eq param
    int *eq_coeff_tab;                              //Coefficient table after operation
    struct list_head hentry;                        //
    const char *event_owner;                        //Record the task in which the data handler is located
    struct audio_eq_fade *fade;
    struct audio_eq_fade *fade_r;
    float fade_step;
};

/*----------------------------------------------------------------------------*/
/**@brief eq module initialization
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_init(void);
void audio_eq_init_new(int eq_section_num);
/*----------------------------------------------------------------------------*/
/**@brief eq open
   @param *param: eq parameter handle, see the structure struct audio_eq_param for parameters details
   @return eq handle
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_open(struct audio_eq *eq, struct audio_eq_param *param);
/*----------------------------------------------------------------------------*/
/**@brief asynchronous eq setting output callback
   @param eq: handle
   @param *output: callback function
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_set_output_handle(struct audio_eq *eq, int (*output)(void *priv, void *data, u32 len), void *output_priv);
/*----------------------------------------------------------------------------*/
/**@brief Synchronous eq setting output buf
   @param eq: handle
   @param *output: callback function
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_set_output_buf(struct audio_eq *eq, s16 *buf, u32 len);
/*----------------------------------------------------------------------------*/
/**@brief eq sets the sampling rate
   @param eq: handle
   @param sr: sampling rate
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_set_samplerate(struct audio_eq *eq, int sr);
/*----------------------------------------------------------------------------*/
/**@brief eq sets the number of input and output channels
   @param eq: handle
   @param channel: number of channels
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_set_channel(struct audio_eq *eq, u8 channel);

/*----------------------------------------------------------------------------*/
/**@brief Set to check whether eq is running
   @param eq: handle
   @param check_hw_running: 1: Set check 0: No check
   @return
   @note When it is detected that the hardware is running, it does not wait for its completion and returns directly. Only asynchronous EQ is valid.
*/
/*----------------------------------------------------------------------------*/
int audio_eq_set_check_running(struct audio_eq *eq, u8 check_hw_running);
/*----------------------------------------------------------------------------*/
/**@brief Set eq information
   @param eq: handle
   @param channels: Set the number of input and output channels
   @param out_32bit: enable eq to output 32bit data, 1: output 32bit data, 0: output 16bit data
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_set_info(struct audio_eq *eq, u8 channels, u8 out_32bit);

/*----------------------------------------------------------------------------*/
/**@brief Set eq information
   @param eq: handle
   @param channels: Set the number of input and output channels
   @param in_mode: enable eq to input 32bit data, 2: float, 1: input 32bit data, 0: input 16bit data
   @param out_mode: enable eq to output 32bit data, 2: float, 1: output 32bit data, 0: output 16bit data
   @param run_mode: running mode, 0: normal, 1: mono, 2: stereo
   @param data_in_mode: Input data storage mode 0: block mode 1: sequence mode
   @param data_out_mode: Input data storage mode 0: block mode 1: sequence mode
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_set_info_new(struct audio_eq *eq, u8 channels, u8 in_mode, u8 out_mode, u8 run_mode, u8 data_in_mode, u8 data_out_mode);

/*----------------------------------------------------------------------------*/
/**@brief eq start
   @param eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_start(struct audio_eq *eq);
/*----------------------------------------------------------------------------*/
/**@brief eq data processing
   @param eq: handle
   @param *data: input data address
   @param len: input data length
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_run(struct audio_eq *eq, s16 *data, u32 len);
/*----------------------------------------------------------------------------*/
/**@brief eqclose
   @param eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_close(struct audio_eq *eq);


#ifdef CONFIG_EQ_SUPPORT_ASYNC
/*----------------------------------------------------------------------------*/
/**@brief Clear the remaining data of asynchronous eq
   @param eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_async_data_clear(struct audio_eq *eq);
#endif
/*----------------------------------------------------------------------------*/
/**@brief Get the remaining data of asynchronous eq
   @param eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_eq_data_len(struct audio_eq *eq);


/*----------------------------------------------------------------------------*/
/**@brief audio_eq_open is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param *parm: eq parameter handle, see the structure struct audio_eq_param for parameters details
   @return eq handle
   @note
*/
/*----------------------------------------------------------------------------*/
struct audio_eq *audio_dec_eq_open(struct audio_eq_param *parm);
/*----------------------------------------------------------------------------*/
/**@brief audio_eq_close is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param eq handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_dec_eq_close(struct audio_eq *eq);

/*----------------------------------------------------------------------------*/
/**@brief audio_eq_run is re-encapsulated to simplify use. This interface is not connected to audio_stream stream processing.
   @param eq handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_dec_eq_run(struct audio_eq *eq, s16 *data,  s16 *out, u16 len);

/*
 *Set the total gain of the channel
 * */
void cur_eq_set_global_gain(u32 eq_name, float g_Gain);
/*
 *Set a certain eq correlation coefficient
 *seg:eq coefficient
 *nsection: number of sections of eq
 *design: Whether to cover the input coefficient table 1: Not covered 0: Covered
 * */
void cur_eq_set_update(u32 eq_name, struct eq_seg_info *seg, u32 nsection, u32 design);
/*
 *Set the total gain of the right channel
 * */
void cur_eq_right_ch_set_global_gain(u32 eq_name, float g_Gain);
/*
 *Set the eq correlation coefficient of a certain section of the right channel
 *seg:eq coefficient
 *nsection: number of sections of eq
 *design: Whether to cover the input coefficient table 1: Not covered 0: Covered
 * */
void cur_eq_right_ch_set_update(u32 eq_name, struct eq_seg_info *seg, u32 nsection, u32 design);
/*
 *eq coefficient callback
 * */
int eq_get_filter_info(void *_eq, int sr, struct audio_eq_filter_info *info);
/*
 *Get the pointer of the currently running eq through eq_name
 * */
struct audio_eq *get_cur_eq_hdl_by_name(u32 eq_name);
#endif

