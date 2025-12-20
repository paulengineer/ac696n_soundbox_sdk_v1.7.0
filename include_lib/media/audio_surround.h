
#ifndef _AUDIO_SURROUND_API_H_
#define _AUDIO_SURROUND_API_H_

#include "system/includes.h"
#include "media/includes.h"
#include "media/effect_sur_api.h"

typedef struct _surround_update_parm {
    int surround_type;                  //Sound effect type
    int rotatestep;                     //Rotation speed
    int damping;	                    //High frequency attenuation speed
    int feedback;                       //overall decay rate
    int roomsize;                       //Space size
} surround_update_parm;

typedef struct _surround_open_parm {
    u32 sur_name;
    u8 channel;                         //The number of channels for stereo is 2, the left channel is equipped with EFFECT_CH_L, the right channel is equipped with EFFECT_CH_R
    u8 surround_effect_type;            //Default surround sound type
} surround_open_parm;


typedef struct _surround_hdl {
    SUR_FUNC_API *ops;                  //Surround sound underlying io
    void *work_buf;                     //The handle and buf of the underlying module running

    surround_open_parm parm;            //Open the parameters passed in by the module
    surround_update_parm nparm;         //Parameter update
    u8 new;
    u8 status;                           //Internal operating state machine
    u8 update;                           //Set parameter update flag
    u8 eff_type;

    struct audio_stream_entry entry;	// Audio streaming port
    struct list_head hentry;                         //

} surround_hdl;

/*cmd*/
enum {
    EFFECT_3D_PANORAMA = 0,             //3d panorama
    EFFECT_3D_ROTATES,                  //3d surround
    EFFECT_FLOATING_VOICE,              //Flowing vocals
    EFFECT_GLORY_OF_KINGS,              //King of Glory
    EFFECT_FOUR_SENSION_BATTLEFIELD,    //Four Seasons Battlefield

    EFFECT_SUR2,             //A new surround sound (imitation of the surround sound effect of a certain headset) requires const_surround_en|BIT(2)
    /*If you use the following effects, you need to use const_surround_en|BIT(1), mips occupy 55M ram33k*/
    EFFECT_3D_PANORAMA2,                //3d panorama another effect
    EFFECT_KTV,       	                //Ktv mode
    EFFECT_3DTHE,                       //3d cinema
    EFFECT_HALL,                        //concert hall
    EFFECT_VOICE,                       //Clear vocals
    EFFECT_SUR,                         //Panoramic surround

    EFFECT_OFF2,               //Sound effect switch (data will pass through the module, but will not be processed to ensure data continuation and avoid clicking sounds caused by the sound effect switch)
    EFFECT_OFF,               //Sound effect switch (data does not pass through the module directly)
};


//{EFFECT_3D_TYPE1, 2, 120, 110, 128},//3D panorama
//{EFFECT_3D_ROTATE, 2, 60, 70, 128},//3D rotation, step rotation speed recommended 1~8
//{EFFECT_3D_LRDRIFT, 140, 120, 95, 128}, //Flowing vocals, step flow speed recommended 40~400
//{EFFECT_3D_TYPE0, 2, 120, 95, 128},//Glory of the King
//{EFFECT_3D_TYPE1, 2, 60, 100, 30},//Four Seasons Battlefield, the same panorama, but the overall size is smaller
//The above are the built-in default effects


#if 0
//If you enable multi-effect adjustment, you need to pass const_surround_en|BIT(1) and call the update interface to pass parameters.
//{EFFECT_3D_TYPE2, 2, 90, 100, 100},//Another effect of 3D panorama, this effect takes up 55M ram33k in mips.
//The first parameter 2 is an invalid parameter.
//The second parameter 90 adjusts the feedback intensity from 1 to 150. If it is larger, the sense of space will be stronger.
//The third parameter is wet sound gain, the adjustable range is 0 to 128.
//The fourth parameter adjusts the space size, the range is 0-100, it is the feedback parameter, the valid range is 0 to 100.

//For example:
surround_update_parm parm = {0};
parm.surround_type = EFFECT_3D_TYPE2;
parm.rotatestep 	 = 2;
parm.damping       = 90;
parm.feedback      = 100;
parm.roomsize      = 100;
audio_surround_parm_update(hdl, EFFECT_3D_PANORAMA2, &parm);
#endif

