/*****************************************************************
>file name : audio_sync.h
>author : lichao
>create time : Fri 29 May 2020 11:11:23 AM CST
*****************************************************************/
#ifndef _ASM_AUDIO_SYNC_H_
#define _ASM_AUDIO_SYNC_H_
#include "media/audio_stream.h"

#define AUDIO_SYNC_OUTPUT_IDLE                  0
#define AUDIO_SYNC_OUTPUT_PROBE                 1 //Output pre-processing
#define AUDIO_SYNC_OUTPUT_START                 2 //Output starts
#define AUDIO_SYNC_OUTPUT_MISS_DATA             3 //Output sample missing sample points
#define AUDIO_SYNC_OUTPUT_ALIGN_COMPLETE        4 //Output alignment completed

#define AUDIO_SYNC_DAC                          0
#define AUDIO_SYNC_IIS                          1

#define PCM_PHASE_BIT                           8

#define AUDIO_STANDARD_STREAM                   1
#define AUDIO_OUTPUT_STREAM                     2


#define SAMP_STREAM_FRAME_OUTPUT                0
#define SAMP_STREAM_CBUF_OUTPUT                 1

#define SAMPLE_SYNC_DEVICE_IDLE                 0
#define SAMPLE_SYNC_DEVICE_START                1

#define BT_AHB_BASE_ADR             0x1c0000L

#define SAMPLECLK                   (*(volatile unsigned long *)(BT_AHB_BASE_ADR + 0x7 *4))
#define SLOTCLK                     (*(volatile unsigned long *)(BT_AHB_BASE_ADR + 0x8 *4))
#define FINETIMECNT                 (*(volatile unsigned long *)(BT_AHB_BASE_ADR + 0x9 *4))

#define BT_SLOT_CLKN()              ({u32 slot_clk;SAMPLECLK = 1;while(SAMPLECLK);slot_clk = SLOTCLK;slot_clk;})
#define BT_FINETIME_CNT()           (FINETIMECNT)

struct audio_bt_position {
    u32 sample_counter;
    u32 pcm_position;
    u32 bt_time;
    u32 clkoffset;
    u16 bt_time_phase;
    s16 bitoff;
    u32 buf_num;
    u8  latch;
};

struct audio_output_position {
    u32 out_samples;            //Number of output sample points
    u32 bt_time;                //Bluetooth time
    u16 bt_time_phase;          //Bluetooth time phase
};

struct audio_input_position {
    u32 buf_num;            //Outputs the number of sample points in the current buffer of buf
    u32 bt_time;            //Bluetooth time
    u32 clkoffset;          //Deviation from host
    int bitoff;             //The phase of the deviation value from the host
    u16 bt_time_phase;      //Bluetooth time phase
    u32 pcm_position;       //Sample input position
};

struct resample_output_cbuf {
    s16 *(*write_alloc)(void *buffer, int *len);
    int (*write_update)(void *buffer, int len);
};

struct resample_output_frame {
    u8 free;
    void *addr;
    int len;
    void *remain_addr;
    int remain_len;
    int (*output)(void *buffer, void *data, int len);
};

struct sample_sync_device_ops {
    int (*data_len)(void *priv);            /*Device audio buffer data length*/
    int (*state_query)(void *priv);         /*Device output status query*/
};

struct audio_sample_output {
    u8 mode;                                /*Output mode*/
    void *priv;
    /*
    union {
        struct resample_output_cbuf cbuf;
        struct resample_output_frame frame;
    } u;
    */
    u8 free;                                /*Whether to release when closing*/
    void *addr;                             /*Output buffer address*/
    int len;                                /*Output buffer length*/
    void *remain_addr;                      /*Output remaining buffer address*/
    int remain_len;                         /*Output remaining buffer length*/
    struct sample_sync_device_ops device;   /*Output device management*/
};

/*************************************************************************
 *Audio variable sampling synchronization structure
 *
 *HISTORY:
 *2020/6/18 by LC.
 *=========================================================================*/
struct audio_sample_sync {
    u8 start;                   /*module start flag*/
    u8 bt_time_enable;          /*Bluetooth time setting start enable (to be deleted)*/
    u8 fixed_sample_rate;       /*Fixed output sample rate*/
    u8 channels;                /*Varying the number of sampled audio channels*/
    u8 quick_align;             /*Quickly adjust alignment*/
    u8 position_num;            /*Number of location information*/
    u8 block_start;             /*Blocking start (to be deleted)*/
    s8 index;                   /*location save id*/
    int quick_output_count;     /*Quickly adjust the number of sample points for variable sampling output*/
    int sample_rate;            /*Sampling rate*/
    int input_sample_rate;      /*Input sample rate*/
    u16 in_rate;                /*Saved variable sampling in sampling rate*/
    u16 out_rate;               /*Saved variable sampling out sampling rate*/
    u32 pcm_position;           /*Input position of changed sample*/
    u32 input_num;              /*Number of sample inputs (including unchanged samples)*/
    u32 sample_counter;         /*Variable sampling output counter*/
    u32 output_counter;         /*Output device sample counter*/
    u32 bt_clkn;                /*bluetooth clock*/
    s16 bt_clkn_phase;          /*Bluetooth clock phase*/
    struct audio_sample_output output;                          /*Variable sampling output management*/
    struct audio_bt_position *position;                         /*Bluetooth audio location information*/
    void *event_priv;                                           /*Event handling private data*/
    int (*event_handler)(void *priv, void *output, u8 event);   /*event handler*/
    struct audio_stream_entry entry;                            /*audio stream node*/
    struct audio_src_base_handle *src;                          /*Src module pointer*/
    void *irq_priv;                                             /*Interrupt response private data*/
    void (*irq_callback)(void *priv);                           /*Interrupt response callback*/
};

