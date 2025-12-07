#ifndef _AUDIO_HOWLING_API_H
#define _AUDIO_HOWLING_API_H

#include "media/howling_api.h"


#define TRAP_MODE                       0
#define SHIFT_PITCH_MODE                1
#define PEMAFROW_MODE                   2
#define SHIFT_PHASE_MODE                3

#define HOWLING_MODE                   SHIFT_PITCH_MODE

#if (HOWLING_MODE == TRAP_MODE)
#define REVERB_RUN_POINT_NUM		160	//Fixed 160 points
#elif (HOWLING_MODE == SHIFT_PHASE_MODE) //
#define REVERB_RUN_POINT_NUM		256	//Fixed 256 points
#elif (HOWLING_MODE == PEMAFROW_MODE)
#define REVERB_RUN_POINT_NUM		128	//Fixed 128
#else
#define REVERB_RUN_POINT_NUM		0	//Unlimited
#endif


/*----------------------------------------------------------------------------*/
/**@brief Howling suppression module is turned on
   @param howl_para: It is the howling suppression parameter in notch mode, and it is the DAC output data buf in pemafrow mode;
   			 sample_rate: input data sampling rate;
			 channels: input data channel number;
			 mode: 0 notch mode; 1 frequency shift mode 2 pemafrow mode
   @return Howling suppression handle,
   @note The notch mode requires an external guarantee that each calculation data is 160 points, and pemafrow is 128 points.
   			The corresponding mode requires external enablement, and only frequency shift mode is enabled by default.
   			const int config_howling_enable_pemafrow_mode = 1;
			const int config_howling_enable_trap_mode = 1;
			const int config_howling_enable_pitchps_mode = 1;
*/
/*----------------------------------------------------------------------------*/
HOWLING_API_STRUCT *open_howling(void *howl_para, u16 sample_rate, u8 channel, u8 mode);
/*
 *Howling suppression module data processing
 */
void run_howling(HOWLING_API_STRUCT *howling_hdl, short *in, short *out, int len);
/*
 *Howling suppression module is turned off
 */
void close_howling(HOWLING_API_STRUCT *holing_hdl);
/*
 *Howling suppression module pauses processing
 */
void pause_howling(HOWLING_API_STRUCT *holing_hdl, u8 run_mark);

void howling_update_bypass(HOWLING_API_STRUCT *hdl, u8 bypass);

void update_howling_parm(HOWLING_API_STRUCT *howling_hdl, void *parm);
#endif

