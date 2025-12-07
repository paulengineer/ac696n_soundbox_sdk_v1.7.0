#ifndef __FM_INSIDE_API_H_
#define __FM_INSIDE_API_H_
#include "typedef.h"

enum {
    SET_FM_INSIDE_SCAN_ARG1,
    SET_FM_INSIDE_SCAN_ARG2,
    SET_FM_INSIDE_PRINTF,
    SET_FM_INSIDE_SYS_CLK,
    SET_FM_INSIDE_AGC_PARAM,
    SET_FM_INSIDE_COUNTRY_PARAM,
};
void fm_inside_io_ctrl(int ctrl, ...);

void fm_inside_default_config(void);//Default configuration parameters
void fm_inside_mem_init(void);
void fm_inside_on(void);//Built-in radio initialization
void fm_inside_off(void);//Turn off built-in radio
u8 fm_inside_freq_set(u32 freq);//Set the frequency point 87.5M and fill in 87500
void fm_inside_int_set(u8 mute);//interrupt switch
u16 fm_inside_id_read(void);//Get the ID of the built-in radio
s8 fm_inside_rssi_read(void); //Get the power of the radio station -96 ~ 0 dB
u8 fm_inside_st_read(void);//Get the radio channel 1: stereo; 0: mono;
s8 fm_inside_cnr_read(void);//Get the carrier-to-noise ratio dB of the current frequency point
void fm_inside_set_stereo(u8 set);  //set[0,128], 0 mono, 128 stereo. 0~128 corresponds to 0~30dB separation
void fm_inside_set_abw(u8 set);  //audio bandwidth set //set[0,127] <=>2k~16k
void fm_inside_deempasis_set(u8 set);// set[0/1], 0:50us, 1:75us
void fm_inside_agc_set(u8 lpf_gain, u8 lna_atten, u8 lna_en); //Configure fm internal gain
#endif

