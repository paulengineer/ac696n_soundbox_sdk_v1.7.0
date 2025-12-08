#ifndef _AUDIO_CONFIG_H_
#define _AUDIO_CONFIG_H_

#include "generic/typedef.h"
#include "app_config.h"
#include "board_config.h"

#define AUDIO_MIXER_LEN			(128 * 4 * 2)

/*Decoding task CPU usage tracking*/
#define TCFG_AUDIO_DECODER_OCCUPY_TRACE		1

#if BT_SUPPORT_MUSIC_VOL_SYNC
#define TCFG_MAX_VOL_PROMPT						 0
#else
#define TCFG_MAX_VOL_PROMPT						 1
#endif

//*********************************************************************************//
//                               USB Audio configuration //
//*********************************************************************************//
/*Whether the usb mic data has gone through CVP, including the echo cancellation (AEC), non-linear echo suppression (NLP), and noise reduction (ANS) modules*/
#define TCFG_USB_MIC_CVP_ENABLE		                DISABLE_THIS_MODULE
#define TCFG_USB_MIC_CVP_MODE		                (ANS_EN | NLP_EN)

/*
 *This configuration is suitable for products without volume buttons to prevent volume synchronization from being turned on.
 *Connect to a device that supports volume synchronization. After turning the volume down, the connection does not support audio.
 *For devices that are synchronized in volume, the volume is not restored, causing the problem of low volume.
 *The default is no volume synchronization. To set the volume to the maximum value, you can set it in vol_sync.c
 *Modify the corresponding settings in this macro.
 */
#define TCFG_VOL_RESET_WHEN_NO_SUPPORT_VOL_SYNC	 0	//The default maximum volume for devices that do not support volume synchronization

#if TCFG_MIC_CAPLESS_ENABLE
/*
 *Automatic adjustment of capacitor-saving mic bias voltage (because calibration takes time, there are different ways)
 *1. After burning the program (completely updated, including configuration area), power on and calibrate once
 *2. Calibrate when powering on and resetting, that is, if there is any deviation after powering off and on again (default)
 *3. Calibrate every time you turn on the computer, regardless of whether there is a power outage or not, that is, the calibration process runs every time.
 */
#define MC_BIAS_ADJUST_DISABLE		0	//Capacitor-saving mic bias calibration is turned off
#define MC_BIAS_ADJUST_ONE			1	//Capacitor-saving mic bias is only calibrated once (same as dac trim)
#define MC_BIAS_ADJUST_POWER_ON		2	//Capacitor-saving mic bias is calibrated every time power on reset (power on reset)
#define MC_BIAS_ADJUST_ALWAYS		3	//Capacitor-saving mic bias is calibrated every time it is turned on (including power-on reset and other resets)
#define TCFG_MC_BIAS_AUTO_ADJUST	MC_BIAS_ADJUST_POWER_ON
#define TCFG_MC_CONVERGE_TRACE		0	//Capacitor-saving mic convergence value tracking
#else
#define TCFG_MC_BIAS_AUTO_ADJUST	MC_BIAS_ADJUST_DISABLE
#define TCFG_MC_CONVERGE_TRACE		0	//Capacitor-saving mic convergence value tracking
#endif/*Tcfg mic capless enable*/
#define TCFG_MC_MIC_ONLINE_CHECK_EN	0	//Capacitor-saving mic online detection
/*
 *Capacitance-saving mic convergence step limit
 *0: Adaptive step adjustment, >0: Maximum convergence step
 *Note: When the analog gain or digital gain of the mic is very large, the mic_capless mode convergence process,
 *After the changing voltage is amplified, a clicking sound may be heard. At this time, the convergence step can be limited.
 *Let the convergence proceed smoothly (provided that pre-convergence is successful)
 */
#define TCFG_MC_DTB_STEP_LIMIT		15  //Maximum convergence step value

#if TCFG_USER_BLE_ENABLE
#define TCFG_AEC_SIMPLEX			0  //Call simplex mode configuration
#else
#define TCFG_AEC_SIMPLEX			0  //Call simplex mode configuration
#endif

#define TCFG_ESCO_PLC				1	//Call packet loss repair
#define TCFG_DIG_PHASE_INVERTER_EN	1  //Digital inverter, used to correct the output phase of the dac

#ifdef CONFIG_SOUNDBOX_FLASH_256K
#define TCFG_ESCO_LIMITER			0  	//Call near-end noise floor/limiter
#else
#define TCFG_ESCO_LIMITER			0  	//Call near-end noise floor/limiter
#endif

/*
 *[Analog volume] maximum level configuration
 *For example, if you configure 30, it means 0~30, a total of 31 levels.
 */
#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_MONO_LR_DIFF || \
     TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_DUAL_LR_DIFF)
#define MAX_ANA_VOL             (21)
#else
#define MAX_ANA_VOL             (30)
#endif/*Tcfg audio dac connect mode*/

/*
 *[Joint Volume] Maximum level configuration
 *Related to the array size of combined volume levels (combined_vol_list)
 *For example, if you configure 30, it means 0~30, a total of 31 levels.
 */
#define MAX_COM_VOL             (30)

