#ifndef MIDI_CTRL_API_h__
#define MIDI_CTRL_API_h__

#include "MIDI_DEC_API.h"

#include "typedef.h"


typedef struct _EVENT_CONTEXT_ {
    u8 msg;
    u8 val1;
    u8 val2;
    u8 trk_num;
    u16 delta;
} EVENT_CONTEXT;

typedef struct _MIDI_CTRL_PARM_ {
    char track_num;                //0 15 Maximum number of supported audio tracks
    unsigned int tempo;             //tempo
    void *priv;                    //module internal use
    u32(*output)(void *priv, void *data, int len);//module internal use
} MIDI_CTRL_PARM;

typedef struct _MIDI_CTRL_CONTEXT_ {
    u32(*need_workbuf_size)() ;		                                   //<Get the required buffer
    u32(*open)(void *work_buf, void *dec_parm, void *parm);                //Same configuration as decoding
    u32(*run)(void *work_buf);                                             //play
    u32(*set_prog)(void *work_buf, u8 prog, u8 trk_num);                   //Set the instrument number, track 0~15
    u32(*note_on)(void *work_buf, u8 nkey, u8 nvel, u8 chn);               //Specify a single note to play, the valid values ​​of nkey and nvel are 0-127, chn 0~15
    u32(*note_off)(void *work_buf, u8 nkey, u8 chn);                       //Specify to play a single note, the valid values ​​of nkey and nvel are 0 127
    u32(*pitch_bend)(void *work_buf, u16 pitch_val, u8 chn);               //Pitch bend wheel value pitch_val 1 -65535; 256 is a normal value, which has an effect on pitch
    u32(*ctl_confing)(void *work_buf, u32 cmd, void *parm);
} MIDI_CTRL_CONTEXT;


#define MIDI_CTRLC_NOTEOFF  0x80                        //Release the button
#define MIDI_CTRLC_NOTEON   0x90                        //button pressed
#define MIDI_CTRLC_CTLCHG   0xB0
#define MIDI_CTRLC_PRGCHG   0xC0                        //change instrument
#define MIDI_CTRLC_PWCHG    0xE0

#define MIDI_CTRLC_VOL     0x07
#define MIDI_CTRLC_EXPR    0x0B
#define MIDI_CTRLC_SFT_ON  0x43



extern MIDI_CTRL_CONTEXT *get_midi_ctrl_ops();


#endif // MIDI_CTRL_API_h__