#if 0
//If you need to customize ktv mode, 3d theater, concert hall, clear vocals, panoramic surround
//Parameter order
//dry,wet,delay,rot60,Erwet,Erfactor,Ewidth,Ertolate,predelay,width,diffusion,dampinglpf,basslpf,bassB
const static  int  surmode_present[][14] = {
    {55, 70, 35, 8000, 80, 80, 80, 80, 20, 100, 70, 6500, 4000, 18}, //EFFECT_KTV
    {60, 60, 90, 9030, 90, 90, 90, 90, 18, 100, 75, 7000, 1000, 29}, //EFFECT_3DTHE
    {50, 70, 100, 12000, 100, 100, 100, 100, 20, 100, 72, 9000, 50, 3}, //EFFECT_HALL
    {40, 70, 20, 2010, 100, 70, 70, 100, 15, 100, 70, 5500, 3500, 60}, //EFFECT_VOICE
    {60, 70, 100, 9000, 80, 80, 80, 90, 10, 100, 72, 8000, 500, 15}, //EFFECT_SUR
};

parm.surround_type = EFFECT_3D_TYPE2;
parm.rotatestep 	 = 2;
parm.damping       = -1;
parm.feedback      = 100;
parm.roomsize      = (int)surmode_present[0];
audio_surround_parm_update(hdl, EFFECT_KTV, &parm);

//Such as using the default ktv mode, 3D theater, concert hall, clear vocals, panoramic surround
audio_surround_parm_update(hdl, EFFECT_KTV, NULL);
audio_surround_parm_update(hdl, EFFECT_3DTHE, NULL);
audio_surround_parm_update(hdl, EFFECT_HALL, NULL);
audio_surround_parm_update(hdl, EFFECT_VOICE, NULL);
audio_surround_parm_update(hdl, EFFECT_SUR, NULL);
#endif


/*----------------------------------------------------------------------------*/
/**@brief audio_surround_open Surround sound effect is turned on
   @param *parm: Surround sound effect initialization parameters, see structure surround_open_parm for details
   @return handle
   @note
*/
/*----------------------------------------------------------------------------*/
surround_hdl *audio_surround_open(surround_open_parm *parm);

/*----------------------------------------------------------------------------*/
/**@brief audio_surround_parm_update surround sound parameter update
   @param cmd:EFFECT_3D_PANORAMA,EFFECT_3D_ROTATES,EFFECT_FLOATING_VOICE,EFFECT_GLORY_OF_KINGS,EFFECT_FOUR_SENSION_BATTLEFIELD
   @param *parm: parameter pointer, NULL uses the default parameter, otherwise passes in the custom parameter
   @return 0: success -1: failure
   @note When paired with ears, the left and right channel effects must be set consistently.
*/
/*----------------------------------------------------------------------------*/
int audio_surround_parm_update(u32 sur_name, u32 cmd, surround_update_parm *parm);

/* surround_update_parm parm = {0}; */
// parm.surround_type = EFFECT_3D_TYPE1;
// parm.rotatestep = 2;//Rotation speed
// parm.damping = 120; //High frequency attenuation speed
// parm.feedback = 110; //Overall attenuation speed
// parm.roomsize = 128;//Space size
/* audio_surround_parm_update(hdl, EFFECT_3D_PANORAMA, &parm); */
/*----------------------------------------------------------------------------*/
/**@brief audio_surround_close surround sound effect closing processing
   @param _hdl: handle
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_surround_close(surround_hdl *_hdl);

/*----------------------------------------------------------------------------*/
/**@brief audio_surround_run surround sound effect processing
   @param _hdl: handle
   @param data: data to be processed
   @param len: data length
   @return 0: success -1: failure
   @note When there is no data flow node, use the modified interface directly to process surround sound effects.
*/
/*----------------------------------------------------------------------------*/
int audio_surround_run(surround_hdl *_hdl, void *data, u32 len);


/*----------------------------------------------------------------------------*/
/**@brief audio_surround_switch_nch channel switching
   @param _hdl: handle
   @param nch: number of channels 2 4 or EFFECT_CH_L EFFECT_CH_R
   @return 0: success -1: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_surround_switch_nch(surround_hdl *_hdl, int nch);
void audio_surround_bypass(u32 sur_name, u8 bypass);
surround_hdl *get_cur_sur_hdl_by_name(u32 sur_name);

#ifndef RUN_NORMAL
#define RUN_NORMAL  0
#endif

#ifndef RUN_BYPASS
#define RUN_BYPASS  1
#endif



#endif
