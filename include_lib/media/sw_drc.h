#ifndef __SW_DRC_H
#define __SW_DRC_H

#include "generic/typedef.h"
#include "generic/list.h"
#include "os/os_api.h"
#include "drc_api.h"


//crossover:
typedef struct _CrossOverParam_TOOL_SET {
    int way_num;        //Number of stages
    int N;				//Order
    int low_freq;	    //Low and mid crossover points
    int high_freq;      //High school crossover point
} CrossOverParam_TOOL_SET;


struct threshold_group {
    float in_threshold;
    float out_threshold;
};

struct wdrc_struct {
    u16 attacktime;   //Start time
    u16 releasetime;  //release time
    struct threshold_group threshold[6];
    float inputgain;	   //wdrc inputs the db number to amplify or reduce the data (positive number amplifies, negative number reduces), for example, 2 means the overall increase is 2dB
    float outputgain;	   //Wdrc outputs the db number to enlarge or reduce the data (positive numbers enlarge, negative numbers reduce)
    u8 threshold_num;
    u8 rms_time;
    u8 algorithm;//0:PEAK  1:RMS
    u8 mode;//0:PERPOINT  1:TWOPOINT
    u16 holdtime; //Reserve a spot
    u8 reverved[2];//Reserve a spot
};

//Dynamic Range Control DRC:
typedef struct _wdrc_struct_TOOL_SET {
    int is_bypass;          // 1-> byass 0 -> no bypass
    struct wdrc_struct parm;
} wdrc_struct_TOOL_SET;



/* //On-ear wdrc processing, distinguishing left and right channels */
// #define L_wdrc 0x10
// #define LL_wdrc 0x20
// #define R_wdrc 0x40
/* #define RR_wdrc 0x80 */

struct drc_ch {
    CrossOverParam_TOOL_SET crossover;
    union {
        struct wdrc_struct      wdrc[4];//[0]low [1]mid [2]high [3] After multiple bands, do the full band again
    } _p;
};


struct sw_drc {
    void *work_buf[4];    //Drc internal driver handle
    void *crossoverBuf;   //divider handle
    int *run_tmp[3];      //Multiband limiter or compressor, run buf
    int run_tmp_len;      //Multiband limiter or compressor, running buf length
    u8 nband;             //max<=3, 1: full band 2: two sections 3: three sections
    u8 channel;           //Number of channels
    u8 run32bit;          //drc processes whether the input and output data bit width is 32bit 1:32bit 0:16bit
    struct audio_eq *crossover[3];//Multiband divider eq handle
    u32 sample_rate;      //Sampling rate
    u8 nsection;          //Frequency divider eq segment number
    u8 other_band_en;     //After multi-band limiter, do you need to make a full-band limiter again? 1: Required, 0: Not required
    u8 bypass[4];
};
extern void *get_low_sosmatrix();
extern void *get_high_sosmatrix();
extern void *get_band_sosmatrix();
extern int get_crossover_nsection();


void *audio_sw_drc_open(void *crossover, void *wdrc, u32 sample_rate, u8 channel, u8 run32bit, u8 other_band_en);
extern void audio_sw_drc_close(void *hdl);
int audio_sw_drc_update(void *hdl, void *crossover, void *wdrc, u32 sample_rate, u8 channel);
extern int audio_sw_drc_run(void *hdl, s16 *in_buf, s16 *out_buf, int npoint_per_channel);
void sw_drc_set_bypass(struct sw_drc *drc, u8 tar, u8 bypass);

void audio_hw_crossover_open(struct sw_drc *drc, int (*L_coeff)[3], u8 nsection);
void audio_hw_crossover_close(struct sw_drc *drc);
void audio_hw_crossover_run(struct sw_drc *drc, s16 *data, int len);
void audio_hw_crossover_update(struct sw_drc *drc, int (*L_coeff)[3], u8 nsection);

void  band_merging_32bit(int *in0, int *in1, int *in2, s32 *out_buf_tmp, int points, u8 nband);
void  band_merging_16bit(short *in0, short *in1, short *in2, short *out_buf_tmp, int points, u8 nband);
#endif
