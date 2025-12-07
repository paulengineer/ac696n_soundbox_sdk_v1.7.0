#ifndef _EQ_API_H_
#define _EQ_API_H_

#include "typedef.h"
#include "asm/hw_eq.h"
#define EQ_CHANNEL_MAX      2

#define EQ_SR_IDX_MAX       9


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
    u32 channels : 2;    //Number of channels
    u32 online_en : 1;   //Whether to support online debugging 1: Support 0: Not support
    u32 mode_en : 1;     //Support writing 1 in the default coefficient table
    u32 remain_en : 1;   //Data output supports remain, write 1
    u32 no_wait : 1;     //Whether to enable asynchronous eq, 1: enabled 0: not enabled
    u32 max_nsection : 6;//The maximum number of eq sections, fill in according to use, should be less than or equal to eq section max
    u32 nsection : 6;    //The actual number of eq segments required must be less than or equal to max nsection
    u32 drc_en: 1;       //When using 16bit DRC, hardware eq is used to accelerate the divider part. Currently, 32bit DRC is used by default.
    u8 out_32bit : 1;    //Whether to support 32bit eq output, out_32bit can only write 1 when no_wait writes 1
    audio_eq_filter_cb cb;//Get the callback function of eq coefficient
    u32 eq_name;         //The eq name is used to distinguish different eq update coefficients during online debugging. When playing songs, it is generally written as song_eq_mode.
    u32 sr;              //Sampling rate, fill in based on the actual sampling rate of the current data

    void *priv;          //private pointer
    int (*output)(void *priv, void *data, u32 len);//Asynchronous eq output callback
    void (*irq_callback)(void *priv);//Total segment callback function, data flow activation
};

#ifdef CONFIG_EQ_SUPPORT_ASYNC
struct audio_eq_async {
    u16 ptr;
    u16 len;
    u16 buf_len;
    u16 clear : 1;
    u16 out_stu : 1;
    char *buf;
};
#endif

struct audio_eq {
    void *eq_ch;                               //Hardware eq handle
    u32 sr;                                    //Sampling rate
    u32 remain_flag : 1;                       //The data has not been output yet
    u32 updata : 1;                            //Whether the coefficient needs to be updated
    u32 online_en : 1;                         //Whether to support online debugging 1: Support 0: Not support
    u32 mode_en : 1;                           //Support writing 1 in the default coefficient table
    u32 remain_en : 1;                         //Data output supports remain, write 1
    u32 start : 1;                             //eqstartidentification
    u32 max_nsection : 6;                      //EqMaximum number of segments
    u32 check_hw_running : 1;                  //When detecting that the hardware is running, do not wait for it to complete 1: Set the check 0: Do not check
    u32 eq_name;                               //Eq identification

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

    struct eq_seg_info *eq_seg_tab;                 //Coefficient table before operation
    int *eq_coeff_tab;                              //Coefficient table after operation
    void *entry;                                   //invalid
    const char *event_owner;                        //Record the task in which the data handler is located
};

/*----------------------------------------------------------------------------*/
/**@brief eq module initialization
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_eq_init(void);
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

#endif

