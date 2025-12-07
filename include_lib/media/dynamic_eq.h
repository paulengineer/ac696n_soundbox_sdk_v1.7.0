#ifndef __DYNAMIC_EQ_H__
#define __DYNAMIC_EQ_H__

#include "system/includes.h"
#include "media/audio_stream.h"
#include "media/DynamicEQ_api.h"
#include "media/DynamicEQ_Detection_api.h"
#include "media/audio_eq.h"
#include "media/drc_api.h"
#include "media/convert_data.h"

#define RUN_NORMAL  0
#define RUN_BYPASS  1




struct dynamic_eq_detection {
    struct audio_stream_entry entry;	 // Audio streaming port
    void *workbuf;                       //Algorithm run buf
    int *out_buf;                       //The buf outputted by the module is 32 bits wide.
    int out_len;                         //Output the length of buf
    int len;                         //Output the length of buf
    DynamicEQDetectionParam parm[2];        //Algorithm related configuration parameters
    struct audio_eq *eq[2];
    u32 sample_rate;                     //Sampling rate
    u8 nsection;                         //Eq number of segments
    u8 channel;                          //Number of channels
    u8 status;                           //Internal operating state machine
    u8 update;                           //Set parameter update flag

    u8 in_32bit;                         //
    s16 *in_buf;
    u16 in_len;
};
/*
*********************************************************************
*dynamic_eq_detection_open
*Description: The dynamic eq detection module is opened
*Arguments: *parm detection module related parameters (center cutoff frequency), if there are 2 segments, then parm[0], parm[1], the parameters are stored continuously
*nesection: Number of segments supported by the dynamic eq detection module
*channel: input data channel number
*sample_rate: input data sampling rate
*Return: module handle.
*Note(s): None.
*********************************************************************
*/
struct dynamic_eq_detection *dynamic_eq_detection_open(DynamicEQDetectionParam *parm, u8 nsection, u8 channel, u32 sample_rate);

/*
*********************************************************************
*dynamic_eq_detection_run
*Description: Dynamic eq detection module data processing, without changing the source data
*Arguments:*hdl:Module handle
*data: input data address, 16 bits wide
*len: input data length, byte
*Return: None.
*Note(s): None.
*********************************************************************
*/
int dynamic_eq_detection_run(struct dynamic_eq_detection *hdl, short *data, int len);
/*
*********************************************************************
*get_dynamic_eq_detection_parm
*Description: Get the results of the dynamic eq detection module
*Arguments:*hdl:Module handle
***out: The result output address of the detection module, 32 bits wide
**out_len: detection module result data length byte
*Return: None.
*Note(s): None.
*********************************************************************
*/
int get_dynamic_eq_detection_parm(struct dynamic_eq_detection *hdl, int **out, int *out_len);

/*
*********************************************************************
*dynamic_eq_detection_bypass
*Description: Dynamic eq detection module settings pass-through, normal processing
*Arguments:*hdl:Module handle
*bypass: Set passthrough (RUN_BYPASS), normal processing (RUN_NORMAL)
*Return: None.
*Note(s): None.
*********************************************************************
*/
void dynamic_eq_detection_bypass(struct dynamic_eq_detection *hdl, u8 bypass);

/*
*********************************************************************
*dynamic_eq_detection_update
*Description: Dynamic eq detection module settings pass-through, normal processing
*Arguments:*hdl:Module handle
*bypass: Set passthrough (RUN_BYPASS), normal processing (RUN_NORMAL)
*Return: None.
*Note(s): None.
*********************************************************************
*/
void dynamic_eq_detection_update(struct dynamic_eq_detection *hdl, DynamicEQDetectionParam *param);

/*
*********************************************************************
*dynamic_eq_detection_close
*Description: The dynamic eq detection module is closed
*Arguments:*hdl:Module handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void dynamic_eq_detection_close(struct dynamic_eq_detection *hdl);




struct dynamic_eq {
    struct audio_stream_entry entry;	//Audio streaming port
    void *workbuf;                      //Algorithm run buf
    DynamicEQEffectParam *effectParam;
    DynamicEQParam parm;                //Algorithm related configuration parameters
    // u32 sample_rate; //sampling rate
    // u8 nsection; //eq section number
    // u8 channel; //Number of channels
    u8 status;                          //Internal operating state machine
    u8 update;                          //Set parameter update flag
    struct dynamic_eq_detection *priv;                         //private pointer
    int (*get_detect_parm)(struct dynamic_eq_detection *priv, int **out_data, int *out_len);//This callback is implemented by the dynamic_eq_detection module

    void *det_hdl;

};
/*
*********************************************************************
*dynamic_eq_open
*Description: Dynamic eq open
*Arguments: *parm detects module related parameters. If there are 2 sections, then parm[0], parm[1], the parameters are stored continuously.
*nesection: Number of segments supported by the dynamic eq detection module
*channel: input data channel number
*sample_rate: input data sampling rate
*Return: module handle.
*Note(s): None.
*********************************************************************
*/
// struct dynamic_eq *dynamic_eq_open(DynamicEQParam *parm, u8 nsection, u8 channel,u32 sample_rate);
struct dynamic_eq *dynamic_eq_open(DynamicEQEffectParam *effectParam, DynamicEQParam *parm);//, u8 nsection, u8 channel, u32 sample_rate)

/*
*********************************************************************
*dynamic_eq_set_detection_callback
*Description: Dynamic eq sets the result callback of the detection module
*Arguments:*hdl:Module handle
*priv: private pointer
*get_detect_parm: Output callback of the detection module
*Return: module handle.
*Note(s): None.
*********************************************************************
*/
void dynamic_eq_set_detection_callback(struct dynamic_eq *hdl, void *priv,  int (*get_detect_parm)(struct dynamic_eq_detection *priv, int **out_data, int *out_len));
/*
*********************************************************************
*dynamic_eq_run
*Description: Dynamic eq module data processing
*Arguments:*hdl:Module handle
*data: input data address, 32 bits wide
*len: input data length, byte
*Return: None.
*Note(s): None.
*********************************************************************
*/
int dynamic_eq_run(struct dynamic_eq *hdl, int *data, int len);
/*
*********************************************************************
*dynamic_eq_bypass
*Description: Dynamic eq module settings pass-through, normal processing
*Arguments:*hdl:Module handle
*bypass: Set passthrough (RUN_BYPASS), normal processing (RUN_NORMAL)
*Return: None.
*Note(s): None.
*********************************************************************
*/
void dynamic_eq_bypass(struct dynamic_eq *hdl, u8 bypass);

/*
*********************************************************************
*dynamic_eq_bypass
*Description: Dynamic eq module settings pass-through, normal processing
*Arguments:*hdl:Module handle
*bypass: Set passthrough (RUN_BYPASS), normal processing (RUN_NORMAL)
*Return: None.
*Note(s): None.
*********************************************************************
*/
// void dynamic_eq_update(struct dynamic_eq *hdl, DynamicEQParam *param);
void dynamic_eq_update(struct dynamic_eq *hdl, DynamicEQEffectParam *effectParam, DynamicEQParam *param);


/*
*********************************************************************
*dynamic_eq_close
*Description: Dynamic eq block detection is closed
*Arguments:*hdl:Module handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void dynamic_eq_close(struct dynamic_eq *hdl);






#endif/*__DYNAMIC_EQ_H__*/
