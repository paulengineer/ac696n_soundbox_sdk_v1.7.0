#include "effect_reg.h"
#include "app_config.h"
#include "audio_enc.h"
/**********************Reverb function optional*************************************/
#if (TCFG_MIC_EFFECT_ENABLE)


#ifdef CONFIG_BOARD_AC696X_MEGAPHONE//The amplifier version has notch and howling suppression turned on by default.

#define MIC_EFFECT_CONFIG 	  	  0	\
								| BIT(MIC_EFFECT_CONFIG_EQ0) \
								| BIT(MIC_EFFECT_CONFIG_NOISEGATE) \
								| BIT(MIC_EFFECT_CONFIG_HOWLING) \
								| BIT(MIC_EFFECT_CONFIG_HOWLING_TRAP) \
/* | BIT(MIC_EFFECT_CONFIG_ENERGY_DETECT) \ */
/* | BIT(MIC_EFFECT_CONFIG_DVOL) \ */

#else
#define MIC_EFFECT_CONFIG 	  	  0	\
								| BIT(MIC_EFFECT_CONFIG_EQ0) \
								| BIT(MIC_EFFECT_CONFIG_NOISEGATE) \
								| BIT(MIC_EFFECT_CONFIG_HOWLING) \
/* | BIT(MIC_EFFECT_CONFIG_HOWLING_TRAP) \ */
/* | BIT(MIC_EFFECT_CONFIG_ENERGY_DETECT) \ */
/* | BIT(MIC_EFFECT_CONFIG_DVOL) \ */

#endif
/*********************************************************************/

const struct __mic_effect_parm effect_parm_default = {
    .effect_config = MIC_EFFECT_CONFIG,///What features are supported by the reverb path?
    .effect_run = MIC_EFFECT_CONFIG,///When reverb is turned on, the function is turned on by default
    .sample_rate = MIC_EFFECT_SAMPLERATE,
};

const struct __mic_stream_parm effect_mic_stream_parm_default = {
#if (TCFG_MIC_EFFECT_SEL == MIC_EFFECT_REVERB)
    .mic_gain			= 0,
#else
    .mic_gain			= 5,
#endif
    .sample_rate 		= MIC_EFFECT_SAMPLERATE,//Sampling rate
#if (RECORDER_MIX_EN)
    .point_unit  		= 160,//A data unit that processes data at one time, aligned with 4 points per unit (to be modified in conjunction with the number of interrupt points starting from the mic)
    .dac_delay			= 20,//DAC hardware reverberation delay, unit ms should be greater than point_unit*2
#else
#if (TCFG_MIC_EFFECT_SEL == MIC_EFFECT_REVERB)
    .point_unit  		= REVERB_LADC_IRQ_POINTS,//A data unit that processes data at one time, aligned with 4 points per unit (to be modified in conjunction with the number of interrupt points starting from the mic)
    .dac_delay			= (int)((REVERB_LADC_IRQ_POINTS * 2) / (TCFG_REVERB_SAMPLERATE_DEFUAL / 1000.0)), //6,//8,//8,//10,//dac hardware reverberation delay, the unit ms should be greater than point_unit*2 //(REVERB_LADC_IRQ_POINTS*1.5)/(TCFG_REVERB_SAMPLERATE_DEFUAL/1000.0)
#else
    .point_unit  		= 256,//((MIC_EFFECT_SAMPLERATE /1000) *4), //Data unit for processing data at one time, unit point 4 aligned (to be modified in accordance with the number of interrupt points starting from mic)
    .dac_delay			= 12,//DAC hardware reverberation delay, unit ms should be greater than point_unit*2
#endif
#endif
};


const EF_REVERB_FIX_PARM effect_echo_fix_parm_default = {
    .sr = MIC_EFFECT_SAMPLERATE,		////Sampling rate
    .max_ms = 200,				////The maximum delay required, affecting the size of need_buf

};


static const u16 r_dvol_table[] = {
    0	, //0
    93	, //1
    111	, //2
    132	, //3
    158	, //4
    189	, //5
    226	, //6
    270	, //7
    323	, //8
    386	, //9
    462	, //10
    552	, //11
    660	, //12
    789	, //13
    943	, //14
    1127, //15
    1347, //16
    1610, //17
    1925, //18
    2301, //19
    2751, //20
    3288, //21
    3930, //22
    4698, //23
    5616, //24
    6713, //25
    8025, //26
    9592, //27
    11466,//28
    15200,//29
    16000,//30
    16384 //31
};

audio_dig_vol_param effect_dvol_default_parm = {
#if (SOUNDCARD_ENABLE)
    .vol_start = 0,//30,
#else
    .vol_start = 30,
#endif
    .vol_max = ARRAY_SIZE(r_dvol_table) - 1,
    .ch_total = 1,
    .fade_en = 1,
    .fade_points_step = 2,
    .fade_gain_step = 2,
    .vol_list = (void *)r_dvol_table,
};



const struct __effect_dodge_parm dodge_parm = {
    .dodge_in_thread = 1000,//Energy threshold that triggers dodge
    .dodge_in_time_ms = 1,//If the energy value continues to be greater than dodge_in_thread, dodge will be triggered.
    .dodge_out_thread = 1000,//Energy threshold for exiting dodge
    .dodge_out_time_ms = 500,//If the energy value continues to be less than dodge_out_thread, exit dodge.
};



#endif//TCFG_MIC_EFFECT_ENABLE


