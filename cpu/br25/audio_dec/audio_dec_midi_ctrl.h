#ifndef _AUDIO_DEC_MIDI_CTRL_H_
#define _AUDIO_DEC_MIDI_CTRL_H_
#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "app_config.h"
#include "audio_config.h"
#include "audio_dec.h"
#include "app_main.h"
#include "asm/dac.h"
#include "clock_cfg.h"
#include "key_event_deal.h"
#include "midi_ctrl_decoder.h"

/*----------------------------------------------------------------------------*/
/**@brief Open midi ctrl decoding
   @param sample_rate: sampling rate
   @param *path: sound file path
   @return 0: success
   @return non-0: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int midi_ctrl_dec_open(u32 sample_rate, char *path);

/*----------------------------------------------------------------------------*/
/**@brief Turn off midi ctrl decoding
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_dec_close(void);


/*----------------------------------------------------------------------------*/
/**@brief instrument update
   @param prog:instrument number
   @param trk_num: audio track (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_set_porg(u8 prog, u8 trk_num);

/*----------------------------------------------------------------------------*/
/**@brief key pressed
   @param nkey: key sequence number (0~127)
   @param nvel: key strength (0~127)
   @param chn: channel (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_note_on(u8 nkey, u8 nvel, u8 chn);


/*----------------------------------------------------------------------------*/
/**@brief Release the button
   @param nkey: key sequence number (0~127)
   @param chn: channel (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_note_off(u8 nkey, u8 chn);


/*----------------------------------------------------------------------------*/
/**@brief midi configuration interface
   @param cmd: command
   @param priv: structure corresponding to cmd
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_confing(u32 cmd, void *priv);


/*----------------------------------------------------------------------------*/
/**@brief midi keyboard Set the attenuation coefficient of the note sound when the key is pressed
   @param obj: control handle
   @param samp:corresponds to samplerate_tab coordinates
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_confing_set_melody_decay(u16 val);

/*----------------------------------------------------------------------------*/
/**@brief pitch bend wheel configuration
   @param pitch_val: pitch bend wheel value, 1 -65535; 256 is a normal value, which has an effect on pitch
   @param chn: channel (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_pitch_bend(u16 pitch_val, u8 chn);

#endif
