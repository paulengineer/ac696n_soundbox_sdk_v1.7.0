#ifndef __MIC_STREAM_H__
#define __MIC_STREAM_H__

#include "system/includes.h"
#include "media/includes.h"
enum {
    MIC_EFFECT_CONFIG_NOISEGATE = 0x0,    //Noise suppression, mainly suppressing the background noise when there is no voice
    MIC_EFFECT_CONFIG_DODGE,        //dodge
    MIC_EFFECT_CONFIG_DVOL,         //digital volume
    MIC_EFFECT_CONFIG_HOWLING,      //Frequency shift howling suppression
    MIC_EFFECT_CONFIG_HOWLING_TRAP,      //Notch Howling Suppression
    MIC_EFFECT_CONFIG_EQ0,           //MIC EQ0
    MIC_EFFECT_CONFIG_ENERGY_DETECT,//Energy detection
    MIC_EFFECT_CONFIG_SOFT_SRC,     //variable sampling
    MIC_EFFECT_CONFIG_LINEIN,       //linein overlay, only used by sound cards
    MIC_EFFECT_CONFIG_DIGIT_ENHANCE,//Digital amplification to improve mic sensitivity
    MIC_EFFECT_CONFIG_DEBUG_SOUND_PRESSURE,//Real-time sound pressure detection and calculation
};


struct __mic_stream_io {
    void *priv;
    u32(*func)(void *priv, void *in, void *out, u32 inlen, u32 outlen);
};

struct __mic_stream_parm {
    u16 sample_rate;
    u16 point_unit;
    u16	dac_delay;
    u16 mic_gain;
};

struct __mic_stream {
    struct adc_mic_ch 				mic_ch;
    struct audio_adc_output_hdl 	adc_output;
    struct __mic_stream_parm		*parm;
    struct __mic_stream_io 			out;
    OS_SEM 							sem;
    volatile u8						busy:		1;
        volatile u8						release:	1;
        volatile u8						revert:		6;
        s16 *adc_buf;
        int adc_buf_len;
    };

    typedef struct __mic_stream mic_stream;


    /*----------------------------------------------------------------------------*/
    /**@brief Create mic data stream
       @param sampling rate, gain, ADC interrupt output points, dac delay
       @return data stream handle
       @note
    */
    /*----------------------------------------------------------------------------*/
    mic_stream *mic_stream_creat(struct __mic_stream_parm *parm);


    /*----------------------------------------------------------------------------*/
    /**@brief Release mic data stream
       @param data stream handle
       @return
       @note
    */
    /*----------------------------------------------------------------------------*/
    void mic_stream_destroy(mic_stream **hdl);


    /*----------------------------------------------------------------------------*/
    /**@brief start mic
       @param struct __mic_stream *
       @return true -success, false -failure.
       @note
    */
    /*----------------------------------------------------------------------------*/
    bool mic_stream_start(mic_stream  *stream);


    /*----------------------------------------------------------------------------*/
    /**@brief Set the mic data flow callback function
       @param
       @return
       @note
    */
    /*----------------------------------------------------------------------------*/
    void mic_stream_set_output(struct __mic_stream  *stream, void *priv, u32(*func)(void *priv, void *in, void *out, u32 inlen, u32 outlen));

#endif// __MIC_STREAM_H__
