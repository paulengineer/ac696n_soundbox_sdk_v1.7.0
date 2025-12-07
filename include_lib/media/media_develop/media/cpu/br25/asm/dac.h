#ifndef __CPU_DAC_H__
#define __CPU_DAC_H__


#include "generic/typedef.h"
#include "generic/atomic.h"
#include "os/os_api.h"
#include "media/audio_stream.h"
#include "media/audio_cfifo.h"


#define DAC_44_1KHZ            0
#define DAC_48KHZ              1
#define DAC_32KHZ              2
#define DAC_22_05KHZ           3
#define DAC_24KHZ              4
#define DAC_16KHZ              5
#define DAC_11_025KHZ          6
#define DAC_12KHZ              7
#define DAC_8KHZ               8

#define DAC_ISEL_FULL_PWR			4
#define DAC_ISEL_HALF_PWR			2
#define DAC_ISEL_THREE_PWR			1

#define DACVDD_LDO_2_40V        0
#define DACVDD_LDO_2_50V        1
#define DACVDD_LDO_2_60V        2
#define DACVDD_LDO_2_70V        3
#define DACVDD_LDO_2_80V        4
#define DACVDD_LDO_2_90V        5
#define DACVDD_LDO_3_00V        6
#define DACVDD_LDO_3_10V        7

#define DAC_OUTPUT_MONO_L                  0    //left channel
#define DAC_OUTPUT_MONO_R                  1    //right channel
#define DAC_OUTPUT_LR                      2    //stereo
#define DAC_OUTPUT_MONO_LR_DIFF            3    //Mono differential output

#define DAC_OUTPUT_DUAL_LR_DIFF            6    //two-channel differential
#define DAC_OUTPUT_FRONT_LR_REAR_L         7    //Three-channel single-ended output: front L+front R+rear L (vcmo common terminal cannot be set)
#define DAC_OUTPUT_FRONT_LR_REAR_R         8    //Three-channel single-ended output: front L+front R+rear R (vcmo common port can be set)
#define DAC_OUTPUT_FRONT_LR_REAR_LR        9    //Four-channel single-ended output

#define AUDIO_DAC_SYNC_IDLE             0
#define AUDIO_DAC_SYNC_PROBE            1
#define AUDIO_DAC_SYNC_START            2
#define AUDIO_DAC_SYNC_NO_DATA          3
#define AUDIO_DAC_SYNC_ALIGN_COMPLETE   4

#define DAC_DSM_DEFAULT                 0
#define DAC_DSM_6MHz                    1
#define DAC_DSM_12MHz                   2

#define FADE_OUT_IN           1
#define PCM_PHASE_BIT         8

#define DA_LEFT             0
#define DA_RIGHT            1
#define DA_ALL_CH           2
#define DA_SOUND_NORMAL                 0x0
#define DA_SOUND_RESET                  0x1
#define DA_SOUND_WAIT_RESUME            0x2

#define AUDIO_DAC_MULTI_CHANNEL_ENABLE  1

enum {
    DAC_EVENT_START,
    DAC_EVENT_SAMPLE_BEGIN,
    DAC_EVENT_SAMPLE_STOP,
    DAC_EVENT_SAMPLE_MISS_DATA,
    DAC_EVENT_CLOSE,
};

struct dac_platform_data {
    void (*analog_open_cb)(struct audio_dac_hdl *);
    void (*analog_close_cb)(struct audio_dac_hdl *);
    u32 output : 4;             //Dac output mode
    u32 ldo_volt : 4;           //Dacvdd ldo voltage file selection
    u32 ldo_isel : 4;           //LDO bias current selection gear, 0:5u, 1:10u, 2:15u, 3:20u, 4:25u, 5:30u, 6:35u, 7:40u
    u32 lpf_isel : 4;           //LPF bias current selection, 0:none, 1:0.3125u, 2:0.625u, 3:0.9375, 4:1.25u, 5:1.5625, 6:1.875u, 7:2.1875u, 8:2.5u, 9:2.8125u, 10:3.125u, 11:3.4375u, 12:3.75u, 13:4.0625u, 14:4.375u, 15:4.6875u
    u32 ldo_fb_isel : 2;        //LDO load current selection, 0:15u, 1:48u, 2:81u, 3:114u
    u32 vcmo_en : 1;            //Vcmo direct push enable
    u32 keep_vcmo : 1;
    u32 dither_type : 1;        //0:
    u32 dsm_clk : 1;            //0:dsm 6M dither 187.5KHz    1:dsm 12M dither 375KHz
    u32 vcm_risetime : 1;       //Vcm power on speed selection
    u32 zero_cross_detect : 1;  //Analog Gain Zero Crossing Detection Configuration
    u32 vdd_setting_enable : 1; //Set the enable of dacvdd voltage through the interface
};


