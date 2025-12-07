#ifndef _COMMPROC_H_
#define _COMMPROC_H_

#include "generic/typedef.h"

//aec_cfg:
typedef struct __AEC_CONFIG {
    u8 mic_again;			//Dac gain,default:3(0~14)
    u8 dac_again;			//Mic gain,default:22(0~31)
    u8 aec_mode;        	//AEC mode, default:advance(diable(0), reduce(1), advance(2))
    u8 ul_eq_en;        	//Uplink EQ enable, default:enable(disable(0), enable(1))
    /*AGC*/
    float ndt_fade_in;  	//Single-ended speech fade-in step default: 1.3f (0.1 ~ 5 dB)
    float ndt_fade_out;  	//Single-ended speech fade-out step default: 0.7f (0.1 ~ 5 dB)
    float dt_fade_in;  		//Dual-ended speech fade-in step default: 1.3f (0.1 ~ 5 dB)
    float dt_fade_out;  	//Double-ended talk fade-out step default: 0.7f (0.1 ~ 5 dB)
    float ndt_max_gain;   	//Single-ended speech amplification upper limit, default: 12.f (0 ~ 24 dB)
    float ndt_min_gain;   	//Single-ended speech amplification lower limit, default: 0.f (-20 ~ 24 dB)
    float ndt_speech_thr;   //Single-ended speech amplification threshold, default: -50.f (-70 ~ -40 dB)
    float dt_max_gain;   	//Upper limit of double-ended speech amplification, default: 12.f (0 ~ 24 dB)
    float dt_min_gain;   	//Lower limit of double-ended speech amplification, default: 0.f (-20 ~ 24 dB)
    float dt_speech_thr;    //Double-ended speech amplification threshold, default: -40.f (-70 ~ -40 dB)
    float echo_present_thr; //Single-ended and double-ended speech threshold, default:-70.f (-70 ~ -40 dB)
    /*AEC*/
    float aec_dt_aggress;   //Original sound echo tracking level, default: 1.0f(1 ~ 5)
    float aec_refengthr;    //Enter the echo cancellation reference value, default: -70.0f(-90 ~ -60 dB)
    /*ES*/
    float es_aggress_factor;//Dynamic suppression of the echo preamp, the smaller, the stronger, default: -3.0f (-1 ~ -5)
    float es_min_suppress;	//Echo post-stage static suppression, the bigger the stronger, default: 4.f (0 ~ 10)
    /*ANS*/
    float ans_aggress;    	//Noise front-end dynamic suppression, the bigger the stronger, default: 1.25f (1 ~ 2)
    float ans_suppress;    	//Noise post-stage static suppression, the smaller the stronger, default: 0.04f (0 ~ 1)
} _GNU_PACKED_ AEC_CONFIG;

struct aec_s_attr {
    u8 agc_en: 1;
    u8 ul_eq_en: 1;
    u8 wideband: 1;
    u8 toggle: 1;
    u8 wn_en: 1;
    u8 dly_est : 1;
    u8 reserved: 2;

    u8 dst_delay;/*Delay estimate target delay*/
    u8 EnableBit;
    u8 packet_dump;
    u8 SimplexTail;
    float AGC_NDT_fade_in_step; 	//in dB
    float AGC_NDT_fade_out_step; 	//in dB
    float AGC_NDT_max_gain;     	//in dB
    float AGC_NDT_min_gain;     	//in dB
    float AGC_NDT_speech_thr;   	//in dB
    float AGC_DT_fade_in_step;  	//in dB
    float AGC_DT_fade_out_step; 	//in dB
    float AGC_DT_max_gain;      	//in dB
    float AGC_DT_min_gain;      	//in dB
    float AGC_DT_speech_thr;    	//in dB
    float AGC_echo_present_thr; 	//In dB
    int AGC_echo_look_ahead;    	//in ms
    int AGC_echo_hold;          	// in ms
    u16 hw_delay_offset;/*dac hardware delay offset*/
    u16 wn_gain;/*white_noise gain*/
    int SimplexThr;
    float ES_AggressFactor;
    float ES_MinSuppress;
    float ES_Unconverge_OverDrive;
    float ANS_AggressFactor;
    float ANS_MinSuppress;
    float ANS_NoiseLevel;
    int (*aec_probe)(s16 *dat, u16 len);
    int (*aec_post)(s16 *dat, u16 len);
    int (*output_handle)(s16 *dat, u16 len);
    u8 output_way;    // 0:dac  1:fm
    u8 ANS_mode;
    u8 fm_tx_start;
    u8 aec_tail_length;/*Aec complexity level: 2~10, default: 5*/

    float AEC_RefEngThr;
    float AEC_DT_AggressiveFactor;

    /*Extended-Parameters*/
    u16 ref_sr;
};

/*Duplex call interface*/
s32 aec_init(struct aec_s_attr *attr);
s32 aec_exit();
u32 aec_output_read(s16 *buf, u16 npoint);
s32 aec_fill_in_data(void *dat, u16 len);
s32 aec_fill_ref_data(void *dat, u16 len);
void aec_toggle(u8 toggle);

/*Simplex call interface*/
s32 aec_spx_init(struct aec_s_attr *attr);
s32 aec_spx_exit();
u32 aec_spx_output_read(s16 *buf, u16 npoint);
s32 aec_spx_fill_in_data(void *dat, u16 len);
s32 aec_spx_fill_ref_data(void *dat, u16 len);
void aec_spx_toggle(u8 toggle);

int sms_init(struct aec_s_attr *attr);
int sms_exit();
int sms_fill_in_data(u8 *dat, u16 len);
int sms_fill_ref_data(u8 *dat, u16 len);
void sms_toggle(u8 toggle);

#endif