/*************************************************************************
 *Audio variable sampling synchronization is turned on
 *INPUT: stream_mode -data stream mode (temporarily meaningless)
 *OUTPUT: Non-NULL -open successfully, NULL -open failed.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
struct audio_sample_sync *audio_sample_sync_open(u8 stream_mode);

/*************************************************************************
 *Audio variable sampling synchronization initialization variable sampling information
 *INPUT: s -Synchronous variable sampling structure pointer
 *input_sample_rate -input sampling rate
 *sample_rate -output sampling rate (standard)
 *data_channels -Number of data stream channels
 *position_num -the number of position information
 *OUTPUT: 0 -initialization successful, non-0 -initialization failed.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_init_resample(struct audio_sample_sync *s,
                                    int input_sample_rate,
                                    int sample_rate,
                                    u8 data_channels,
                                    u8 position_num);

/*************************************************************************
 *Audio variable sampling synchronization module is closed
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
void audio_sample_sync_close(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization mode fifo output settings
 *INPUT: s -Synchronous variable sampling structure pointer
 *priv -fifo private data
 *fifo -fifo output structure
 *OUTPUT : None.
 *WARNINGS: To be developed and verified.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_set_fifo_output(struct audio_sample_sync *s,
                                      void *priv,
                                      struct resample_output_cbuf *fifo);

/*************************************************************************
 *Audio variable sampling synchronization associated output device
 *INPUT: s -Synchronous variable sampling structure pointer
 *priv -device private data
 *device -associated device operation function
 *OUTPUT: 0 -success, non-0 -failure.
 *WARNINGS: One of the necessary functions to set variable sampling synchronization.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_set_device(struct audio_sample_sync *s,
                                 void *priv,
                                 struct sample_sync_device_ops *device);

/*************************************************************************
 *Audio variable sampling synchronization associated output device
 *INPUT: s -Synchronous variable sampling structure pointer
 *priv -device private data
 *device -associated device operation function
 *OUTPUT: 0 -success, non-0 -failure.
 *WARNINGS: One of the necessary functions to set variable sampling synchronization.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
void audio_sample_sync_set_event_handler(struct audio_sample_sync *s,
        void *priv,
        int (*handler)(void *priv, void *ch, u8 event));

/*************************************************************************
 *Audio variable sampling synchronization interrupt response processing settings
 *INPUT: s -Synchronous variable sampling structure pointer
 *priv -interrupt response private data
 *handler -interrupt response operation function
 *OUTPUT : None.
 *WARNINGS: Used under the Audio stream structure, used for registration of non-node data stream wake-up classes.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
void audio_sample_sync_set_irq_handler(struct audio_sample_sync *s, void *priv, void (*handler)(void *));
#if 0
/*AUDIO sample point synchronization sets the output of the ordinary buffer*/
int audio_sample_sync_set_output_handler(struct audio_sample_sync *s,
        void *priv,
        int (*data_len)(void *priv);
        int (*output)(void *priv, void *data, int len));
#endif
/*************************************************************************
 *Audio variable sampling synchronized refresh data output
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: 0 -successful flashing, non-0 -unsuccessful flashing (not important).
 *WARNINGS: It is not recommended to use it under the audio stream node. Please inform the developer if you need it.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_flush_data(struct audio_sample_sync *s);

//int audio_sample_sync_start(struct audio_sample_sync *s);

/*************************************************************************
 *Audio sampling synchronization stops
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_stop(struct audio_sample_sync *s);

/*AUDIO sample point synchronization writing function, used to access the data process*/
//int audio_sample_sync_write(struct audio_sample_sync *s, void *buf, int len);