struct analog_module {
    /*Simulation related variables*/
    u8 inited;
    u8 vdd_volt;
    u16 dac_test_volt;
};
struct audio_dac_trim {
    s16 left;
    s16 right;
    s16 rear_left;
    s16 rear_right;
};


struct audio_dac_hdl {
    struct analog_module analog;
    // const
    struct dac_platform_data *pd;   /*DAC board level configuration*/
    OS_SEM sem;
    struct audio_dac_trim trim;     /*DAC trim value*/
    volatile u8 mute;
    volatile u8 state;              /*Dac operating status*/
    u8 gain_l;
    u8 gain_r;
    u8 vol_l;
    u8 vol_r;

    u8 channel;                     /*Number of Dac channels*/
    u8 protect_time_dis;			/*Turn off dac delay protection*/
    u16 max_d_volume;               /*Dac digital maximum volume*/
    u16 d_volume[2];                /*Dac digital volume*/
    u32 sample_rate;                /*Dac sampling rate*/
    u16 start_ms;                   /*Start delay (reserved to be deleted)*/
    u16 delay_ms;                   /*Maximum delay (reserved to be deleted)*/
    u16 start_points;               /*Number of starting sample points (reserved to be deleted*/
    u16 delay_points;               /*Maximum number of delayed samples (reserved to be deleted)*/
    u16 unread_samples;             /*Number of unread samples*/

    u16 irq_points;                 /*Number of Dac common interrupt sample points*/

    s16 *output_buf;                /*Dac buffer address*/
    u16 output_buf_len;             /*Dac buffer length*/
    u8 protect_fadein;              /*Delay protection fade in*/
    u16 irq_timeout;                /*Timeouts for non-module hardware*/
    s16 read_offset;                /*Dac read set offset*/
    u16 protect_pns;                /*Dac delay protection minimum sample point*/
    s16 fade_vol;                   /*Fade volume*/
    //struct audio_stream_entry entry;
    struct audio_cfifo fifo;        /*DAC cfifo structure management*/
    struct list_head ch_head;       /*DAC sub-device header*/
    OS_MUTEX ch_mutex;              /*DAC subdevice lock*/
};

struct audio_dac_channel_attr {
    u8  write_mode;         /*Dac writing mode*/
    u16 delay_time;         /*Dac channel delay*/
    u16 protect_time;       /*Dac delay protection time*/
    u16 start_delay;        /*Dac start delay time (ms)*/
};

struct audio_dac_channel {
    u8  state;              /*Dac status*/
    u8  pause;
    u8  samp_sync_step;     /*Data flow driven sampling synchronization step*/
    u8  wait_resume;        /*Data flow activation wait setting*/
    struct audio_dac_channel_attr attr;     /*Dac channel properties*/
    struct audio_sample_sync *samp_sync;    /*Sample synchronization handle*/
    struct audio_dac_hdl *dac;              /*Dac device*/
    struct audio_cfifo_channel fifo;        /*DAC cfifo channel management*/
    struct list_head ch_entry;              /*Dac device entry*/
    struct audio_stream_entry entry;        /*Dac data flow node*/
};

/*************************************************************************
 *Create a new DAC
 *INPUT: dac -DAC device handle, ch -new DAC channel
 *OUTPUT: 0 -creation successful, non-0 -creation failed.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_new_channel(struct audio_dac_hdl *dac, struct audio_dac_channel *ch);

/*************************************************************************
 *Release a DAC
 *INPUT: ch -DAC channel
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
void audio_dac_free_channel(struct audio_dac_channel *ch);

/*************************************************************************
 *Get the attribute configuration of DAC
 *INPUT: ch -DAC channel, attr -DAC channel attribute
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: used for initial configuration before setting properties.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_channel_get_attr(struct audio_dac_channel *ch, struct audio_dac_channel_attr *attr);

/*************************************************************************
 *Set the property configuration of DAC
 *INPUT: ch -DAC channel, attr -DAC channel attribute
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_channel_set_attr(struct audio_dac_channel *ch, struct audio_dac_channel_attr *attr);

/*************************************************************************
 *Pause the data stream output of DAC
 *INPUT: ch -DAC channel, pause -pause/non-pause
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: None.
 *HISTORY: 2020/12/28 by Zhuodengliang.
 *=========================================================================*/
int audio_dac_channel_set_pause(struct audio_dac_channel *ch, u8 pause);

