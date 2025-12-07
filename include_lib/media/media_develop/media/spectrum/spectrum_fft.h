#ifndef SPECTRUM_FFT_API_H
#define SPECTRUM_FFT_API_H

#include "spectrum/SpectrumShow_api.h"
#include "media/audio_stream.h"

//This module consumes 5M mips
//RAM mono: 4.4Kbyte
//RAM dual channel: 5.4Kbyte
typedef struct _spectrum_fft_open_parm {
    u32 sr;              //Sampling rate
    u32 channel: 4;      //Number of channels
    u32 mode: 4;         //mode, two channels work, 0 calculates the spectrum value of the first channel,
    //1 calculates the spectrum value of the second channel, 2 is the spectrum value of the first channel and the second channel added and divided by 2

    float attackFactor;//Decline factor[0,1)
    float releaseFactor;//Rise factor[0,1)
} spectrum_fft_open_parm;


typedef struct _spectrum_fft_hdl {
    void *work_buf;
    u32 run_en: 1;

    s16 *out_buf;
    u32 out_buf_size;
    u32 offset;

    spectrum_fft_open_parm parm;
    struct audio_stream_entry entry;	// Audio streaming port
} spectrum_fft_hdl;

/*----------------------------------------------------------------------------*/
/**@brief open
   @param *_parm: initialization parameters, see structure spectrum_fft_open_parm for details
   @return handle
   @note
*/
/*----------------------------------------------------------------------------*/
spectrum_fft_hdl *audio_spectrum_fft_open(spectrum_fft_open_parm *parm);

/*----------------------------------------------------------------------------*/
/**@brief audio_spectrum_fft_close close processing
   @param _hdl: handle
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_spectrum_fft_close(spectrum_fft_hdl *hdl);

/*----------------------------------------------------------------------------*/
/**@brief audio_spectrum_fft_switch does switch processing during the running process
   @param hdl: handle
   @param en:0 Turn off frequency response calculation 1 Turn on frequency response calculation (call mode, spectrum calculation is not supported. Call mode already uses fft, spectrum calculation needs to be turned off)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_spectrum_fft_switch(spectrum_fft_hdl *hdl, u8 en);
/*----------------------------------------------------------------------------*/
/**@brief audio_spectrum_fft_get_num Get the spectrum number
   @param _hdl: handle
   @return returns the number of spectra
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_spectrum_fft_get_num(spectrum_fft_hdl *hdl);
/*----------------------------------------------------------------------------*/
/**@brief audio_spectrum_fft_get_val Get the spectrum value
   @param _hdl: handle
   @return Returns the address where the spectrum value is stored
   @note
*/
/*----------------------------------------------------------------------------*/
short *audio_spectrum_fft_get_val(spectrum_fft_hdl *hdl);
#endif
