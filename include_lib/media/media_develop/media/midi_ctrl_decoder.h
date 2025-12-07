#ifndef __MIDI_CTRL_DECODER_H__
#define __MIDI_CTRL_DECODER_H__


#include "media/includes.h"
#include "media/MIDI_CTRL_API.h"

typedef struct _midi_ctrl_open_parm {
    MIDI_CONFIG_PARM cfg_parm;               //Initialization parameters
    MIDI_CTRL_PARM   ctrl_parm;
    u32 sample_rate;
} midi_ctrl_open_parm;

struct set_prog_parm {
    u8 prog;                //Instrument number
    u8 trk_num;             //Audio track (0~15)
};

struct note_on_parm {
    u8 nkey;                //Button serial number (0~127)
    u8 nvel;                //Key strength (0~127)
    u8 chn;                 //Channel(0~15)
};

struct note_off_parm {
    u8 nkey;                //Button serial number (0~127)
    u8 chn;                 //Channel(0~15)
};

struct pitch_bend_parm {
    u16 pitch_val;          //Pitch bend wheel value, 1 -65535; 256 is the normal value, which has an effect on the pitch
    u8 chn;                 //Channel(0~15)
};

enum {
///Midi module interface internal related messages
    MIDI_CTRL_NOTE_ON = 0xf0,
    MIDI_CTRL_NOTE_OFF,
    MIDI_CTRL_SET_PROG,
    MIDI_CTRL_PITCH_BEND,
};

struct midi_ctrl_decoder {
    u16 ch_num : 4;			// Number of channels
    u16 output_ch_num : 4;	// Number of output channels
    u16 output_ch_type : 4;	// Output channel type
    u16 status;
    u16 sample_rate;	    // Sampling rate
    struct audio_decoder decoder;	// Decode handle
};

// Turn on midi ctrl decoding
int midi_ctrl_decoder_open(struct midi_ctrl_decoder *, struct audio_decoder_task *decode_task);
// Turn off midi ctrl decoding
void midi_ctrl_decoder_close(struct midi_ctrl_decoder *dec);
// Set midi ctrl decoding event callback interface
void midi_ctrl_decoder_set_event_handler(struct midi_ctrl_decoder *dec,
        void (*handler)(struct audio_decoder *, int, int *), u32 maigc);

#endif /*midi_ctrl_DECODER_H*/