/*************************************************************************
 *DAC playback synchronization enable
 *INPUT: ch -DAC channel, samp_sync -sampling synchronization handle
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_channel_sync_enable(struct audio_dac_channel *ch, struct audio_sample_sync *samp_sync);

/*************************************************************************
 *DAC playback synchronization enable is turned off
 *INPUT: ch -DAC channel, samp_sync -sampling synchronization handle
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_channel_sync_disable(struct audio_dac_channel *ch, struct audio_sample_sync *samp_sync);

/*************************************************************************
 *DAC driver module initialization
 *INPUT: dac -DAC device handle, pd -DAC configuration data
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: 1. Initialization must be done before using the DAC device; 2. Only initialize once and cannot be repeated.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_init(struct audio_dac_hdl *dac, const struct dac_platform_data *pd);

/*************************************************************************
 *DAC capacitor saving DTB setting
 *INPUT: dac -DAC device handle, dacr32 -DTB value
 *OUTPUT : None.
 *WARNINGS: No need to understand, set by Capacitor Saving developers.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
void audio_dac_set_capless_DTB(struct audio_dac_hdl *dac, s16 dacr32);

/*************************************************************************
 *DAC module output bias voltage calibration
 *INPUT: dac -DAC device handle, dac_trim -DAC trim calibration value parameter,
 *fast_trim -acceleration mode, some chips do not support acceleration, and its use is not recommended.
 *Please consult the developer for details.
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: 1. If not necessary, trim is called when powering on for the first time/or when the saved value is lost;
 *2. This function has time overhead, and the trim value should be retained in the storage unit for reuse to avoid power-on trim.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_do_trim(struct audio_dac_hdl *dac, struct audio_dac_trim *dac_trim, u8 fast_trim);

/*************************************************************************
 *DAC module trim value setting
 *INPUT: dac -DAC device handle, dac_trim -DAC trim calibration value parameter
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: used to set to the DAC module after trim or after reading the stored value, and cannot be configured at will.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_set_trim_value(struct audio_dac_hdl *dac, struct audio_dac_trim *dac_trim);

int audio_dac_set_delay_time(struct audio_dac_hdl *dac, int start_ms, int max_ms);

/*************************************************************************
 *DAC interrupt processing function
 *INPUT: dac -DAC device handle
 *OUTPUT : None.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
void audio_dac_irq_handler(struct audio_dac_hdl *dac);

/*************************************************************************
 *DAC buffer memory settings
 *INPUT: dac -DAC device handle, buf -buffer address, len -buffer length (byte)
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: The interface is designed for DAC initialization configuration and is not recommended for use anywhere.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_set_buff(struct audio_dac_hdl *dac, s16 *buf, int len);

int audio_dac_write(struct audio_dac_channel *ch, void *buf, int len);

s16 *audio_dac_get_write_ptr(struct audio_dac_hdl *dac, int *len);

int audio_dac_update_write_ptr(struct audio_dac_hdl *dac, int len);

/*************************************************************************
 *DAC driver module initialization
 *INPUT: dac -DAC device handle, pd -DAC configuration data
 *OUTPUT: 0 -success, non-0 -error.
 *WARNINGS: 1. Initialization must be done before using the DAC device; 2. Only initialize once and cannot be repeated.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_set_sample_rate(struct audio_dac_hdl *dac, int sample_rate);

int audio_dac_get_sample_rate(struct audio_dac_hdl *dac);

int audio_dac_get_channel(struct audio_dac_hdl *dac);

int audio_dac_set_channel(struct audio_dac_hdl *dac, u8 channel);

int audio_dac_get_pd_output(struct audio_dac_hdl *dac);

int audio_dac_set_pd_output(struct audio_dac_hdl *dac, u8 output);

int audio_dac_set_digital_vol(struct audio_dac_hdl *dac, u16 vol);

int audio_dac_set_analog_vol(struct audio_dac_hdl *dac, u16 vol);
int audio_dac_mix_ch_get_datasize(struct audio_dac_hdl *dac);
int audio_dac_start(struct audio_dac_hdl *dac);


int audio_dac_channel_stop(struct audio_dac_channel *ch);

int audio_dac_stop(struct audio_dac_hdl *dac);

int audio_dac_idle(struct audio_dac_hdl *dac);

void audio_dac_mute(struct audio_dac_hdl *hdl, u8 mute);

int audio_dac_open(struct audio_dac_hdl *dac);

int audio_dac_close(struct audio_dac_hdl *dac);

int audio_dac_mute_left(struct audio_dac_hdl *dac);

int audio_dac_mute_right(struct audio_dac_hdl *dac);

int audio_dac_set_volume(struct audio_dac_hdl *dac, u8 gain_l, u8 gain_r);

int audio_dac_set_L_digital_vol(struct audio_dac_hdl *dac, u16 vol);

int audio_dac_set_R_digital_vol(struct audio_dac_hdl *dac, u16 vol);

void audio_dac_set_fade_handler(struct audio_dac_hdl *dac, void *priv, void (*fade_handler)(u8, u8, u8, u8));

int audio_dac_power_off(struct audio_dac_hdl *dac);

/*************************************************************************
 *DAC sample rate matching
 *INPUT: dac -DAC device handle, sample_rate -sampling rate
 *OUTPUT: true -matched, false -not matched.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
bool audio_dac_sample_rate_match(struct audio_dac_hdl *dac, u32 sample_rate);

/*************************************************************************
 *DAC sampling rate selection
 *INPUT: dac -DAC device handle, sample_rate -expected sampling rate,
 *hign -if the DAC does not support the expected sample rate select a step closer to the expected sample rate
 *OUTPUT: The final selected sampling rate.
 *WARNINGS: None.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_sample_rate_select(struct audio_dac_hdl *dac, u32 sample_rate, u8 high);

int audio_dac_sound_reset(struct audio_dac_hdl *dac, u32 msecs);

u8 audio_dac_is_working(struct audio_dac_hdl *dac);

void audio_dac_set_irq_time(struct audio_dac_hdl *dac, int time_ms);

int audio_dac_data_time(struct audio_dac_hdl *dac);

int audio_dac_get_status(struct audio_dac_hdl *dac);

int audio_dac_get_max_channel(void);

int audio_dac_ch_analog_gain_set(struct audio_dac_hdl *dac, u8 ch, u8 again);

int audio_dac_ch_analog_gain_get(struct audio_dac_hdl *dac, u8 ch);

int audio_dac_ch_digital_gain_set(struct audio_dac_hdl *dac, u8 ch, u32 dgain);

int audio_dac_ch_digital_gain_get(struct audio_dac_hdl *dac, u8 ch);

void audio_dac_ch_mute(struct audio_dac_hdl *dac, u8 ch, u8 mute);

void audio_dac_zero_detect_onoff(struct audio_dac_hdl *dac, u8 onoff);

int audio_dac_set_RL_digital_vol(struct audio_dac_hdl *dac, u16 vol);
int audio_dac_set_RR_digital_vol(struct audio_dac_hdl *dac, u16 vol);

/*************************************************************************;
 *DAC sampling rate selection
 *
 *INPUT: dac -DAC device handle, volt -DACVDD voltage value (macro definition)
 *
 *OUTPUT : None.
 *
 *WARNINGS: controlled according to the vdd_setting_enable variable of struct dac_platform_data,
 *If this switch is 0, the function cannot actually set the voltage to the dac power supply.
 *
 *HISTORY: 2021/2/18 by Lichao.
 *=========================================================================*/
