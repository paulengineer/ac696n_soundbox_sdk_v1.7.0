/*******************************************************************************************
  File: audio_energy_detect.h
  By: LinHaibin
  brief: Data energy detection
         mem: 148 + 56 *channels (Byte)
         mips: 8MHz /44100 points /sec
  Email: linhaibin@zh-jieli.com
  date: Fri, 24 Jul 2020 18:11:37 +0800
********************************************************************************************/
#ifndef _AUDIO_ENERGY_DETECT_H_
#define _AUDIO_ENERGY_DETECT_H_

#include "typedef.h"

#define AUDIO_E_DET_UNMUTE      (0x00)
#define AUDIO_E_DET_MUTE        (0x01)

typedef struct _audio_energy_detect_param {
    s16 mute_energy;                    // mute threshold
    s16 unmute_energy;                  // unmute threshold
    u16 mute_time_ms;                   // The time when the energy is lower than the mute threshold and enters the mute state
    u16 unmute_time_ms;                 // The time when the energy is higher than the unmute threshold and enters the unmute state
    u32 sample_rate;                    // Sampling rate
    void (*event_handler)(u8, u8);      // event callback function event channel
    u16 count_cycle_ms;                 // Energy calculation time period
    u8  ch_total;                       // Total number of channels
    u8  pcm_mute: 1;                    // Reserved, not used
    u8  onoff: 1;                       // Reserved, not used
    u8  skip: 1;                        // 1: Data is not processed 0: Processed
    u8  dcc: 1;                         // 1: Go to DC and open 0: Close
} audio_energy_detect_param;

/*******************************************************
*Function name: audio_energy_detect_entry_get
*Description: Data flow entry node to obtain energy calculation handle
*Parameter:
*@_hdl energy acquisition handle
*Return: Return entry NULL: New creation failed
********************************************************/
extern void *audio_energy_detect_entry_get(void *_hdl);

/*******************************************************
*Function name: audio_energy_detect_open
*Description: Create a new energy calculation handle
*Parameter:
*   @param energy acquisition configuration parameters
*Return: Return handle NULL: New creation failed
********************************************************/
extern void *audio_energy_detect_open(audio_energy_detect_param *param);

/*******************************************************
*Function name: audio_energy_detect_modify
*Description: Modify the parameters of energy calculation
*Parameter:
*@hdl_arg Energy calculation handle
*   @param energy acquisition configuration parameters
*Return: NULL
********************************************************/
void audio_energy_detect_modify(void *hdl_arg, audio_energy_detect_param *param);

/*******************************************************
*Function name: audio_energy_detect_run
*Description: Energy calculation operation
*Parameter:
*@_hdl energy acquisition handle
*@data data starting address
*@len data byte length
*Return: return processing length -1: error
********************************************************/
extern int audio_energy_detect_run(void *_hdl, s16 *data, u32 len);

/*******************************************************
*Function name: audio_energy_detect_close
*Description: Close the energy acquisition handle
*Parameter:
*@_hdl energy acquisition handle
*Return: 0: normal other: error
********************************************************/
extern int audio_energy_detect_close(void *_hdl);

/*******************************************************
*Function name: audio_energy_detect_skip
*Description: Energy acquisition skips calculation (does not take effect)
*Parameter:
*@_hdl energy acquisition handle
*@channel channel (BIT(0) corresponds to channel 0, and so on)
*   @skip 1: skip 0: normal calculation
*Return: 0: normal other: error
********************************************************/
extern int audio_energy_detect_skip(void *_hdl, u32 channel, u8 skip);

/*******************************************************
*Function name: audio_energy_detect_energy_get
*Description: Get the calculated energy of the channel
*Parameter:
*@_hdl energy acquisition handle
*@ch channel (BIT(0) corresponds to channel 0, and so on)
*Return: return energy value -1: error
********************************************************/
extern int audio_energy_detect_energy_get(void *_hdl, u8 ch);

/*******************************************************
*Function name: audio_energy_detect_sample_rate_update
*Description: Energy acquisition update data sampling rate
*Parameter:
*@_hdl energy acquisition handle
*@sample_rate sampling rate
*Return: 0: normal other: error
********************************************************/
extern int audio_energy_detect_sample_rate_update(void *_hdl, u32 sample_rate);


/******************************************************************************
                 audio energy detect Access audio stream demo

INCLUDE:
	#include "application/audio_energy_detect.h"
	void *audio_e_det_hdl = NULL;
	struct list_head *audio_e_det_entry = NULL;
	void test_e_det_handler(u8 event, u8 ch)
	{
		printf(">>>> ch:%d %s\n", ch, event ? ("MUTE") : ("UNMUTE"));
	}

OPEN:
    audio_energy_detect_param e_det_param = {0};
    e_det_param.mute_energy = 5;
    e_det_param.unmute_energy = 10;
    e_det_param.mute_time_ms = 100;
    e_det_param.unmute_time_ms = 50;
    e_det_param.count_cycle_ms = 100;
    e_det_param.sample_rate = 44100;
    e_det_param.event_handler = test_e_det_handler;
    e_det_param.ch_total = 2;
    e_det_param.dcc = 1;
    audio_e_det_hdl = audio_energy_detect_open(&e_det_param);
    audio_e_det_entry = audio_energy_detect_entry_get(audio_e_det_hdl);

	entries[entry_cnt++] = audio_e_det_entry;

CLOSE:
	audio_energy_detect_close(audio_e_det_hdl);

******************************************************************************/

#endif  // #ifndef _AUDIO_ENERGY_DETECT_H_

