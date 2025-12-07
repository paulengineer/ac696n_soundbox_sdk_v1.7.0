#ifndef reverb_echo_h__
#define reverb_echo_h__

#include "media/reverb_api.h"
/*
 *Open the sound card reverb module
 */
REVERBN_API_STRUCT *open_reverb(REVERBN_PARM_SET *reverb_seting, u16 sample_rate);
/*
 *Sound card reverberation processing
 */
void run_reverb(REVERBN_API_STRUCT *reverb_api_obj, short *in, short *out, int len);
/*
 *Turn off the sound card reverb module
 */
void  close_reverb(REVERBN_API_STRUCT *reverb_api_obj);
/*
 *Pause sound card reverberation processing
 */
void pause_reverb(REVERBN_API_STRUCT *reverb_api_obj, u8 run_mark);
/*
 *Updated sound card reverberation parameters
 */
void update_reverb_parm(REVERBN_API_STRUCT *reverb_api_obj, REVERBN_PARM_SET *reverb_seting);

void reverb_update_bypass(REVERBN_API_STRUCT *hdl, int bypass);


/*
 *Open the fast sound card reverb module
 */
REVERB0_API_STRUCT *open_fast_reverb(EF_REVERB0_PARM *reverb_seting, u16 sample_rate);
/*
 *Fast sound card reverb processing
 */
void run_fast_reverb(REVERB0_API_STRUCT *reverb_api_obj, short *in, short *out, int len);
/*
 *Turn off the fast sound card reverb module
 */
void  close_fast_reverb(REVERB0_API_STRUCT *reverb_api_obj);
/*
 *Pause fast sound card reverb processing
 */
void pause_fast_reverb(REVERB0_API_STRUCT *reverb_api_obj, u8 run_mark);
/*
 *Fast sound card reverb parameter update
 */
void update_fast_reverb_parm(REVERB0_API_STRUCT *reverb_api_obj, EF_REVERB0_PARM *reverb_seting);

void fast_reverb_update_bypass(REVERB0_API_STRUCT *hdl, int bypass);



/*
 *Open the plate sound card reverb module
 */
PLATE_REVERB_API_STRUCT *open_plate_reverb(Plate_reverb_parm *reverb_seting, u16 sample_rate);
/*
 *Plate sound card reverberation processing
 */
void run_plate_reverb(PLATE_REVERB_API_STRUCT *reverb_api_obj, short *in, short *out, int len);
/*
 *Close the plate sound card reverb module
 */
void  close_plate_reverb(PLATE_REVERB_API_STRUCT *reverb_api_obj);
/*
 *Pause plate sound card reverberation processing
 */
void pause_plate_reverb(PLATE_REVERB_API_STRUCT *reverb_api_obj, u8 run_mark);
/*
 *Plate sound card reverb parameter update
 */
void update_plate_reverb_parm(PLATE_REVERB_API_STRUCT *reverb_api_obj, Plate_reverb_parm *reverb_seting);

void plate_reverb_update_bypass(PLATE_REVERB_API_STRUCT *hdl, int bypass);




/*
 *Open the echo reverb module
 */
ECHO_API_STRUCT *open_echo(ECHO_PARM_SET *echo_seting, EF_REVERB_FIX_PARM *fix_parm);
/*
 *echo reverb processing
 */
void run_echo(ECHO_API_STRUCT *p_echo_obj, short *in, short *out, int len);
/*
 *Turn off the echo reverb module
 */
void  close_echo(ECHO_API_STRUCT *echo_api_obj);
/*
 *Pause echo reverberation processing
 */
void  pause_echo(ECHO_API_STRUCT *echo_api_obj, u8 run_mark);
/*
 *Update echo reverb general parameters
 */
void update_echo_parm(ECHO_API_STRUCT *echo_api_obj, ECHO_PARM_SET *echo_seting);
/*
 *Update echo reverb gain parameters
 */
void update_echo_gain(ECHO_API_STRUCT *echo_api_obj, int wetgain, int drygain);


void echo_update_bypass(ECHO_API_STRUCT *hdl, int bypass);
#endif // reverb_echo_h__
