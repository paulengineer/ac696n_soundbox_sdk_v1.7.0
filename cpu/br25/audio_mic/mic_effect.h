#ifndef __MIC_EFFECT_H__
#define __MIC_EFFECT_H__



#include "system/includes.h"
#include "audio_mic/effect_reg.h"
#include "audio_mic/effect_parm.h"
#include "app_config.h"
#include "application/audio_pemafrow.h"
/* enum { */
// MIC_EQ_MODE_SHOUT_WHEAT = 0x0,
// MIC_EQ_MODE_LOW_SOUND,
// MIC_EQ_MODE_HIGH_SOUND,
/* }; */

void switch_mic_effect_mode(void);
// void set_mic_reverb_mode(void);
void switch_mic_agc(void);
/*----------------------------------------------------------------------------*/
/**@brief (mic data stream) reverberation open interface
   @param
   @return true -success, false -failure.
   @note
*/
/*----------------------------------------------------------------------------*/
bool mic_effect_start(void);

/*----------------------------------------------------------------------------*/
/**@brief (mic data stream) reverb close interface
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_stop(void);


/*----------------------------------------------------------------------------*/
/**@brief (mic data stream) reverberation pause interface (data set to 0)
   @param mark: 1 pause 0: resume
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_pause(u8 mark);


/*----------------------------------------------------------------------------*/
/**@brief (mic data stream) reverberation pause output to DAC (data stream downstream stage does not write to DAC)
   @param mark: 1 pause 0: resume
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_dac_pause(u8 mark);

/*----------------------------------------------------------------------------*/
/**@brief (mic data stream) reverberation status acquisition interface
   @param
   @return true -running, false -not started
   @note
*/
/*----------------------------------------------------------------------------*/
u8 mic_effect_get_status(void);

/*----------------------------------------------------------------------------*/
/**@brief digital volume adjustment interface
   @param vol volume value to be set [0,31]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_dvol(u8 vol);

/*----------------------------------------------------------------------------*/
/**@brief Get the digital volume interface
   @param
   @return current digital volume level
   @note
*/
/*----------------------------------------------------------------------------*/
u8 mic_effect_get_dvol(void);


/*----------------------------------------------------------------------------*/
/**@brief Get the default mic gain
   @param
   @return default mic gain value
   @note
*/
/*----------------------------------------------------------------------------*/
u8 mic_effect_get_micgain(void);


/*----------------------------------------------------------------------------*/
/**@brief Set reverb wet sound gain
   @param Gain value to be set[0,300]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_reverb_wet(int wet);

/*----------------------------------------------------------------------------*/
/**@brief Get the current reverb reverb wet sound gain value
   @param
   @return current gain value[0,300]
   @note
*/
/*----------------------------------------------------------------------------*/
int mic_effect_get_reverb_wet(void);

/*----------------------------------------------------------------------------*/
/**@brief Set reverb dry gain
   @param Gain value to be set[0,200]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_reverb_dry(int wet);

/*----------------------------------------------------------------------------*/
/**@brief Get the current reverb dry sound gain value
   @param
   @return current gain value[0,200]
   @note
*/
/*----------------------------------------------------------------------------*/
int mic_effect_get_reverb_dry(void);

/*----------------------------------------------------------------------------*/
/**@brief Set echo echo delay
   @param delay echo delay[0,max_ms]
   @return
   @note default max_ms = 200
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_echo_delay(u32 delay);

/*----------------------------------------------------------------------------*/
/**@brief Get the current echo echo delay value
   @param
   @return current echo delay delay value
   @note
*/
/*----------------------------------------------------------------------------*/
u32 mic_effect_get_echo_delay(void);


/*----------------------------------------------------------------------------*/
/**@brief Set echo echo attenuation coefficient
   @param decay decay coefficient value%[0,90]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_echo_decay(u32 decay);


/*----------------------------------------------------------------------------*/
/**@brief Get echo echo attenuation coefficient
   @param
   @return current attenuation coefficient value
   @note
*/
/*----------------------------------------------------------------------------*/
u32 mic_effect_get_echo_decay(void);

