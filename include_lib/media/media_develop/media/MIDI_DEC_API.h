
#ifndef MIDI_DEC_API_h__
#define MIDI_DEC_API_h__


#define  test_or32_midi_n     0
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

typedef struct _MIDI_CONFIG_PARM_ {

    unsigned int spi_pos;
    unsigned char sample_rate;//Numbers 0~8, sampling rates correspond to 48000, 44100, 32000, 24000, 22050, 16000, 12000, 11025, 8000
    short player_t;//The maximum playback track is 0 -18. If the setting exceeds 18, it will be forced to 18 (how many keys are supported to sound at the same time)

    int(*fread)(void *file, void *buf, u32 len);
    int(*fseek)(void *file, u32 offset, int seek_mode);
} MIDI_CONFIG_PARM;



#define  VOL_Norm_Bit                12

#define  CTRL_CHANNEL_NUM             16

typedef struct _EX_CH_VOL_PARM_ {
    unsigned short  cc_vol[CTRL_CHANNEL_NUM];                 //The volume of 16 channels <=>8192 is equal to the original volume
} EX_CH_VOL_PARM;


typedef  struct _EX_INFO_STRUCT_ {
    void *priv;
    u32(*mark_trigger)(void *priv, u8 *val, u8 len);
} EX_INFO_STRUCT;


typedef  struct _EX_TmDIV_STRUCT_ {
    void *priv;
    u32(*timeDiv_trigger)(void *priv);
} EX_TmDIV_STRUCT;

typedef  struct _EX_BeatTrig_STRUCT_ {
    void *priv;
    u32(*beat_trigger)(void *priv, u8 val1, u8 val2);
} EX_BeatTrig_STRUCT;

typedef  struct _EX_MELODY_STRUCT_ {
    void *priv;
    u32(*melody_trigger)(void *priv, u8 key, u8 vel);
} EX_MELODY_STRUCT;

#define  CMD_MODE4_PLAY_END          0x09

enum {
    CMD_MIDI_SEEK_BACK_N = 0x00,      //Section callback, parameter structure corresponds to MIDI_SEEK_BACK_STRUCT
    CMD_MIDI_SET_CHN_PROG,            //Change the instrument, the parameter structure corresponds to MIDI_PROG_CTRL_STRUCT
    CMD_MIDI_CTRL_TEMPO,              //Change the tempo, the parameter structure corresponds to MIDI_PLAY_CTRL_TEMPO
    CMD_MIDI_GOON,                    //Use one key and one note to continue playing, and the parameter is empty.
    CMD_MIDI_CTRL_MODE,               //Change mode, parameter structure corresponds to MIDI_PLAY_CTRL_MO
    CMD_MIDI_SET_SWITCH,              //Configure the switch to enable, whether to replace the instrument, use external volume, the parameters correspond to MIDI_SET_SWITCH
    CMD_MIDI_SET_EX_VOL,              //Set the external channel volume, the parameter structure corresponds to EX_CH_VOL_PARM
    CMD_INIT_CONFIG                   //Initialize the silver table, the synthesized sampling rate, and the parameter structure corresponds to MIDI_INIT_STRUCT
};

enum {
    //CMD_MIDI_CTRL_MODE_0 =0X00, //default mode
    CMD_MIDI_CTRL_MODE_1 = 0X01,			// one key one note
    CMD_MIDI_CTRL_MODE_2,
    CMD_MIDI_CTRL_MODE_W2S                   //external sound source
};



typedef  struct _MIDI_PLAY_CTRL_MODE_ {
    u8 mode;
} MIDI_PLAY_CTRL_MODE;

typedef  struct _MIDI_PLAY_CTRL_TEMPO_ {
    u16 tempo_val;//It’s amplified by 10 bits
    u16 decay_val;             //1024 decay_val actually works, amplifying 10 bits
    u32 mute_threshold;//It’s amplified by 29 bits
} MIDI_PLAY_CTRL_TEMPO;



