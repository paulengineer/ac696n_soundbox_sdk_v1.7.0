#ifndef _AUDIO_LINEIN_H_
#define _AUDIO_LINEIN_H_

#include "generic/typedef.h"
#include "asm/audio_adc.h"

/*
 *ch: Enable the corresponding input channel (control input)
 *amux_en: Whether to pass the linein input directly to the dac (control output)
 */
int audio_linein0_open(u8 ch, u8 amux_en);
int audio_linein0_close(u8 ch, u8 amux_en);
int audio_linein1_open(u8 ch, u8 amux_en);
int audio_linein1_close(u8 ch, u8 amux_en);
int audio_linein2_open(u8 ch, u8 amux_en);
int audio_linein2_close(u8 ch, u8 amux_en);
int audio_linein_via_dac_open(u8 ch, u8 amux_en);
int audio_linein_via_dac_close(u8 ch, u8 amux_en);

/*
 *linein mute control
 */
void audio_linein_mute(u8 mute);

/*
 *linein input stage gain control, only two levels: 0 or 1
 *0:Normal gain
 *1:GainX2
 */
void audio_linein_gain(u8 gain);

void audio_linein_bias(u8 ch, u8 en);
void audio_linein_amux_bias(u8 amux_bias);

/*
 *When using linein mono analog input, if the dac has two channels, you want
 *There is sound coming out of both channels, and the amux channels need to be merged, that is:
 *call:audio_linein_ch_combine(1,1);
 */
void audio_linein_ch_combine(u8 LR_2_L, u8 LR_2_R);

#endif