/*----------------------------------------------------------------------------*/
/**@brief Set echo echo wetgain parameters
   @param wetgain wet sound gain coefficient%[0,200]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_echo_wetgain(u32 wetgain);

/*----------------------------------------------------------------------------*/
/**@brief Get echo echo wetgain parameters
   @param wetgain wet sound gain coefficient%[0,200]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
u32 mic_effect_get_echo_wetgain(void);

/*----------------------------------------------------------------------------*/
/**@brief Set echo echo drygain parameters
   @param drygain dry gain coefficient %[0,100]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_echo_drygain(u32 drygain);

/*----------------------------------------------------------------------------*/
/**@brief Get echo echo drygain parameters
   @param drygain dry gain coefficient %[0,100]
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
u32 mic_effect_get_echo_drygain(void);



/*----------------------------------------------------------------------------*/
/**@brief mic data flow parameter update
   @param parm new parameter,
   @return
   @note Not used yet
*/
/*----------------------------------------------------------------------------*/
void mic_effect_set_mic_parm(struct __mic_stream_parm *parm);



/*----------------------------------------------------------------------------*/
/**@brief Set voice changing mode
   @param shiftv: Voice changing mode
  			 sr: data sampling rate
			 effect:pitch ratio[40,230]
			 formant_shift: formant shift ratio [40,230]
   @return
   @note
   Mode configuration instructions:
   1.EFFECT_PITCH_SHIFT shifts frequency, changes pitch without changing speed, shiftv adjustment is valid, formant_shift adjustment is invalid
   2.EFFECT_VOICECHANGE_KIN0 voice change, you can adjust different shiftv and formant_shift to bring out more sound effects
   3.EFFECT_VOICECHANGE_KIN1 voice change is similar to EFFECT_VOICECHANGE_KIN0, but there will be differences between the two due to different operations.
   4.EFFECT_ROBORT machine sound effect, similar to Himalaya
   5.EFFECT_AUTOTUNE electronic sound effect
*/
/*----------------------------------------------------------------------------*/
// void set_pitch_para(u32 shiftv, u32 sr, u8 effect, u32 formant_shift);


/*----------------------------------------------------------------------------*/
/**@brief Set sound effect mode
   @param mode mode index
   @return
   @note mode corresponds to the effect file debugged by the tool
   			Patterns are defined in effect_reg_echo.c and effect_reg_reverb.c
*/
/*----------------------------------------------------------------------------*/
void mic_effect_change_mode(u16 mode);

/*----------------------------------------------------------------------------*/
/**@brief Get the sound effect mode
   @param
   @return pattern index
   @note Invalid when no effect file is used
*/
/*----------------------------------------------------------------------------*/
u16 mic_effect_get_cur_mode(void);



/*----------------------------------------------------------------------------*/
/**@brief Energy detection operation process, whether to trigger dodge
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_dodge_ctr(void);


/*----------------------------------------------------------------------------*/
/**@brief Energy detection operation process, whether to trigger dodge
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
u8 mic_dodge_get_status(void);

/*----------------------------------------------------------------------------*/
/**@brief mic eq information acquisition interface
   @param index: Get the eq section
   @return Returns the struct eq_seg_info structure
   @note
*/
/*----------------------------------------------------------------------------*/
// struct eq_seg_info *mic_eq_get_info(u16 index);

/*----------------------------------------------------------------------------*/
/**@brief mic eq setting interface
   @param See struct eq_seg_info structure for details
   @return
   @note
*/
/*----------------------------------------------------------------------------*/

// int mic_eq_set_info(struct eq_seg_info *info);
//
//
/*----------------------------------------------------------------------------*/
/**@brief Reset the changed voice tone to the original tone
   @param NULL
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_pitchv_reset_parm(void);

/*----------------------------------------------------------------------------*/
/**@brief Voice changing tone increment
   @param NULL
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_pitchv_up(void);

/*----------------------------------------------------------------------------*/
/**@brief Voice change tone decreases
   @param NULL
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_pitchv_down(void);


/*----------------------------------------------------------------------------*/
/**@brief Sound effect cycle switching
   @param NULL
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_voicechange_loop(void);

/*----------------------------------------------------------------------------*/
/**@brief Switch the specified mode of voice change effect
   @param eff_mode mode index
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_voicechange_switch(u8 eff_mode);


/*----------------------------------------------------------------------------*/
/**@brief reverb mic data to USB mic switch
   @param mark: true on false off
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void mic_effect_to_usbmic_onoff(u8 mark);




#endif// __MIC_EFFECT_H__
