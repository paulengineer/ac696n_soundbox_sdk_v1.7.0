#ifndef HOWLING_API_H
#define HOWLING_API_H

#include "media/howling_pitchshifter_api.h"
// #include "shiftPhase_api.h"
#include "pemafrow_api.h"
#include "media/audio_stream.h"
typedef struct s_howling_para {
    float notch_Q;//Notch Q value
    float notch_gain;//Notch filter gain value
    int fade_time; //fade time
    float threshold;  //Initialization threshold
    // int depth; //notch depth
    // int bandwidth;//notch filter bandwidth
    int sample_rate;
    int channel;
    // float mode;//Whether the notch filter downsamples
} HOWLING_PARM_SET;

//Howling suppression NotchHowling:
typedef struct _NotchHowlingParam {
    float Q;    	//Q value
    float gain;		//Gain
    int fade_n;		//Start release time
    float threshold;
} NotchHowlingParam;



typedef struct _HOWLING_API_STRUCT_ {
    HOWLING_PARM_SET 	parm;  //Notch parameters
    void				*ptr;    //Arithmetic buf pointer
    HOWLING_PITCHSHIFT_PARM 	parm_2;  //Frequency shift parameters
    HOWLING_PITCHSHIFT_FUNC_API *func_api;           //frequency shift function pointer
    struct audio_stream_entry entry;	// Audio streaming port
    s16 *pre_buf;
    u32 sample_rate;
    u8 run_en;
    u8 mode;
    u8 update;
} HOWLING_API_STRUCT;

// int get_howling_buf(void);
// void howling_init(void *workbuf, int threshold, int depth, int bandwidth, int attackTime, int releaseTime, int Noise_threshold, int low_th_gain, int sampleRate, int channel);
// int howling_run(void *workbuf, short *in, short *out, int len);
int get_howling_buf(int sampleRate);
// void howling_init(void *workbuf, int fade_n,float notch_gain,float notch_Q, int mode,  int sampleRate);
// void howling_init(void *workbuf, int fade_time, float notch_gain, float notch_Q,  int sampleRate);
void howling_init(void *workbuf, int fade_time, float notch_gain, float notch_Q, float threshold, int sampleRate);
// void howling_run(void *workbuf, short *in, short *out, int len);
int howling_run(void *workbuf, short *in, short *out, int len);

#endif