void audio_dac_set_vdd_volt(struct audio_dac_hdl *dac, u8 volt);

/*************************************************************************
 *DAC module power off
 *INPUT : None.
 *OUTPUT : None.
 *WARNINGS: If the DAC power is turned off, low power consumption or other applications should no longer set the DAC power, etc.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
void dac_power_off(void);

/*Turn off audio related module enablement*/
void audio_disable_all(void);

/*******************************************************************
 *Audio DACVDD power-on interface
 *params: struct audio_dac_hdl structure pointer
 *
 *return: None
 *
 *warnings: only used for Audio initialization and power-on, cannot be used anywhere
 *
 *example: audio_dac_vdd_power_on(&dac_hdl);
 *=================================================================*/
void audio_dac_vdd_power_on(struct audio_dac_hdl *dac);
/*******************************************************************
 *Audio DACVDD power-off interface
 *params: struct audio_dac_hdl structure pointer
 *
 *return: None
 *
 *warnings: Only used for Audio DACVDD power off, cannot be used in any position
 *
 *example: audio_dac_vdd_power_off(&dac_hdl);
 *=================================================================*/
void audio_dac_vdd_power_off(struct audio_dac_hdl *dac);

int audio_dac_fifo_set_read(struct audio_dac_hdl *dac, int offset);

/*************************************************************************
 *INPUT: dac -DAC device handle, data -address, len -length,
 *channel -channel (DA_LEFT/DA_RIGHT/DA_ALL_CH).
 *OUTPUT: Read length.
 *WARNINGS: DAC is not turned on and no data can be read.
 *HISTORY : 2020/12/28 by Lichao.
 *=========================================================================*/
int audio_dac_fifo_read(struct audio_dac_hdl *dac, void *data, int len, u8 channel);

/*
*********************************************************************
*Audio Dac Reset Buf
*Description: Reset dacbuf
*Arguments: *dac dac handle
**buf cache address
**len cache length
**protect_time_en DAC delay protection enable
*Return: None.
*Note(s): This function will stop the dac first, so it is recommended to call it when the dac is not in use or muted.
*********************************************************************
*/
void audio_dac_reset_buf(struct audio_dac_hdl *dac, s16 *buf, int len, u8 protect_time_en);

#endif