typedef struct _MIDI_CHNNEL_CTRL_STRUCT_ {
    u8 chn;//If the main track is set to be greater than or equal to 17, it means that the main track is not set.
} MIDI_CHNNEL_CTRL_STRUCT;

typedef struct _MIDI_PROG_CTRL_STRUCT_ {
    u8 prog;
    u8 replace_mode;         //replace_mode==1 means replacing all channels; otherwise, replacing the main channel
    u16 ex_vol;              //1024 is the same as the original size, and the change is (ex_vol/1024) times the original size. ex_vol is enlarged by 10 bits.
} MIDI_PROG_CTRL_STRUCT;

typedef struct _MIDI_SEEK_BACK_STRUCT_ {
    s8 seek_back_n;
} MIDI_SEEK_BACK_STRUCT;


#define MAX_WORD   10

typedef struct _MIDI_W2S_STRUCT_ {
    unsigned int word_cnt;                           //how many words
    unsigned int data_pos[MAX_WORD + 1];               //Data starting position
    unsigned int data_len[MAX_WORD + 1];               //Data length
    unsigned short *rec_data;
    char key_diff;
} MIDI_W2S_STRUCT;

typedef enum {
    MARK_ENABLE = 0x0001,                  //Mark callback enablement
    MELODY_ENABLE = 0x0002,                //Enabling Melody callback
    TIM_DIV_ENABLE = 0x0004,               //Enable section callback
    MUTE_ENABLE = 0x0008,                  //Mute live decoding enable
    SAVE_DIV_ENBALE = 0x0010,               //Enable section saving
    EX_VOL_ENABLE = 0x0020,                 //External volume control enabled
    SET_PROG_ENABLE = 0x0040,               //The main track is set to Fixed Instrument Enable
    MELODY_PLAY_ENABLE = 0x0080,             //Main track playback enable
    BEAT_TRIG_ENABLE = 0x0100                //Enable callback per beat
} MIDI_SET_SWITCH;


typedef struct _MIDI_INIT_STRUCT_ {
    MIDI_CONFIG_PARM init_info;               //Initialization parameters
    MIDI_PLAY_CTRL_MODE mode_info;            //control mode
    MIDI_PLAY_CTRL_TEMPO  tempo_info;         //rhythm parameters
    EX_CH_VOL_PARM  vol_info;                 //external volume control
    MIDI_PROG_CTRL_STRUCT prog_info;          //Main track instrument parameters
    MIDI_CHNNEL_CTRL_STRUCT  mainTrack_info;  //Main track setting parameters
    EX_INFO_STRUCT  mark_info;                //Mark callback function
    EX_MELODY_STRUCT moledy_info;             //Melody callback function
    EX_TmDIV_STRUCT  tmDiv_info;              //Section callback parameters
    EX_BeatTrig_STRUCT beat_info;             //Callback parameters for each beat
#if 1
    MIDI_W2S_STRUCT    w2s_info;
#endif
    u32   switch_info;              //Initialize some enable bits, default to 0
} MIDI_INIT_STRUCT;


#if 0
The plug-in flash baud runs 40M, and the midi reading decoding is 110M.
The plug-in flash baud runs 60M, and the midi reading decoding is 80M.
// midi sampling rate table sample_rate 0 corresponds to 48000, 4 corresponds to 22050, the greater the sampling rate, the greater the mips consumption
const int smpl_rate_tab[9] = {
    48000,
    44100,
    32000,
    24000,
    22050,
    16000,
    12000,
    11025,
    8000
};

int swtic_cc = MARK_ENABLE | MELODY_ENABLE;
audio_decoder_ioctrl(hdl, CMD_MIDI_SET_SWITCH, &swtic_cc);        //The calling interface is the same as other decoders, but this function needs to be called


#endif

#endif // MIDI_DEC_API_h__