/*************************************************************************
 *Audio variable sampling synchronization sets Bluetooth start time
 *INPUT: s -Synchronous variable sampling structure pointer
 *bt_clkn -Bluetooth clock
 *phase -clock phase
 *OUTPUT : None.
 *WARNINGS: This function is set through the synchronization control module and is ultimately queried by the output device.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_set_bt_time(struct audio_sample_sync *s, u32 bt_clkn, int phase);

/*************************************************************************
 *Audio variable sampling synchronization determines the start based on Bluetooth time
 *INPUT: s -Synchronous variable sampling structure pointer
 *priv -callback private data
 *callback -callback function
 *OUTPUT : None.
 *WARNINGS: This function is called through the output device, not an externally available interface.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_start_by_sync_time(struct audio_sample_sync *s, void *priv, void (*callback)(void *));

/*************************************************************************
 *Audio variable sampling synchronization determines the start based on Bluetooth time
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: Distance from Bluetooth start time (us).
 *WARNINGS: This function is called through the output device, not an externally available interface.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_us_time_distance(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization Bluetooth start time enable and close
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_bt_time_disable(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronously updates output sample points
 *INPUT: s -Synchronous variable sampling structure pointer
 *points -number of sample points
 *OUTPUT : None.
 *WARNINGS: This interface is called by the output device to update the number of buffered samples.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_update_count(struct audio_sample_sync *s, int points);

/*AUDIO sample point synchronous query input position (a certain time and corresponding to a specific sample point position)*/
/*************************************************************************
 *Audio variable sampling synchronizes to obtain the current variable sampling input position (changed sampling)
 *INPUT: s -Synchronous variable sampling structure pointer
 *pos -input position structure pointer
 *OUTPUT: 0 -acquisition successful, non-0 -acquisition failure (currently there is no failure).
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_get_in_position(struct audio_sample_sync *s, struct audio_input_position *pos);

/*************************************************************************
 *Audio variable sampling synchronous query device output position
 *INPUT: s -Synchronous variable sampling structure pointer
 *pos -output position structure pointer
 *OUTPUT: 0 -acquisition successful, non-0 -acquisition failure (currently there is no failure).
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_get_out_position(struct audio_sample_sync *s, struct audio_output_position *pos);

/*************************************************************************
 *The remaining length of the audio variable sampling synchronization buffer
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: length.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_out_remain_len(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization output device sampling start
 *INPUT: s -Synchronous variable sampling structure pointer
 *samples -the number of starting buffer sample points
 *sample_rate -output sampling rate
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_output_begin(struct audio_sample_sync *s, int samples, int sample_rate);

/*************************************************************************
 *Audio variable sampling synchronous output sampling rate query
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: Sampling rate.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_output_rate(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization output device loses sample points
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT : None.
 *WARNINGS: The caller is used to notify variable sampling synchronization missing sample points.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_output_miss_data(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization position correction
 *INPUT: s -Synchronous variable sampling structure pointer
 *num -number of corrected sample points
 *OUTPUT : None.
 *WARNINGS: Do not use it arbitrarily depending on the specific location.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
void audio_sample_sync_position_correct(struct audio_sample_sync *s, int num);

/*************************************************************************
 *Audio variable sampling synchronization position adjustment and alignment
 *INPUT: s -Synchronous variable sampling structure pointer
 *in_rate -adjust stage input sampling rate
 *out_rate -Adjust stage output sampling rate
 *points -the number of sample points output in the adjustment stage
 *phase_diff -phase difference (not used temporarily)
 *OUTPUT : None.
 *WARNINGS: Do not use it arbitrarily depending on the specific location.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_align_control(struct audio_sample_sync *s, int in_rate, int out_rate, int points, s16 phase_diff);

/*************************************************************************
 *Audio variable sampling synchronization speed adjustment
 *INPUT: s -Synchronous variable sampling structure pointer
 *in_rate -adjust input sampling rate
 *out_rate -adjust the output sampling rate
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_rate_control(struct audio_sample_sync *s, int in_rate, int out_rate);

/*************************************************************************
 *Interrupt mode device updates interrupt consumption sample location
 *INPUT: s -Synchronous variable sampling structure pointer
 *irq_sample_num -number of interrupt samples
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_irq_update_sample_sync_position(struct audio_sample_sync *s, int irq_sample_num);


/*************************************************************************
 *Audio variable sampling synchronization Bluetooth target time distance acquisition (ms)
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: Distance time (ms).
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_time_distance(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization and associated device output status query
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: SAMPLE_SYNC_DEVICE_IDLE -output idle
 *SAMPLE_SYNC_DEVICE_START -output enabled
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_output_query(struct audio_sample_sync *s);

/*************************************************************************
 *Whether audio sampling synchronization is working
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT : 1 -yes, 0 -no
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
int audio_sample_sync_is_working(struct audio_sample_sync *s);

/*************************************************************************
 *Audio variable sampling synchronization input whole point number
 *INPUT: s -Synchronous variable sampling structure pointer
 *OUTPUT: Number of sample points.
 *WARNINGS: None.
 *HISTORY : 2020/6/18 by LC.
 *=========================================================================*/
u32 audio_sample_sync_input_pcm_num(struct audio_sample_sync *s);
#endif
