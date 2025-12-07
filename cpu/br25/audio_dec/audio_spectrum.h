#ifndef _AUDIO_SPECTRUM_H_
#define _AUDIO_SPECTRUM_H_

#include "app_config.h"
#include "clock_cfg.h"
#include "media/includes.h"
#include "asm/includes.h"
#include "media/spectrum/spectrum_eq.h"
#include "media/spectrum/spectrum_fft.h"


/*----------------------------------------------------------------------------*/
/**@brief Open frequency response statistics
   @param sr: sampling rate
   @return hdl:handle
   @note
*/
/*----------------------------------------------------------------------------*/
spectrum_fft_hdl *spectrum_open_demo(u32 sr, u8 channel);

/*----------------------------------------------------------------------------*/
/**@brief Turn off frequency response statistics
   @param hdl: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void spectrum_close_demo(spectrum_fft_hdl *hdl);

/*----------------------------------------------------------------------------*/
/**@brief Frequency response output example
   @return
   @note How to obtain the spectrum value, refer to this function
*/
/*----------------------------------------------------------------------------*/
void spectrum_get_demo(void *p);


/*----------------------------------------------------------------------------*/
/**@brief Switch frequency response calculation
   @param en:0 does not do frequency response calculation, 1 enables frequency response calculation (in call mode, frequency response calculation needs to be turned off)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void spectrum_switch_demo(u8 en);

#endif