/*
 *[Digital volume] maximum level configuration
 *For example, if you configure 30, it means 0~30, a total of 31 levels.
 */
#define MAX_DIG_VOL             (100)

#define MAX_DIG_GR_VOL          (30)//Maximum value of digital volume group

#if ((SYS_VOL_TYPE == VOL_TYPE_DIGITAL) || (SYS_VOL_TYPE == VOL_TYPE_DIGITAL_HW))
#define SYS_MAX_VOL             MAX_DIG_VOL
#elif (SYS_VOL_TYPE == VOL_TYPE_ANALOG)
#define SYS_MAX_VOL             MAX_ANA_VOL
#elif (SYS_VOL_TYPE == VOL_TYPE_AD)
#define SYS_MAX_VOL             MAX_COM_VOL
#elif (SYS_VOL_TYPE == VOL_TYPE_DIGGROUP)
#define SYS_MAX_VOL             MAX_DIG_GR_VOL
#else
#error "SYS_VOL_TYPE define error"
#endif


#define SYS_DEFAULT_VOL         	0//(sys max vol/2)
#define SYS_DEFAULT_TONE_VOL    	10//(sys max vol)
#define SYS_DEFAULT_SIN_VOL     	17

#define APP_AUDIO_STATE_IDLE        0
#define APP_AUDIO_STATE_MUSIC       1
#define APP_AUDIO_STATE_CALL        2
#define APP_AUDIO_STATE_WTONE       3
#define APP_AUDIO_STATE_LINEIN      4
#define APP_AUDIO_CURRENT_STATE     5

#define APP_AUDIO_MAX_STATE    (APP_AUDIO_CURRENT_STATE + 1)


#ifdef TCFG_IIS_ENABLE

#define AUDIO_OUTPUT_ONLY_IIS \
    (TCFG_IIS_ENABLE && TCFG_IIS_OUTPUT_EN && AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_IIS)
#define AUDIO_OUTPUT_DAC_AND_IIS \
    (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DAC_IIS && TCFG_IIS_ENABLE && TCFG_IIS_OUTPUT_EN)

#else

#define AUDIO_OUTPUT_ONLY_IIS   0
#define AUDIO_OUTPUT_DAC_AND_IIS (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DAC_IIS)

#endif

#define AUDIO_OUTPUT_INCLUDE_IIS (AUDIO_OUTPUT_ONLY_IIS || AUDIO_OUTPUT_DAC_AND_IIS)
#define AUDIO_OUTPUT_ONLY_DAC          (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DAC)
#define AUDIO_OUTPUT_INCLUDE_DAC       ((AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DAC) \
               || (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_BT) \
               || (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DONGLE) \
               || (AUDIO_OUTPUT_DAC_AND_IIS))

u8 get_max_sys_vol(void);
u8 get_tone_vol(void);

void app_audio_output_init(void);
void app_audio_output_sync_buff_init(void *sync_buff, int len);
int app_audio_output_channel_set(u8 output);
int app_audio_output_channel_get(void);
int app_audio_output_mode_set(u8 output);
int app_audio_output_mode_get(void);
int app_audio_output_write(void *buf, int len);
int app_audio_output_samplerate_select(u32 sample_rate, u8 high);
int app_audio_output_samplerate_set(int sample_rate);
int app_audio_output_samplerate_get(void);
int app_audio_output_start(void);
int app_audio_output_stop(void);
int app_audio_output_reset(u32 msecs);
int app_audio_output_state_get(void);
void app_audio_output_ch_mute(u8 ch, u8 mute);
int app_audio_output_ch_analog_gain_set(u8 ch, u8 again);
int app_audio_output_ch_digital_gain_set(u8 ch, u32 dgain);
int app_audio_output_get_cur_buf_points(void);
s8 app_audio_get_volume(u8 state);
void app_audio_set_volume(u8 state, s8 volume, u8 fade);
void app_audio_set_volume_each_channel(u8 state, s8 volume_l, s8 volume_r, u8 fade);
void app_audio_volume_up(u8 value);
void app_audio_volume_down(u8 value);
void app_audio_state_switch(u8 state, s16 max_volume);
void app_audio_mute(u8 value);
s16 app_audio_get_max_volume(void);
void app_audio_state_switch(u8 state, s16 max_volume);
void app_audio_state_exit(u8 state);
u8 app_audio_get_state(void);
void volume_up_down_direct(s8 value);
void app_audio_volume_init(void);
void app_audio_set_digital_volume(s16 volume);
void dac_trim_hook(u8 pos);
void audio_combined_vol_init(u8 cfg_en);


void *app_audio_alloc_use_buff(int use_len);
void app_audio_release_use_buff(void *buf);

int audio_output_buf_time(void);
int audio_output_dev_is_working(void);
int audio_output_sync_start(void);
int audio_output_sync_stop(void);

void app_set_sys_vol(s16 vol_l, s16  vol_r);
void app_set_max_vol(s16 vol);

u32 phone_call_eq_open();
int eq_mode_sw();
int mic_test_start();
int mic_test_stop();

void dac_power_on(void);
void dac_power_off(void);
void set_dac_start_delay_time(u16 dac_delay_ms, u8 save_last_config_en); //Set the startup delay of the dac channel

#endif/*Audio config h*/
