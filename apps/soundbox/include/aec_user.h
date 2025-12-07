#ifndef _AEC_USER_H_
#define _AEC_USER_H_

#include "generic/typedef.h"
#include "user_cfg.h"
#include "commproc.h"

#define AEC_DEBUG_ONLINE	0
#define AEC_READ_CONFIG		1

/*Clear Speech Processing Module Definition*/
#define AEC_EN				BIT(0)	//echo cancellation
#define NLP_EN				BIT(1)	//echo suppression
#define	ANS_EN				BIT(2)	//Voice noise reduction
#define AGC_EN				BIT(4)	//AGC automatic gain control
/*TDE_EN and TDEYE_EN are only valid when TCFG_AUDIO_SMS_ENABLE = SMS_TDE*/
#define TDE_EN				BIT(5)	//Delay estimation module enabled
#define TDEYE_EN			BIT(6)	//Use the results of the delay estimation module (provided the module is enabled)

/*Clear Speech Processing Mode Definition*/
#define AEC_MODE_ADVANCE	(AEC_EN | NLP_EN | ANS_EN)	//Advanced mode
#define AEC_MODE_REDUCE		(NLP_EN | ANS_EN)			//Lite mode
#define AEC_MODE_SIMPLEX	(ANS_EN)					//simplex mode

/*
 *SMS mode selection
 *(1) SMS mode has better performance, but also requires more ram and mips
 *(2) SMS_NORMAL has the same function as SMS_TDE, except that SMS_TDE has built-in delay estimation and delay compensation.
 *Can be better compatible with scenes with variable delay
 */
#define SMS_DISABLE		0
#define SMS_NORMAL		1
#define SMS_TDE			2
#define TCFG_AUDIO_SMS_ENABLE	SMS_DISABLE

#if (TCFG_AUDIO_SMS_ENABLE == SMS_NORMAL)
#define aec_open		sms_init
#define aec_close		sms_exit
#define aec_in_data		sms_fill_in_data
#define aec_ref_data	sms_fill_ref_data
#elif (TCFG_AUDIO_SMS_ENABLE == SMS_TDE)
#define aec_open		sms_tde_init
#define aec_close		sms_tde_exit
#define aec_in_data		sms_tde_fill_in_data
#define aec_ref_data	sms_tde_fill_ref_data
#else
#define aec_open		aec_init
#define aec_close		aec_exit
#define aec_in_data		aec_fill_in_data
#define aec_ref_data	aec_fill_ref_data
#endif/*Tcfg audio sms enable*/

/*
*********************************************************************
*Audio AEC Init
*Description: Initialize AEC module
*Arguments: sr sampling rate (8000/16000)
*Return: 0 success other failure
*Note(s): None.
*********************************************************************
*/
int audio_aec_init(u16 sample_rate);

/*
*********************************************************************
*Audio AEC Open
*Description: Initialize AEC module
*Arguments: sr sampling rate (8000/16000)
*enablebit enable module (AEC/NLP/AGC/ANS...)
*out_hdl custom callback function, NULL uses the default callback
*Return: 0 success other failure
*Note(s): This interface is an extension of audio_aec_init and supports custom enable modules and
*Data output callback function
*********************************************************************
*/
int audio_aec_open(u16 sample_rate, s16 enablebit, int (*out_hdl)(s16 *data, u16 len));

/*
*********************************************************************
*Audio AEC Close
*Description: Close the AEC module
*Arguments: None.
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_aec_close(void);

/*
*********************************************************************
*Audio AEC Input
*Description: AEC source data input
*Arguments: buf input source data address
*len input source data length
*Return: None.
*Note(s): Enter one frame of data and wake up a running task to process the data. The default frame length is 256 points.
*********************************************************************
*/
void audio_aec_inbuf(s16 *buf, u16 len);

/*
*********************************************************************
*Audio AEC Reference
*Description: AEC module reference data input
*Arguments: buf input reference data address
*len input reference data length
*Return: None.
*Note(s): The sound card device is a DAC and does not need to provide external reference data by default.
*********************************************************************
*/
void audio_aec_refbuf(s16 *buf, u16 len);

/*
*********************************************************************
*Audio AEC Output Query
*Description: Query the output data cache size of the aec module
*Arguments: None.
*Return: Data cache size
*Note(s): None.
*********************************************************************
*/
int audio_aec_output_data_size(void);

/*
*********************************************************************
*Audio AEC Output Read
*Description: Read the output data of the aec module
*Arguments: buf reads the data storage address
*len read data length
*Return: data read length
*Note(s): None.
*********************************************************************
*/
int audio_aec_output_read(s16 *buf, u16 len);

#endif/*Aec user h*/
