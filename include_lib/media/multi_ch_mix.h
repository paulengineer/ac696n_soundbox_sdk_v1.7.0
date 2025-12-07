#ifndef _MULTI_CH_MIX_H
#define _MULTI_CH_MIX_H

typedef struct _MixParam {
    void *data;        //data per channel
    float gain;        //Gain
} MixParam;

void Mix16to16(MixParam *mix1, MixParam *mix2, MixParam *mix3, short *out, int channel, int way_num, int per_channel_npoint);
//Function: input data 16bit mix, output data 16bit
//way_num is 2 or 3 way_num = 2 takes the data of mix1 mix2, mix3 is invalid
//out data output with 16bit saturation
//per_channel_npoint Number of samples per channel

void Mix32to32(MixParam *mix1, MixParam *mix2, MixParam *mix3, int *out, int channel, int way_num, int per_channel_npoint);
//Function: Input data 32bit mix, output data 32bit
//way_num is 2 or 3 way_num = 2 takes the data of mix1 mix2, mix3 is invalid
//out data output without 16bit saturation
//per_channel_npoint Number of samples per channel

void Mix32to16(MixParam *mix1, MixParam *mix2, MixParam *mix3, short *out, int channel, int way_num, int per_channel_npoint);
//Function: Input data 32bit mix, output data 16bit
//way_num is 2 or 3 way_num = 2 takes the data of mix1 mix2, mix3 is invalid
//out data output with 16bit saturation
//per_channel_npoint Number of samples per channel

void Mix16to32(MixParam *mix1, MixParam *mix2, MixParam *mix3, int *out, int channel, int way_num, int per_channel_npoint);
//Function: Input data 16bit mix, output data 32bit
//way_num is 2 or 3 way_num = 2 takes the data of mix1 mix2, mix3 is invalid
//out data output without 16bit saturation
//per_channel_npoint Number of samples per channel

#endif
