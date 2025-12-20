#include "audio_dec_midi_ctrl.h"

#if AUDIO_MIDI_CTRL_CONFIG
/*
 *If you encounter lag when pressing multiple keys at the same time or pressing a key repeatedly and quickly.
 *Processing method: 1. Reduce the number of simultaneous sounds MIDI_KEY_NUM
 *2. Increase the baud rate of the external flash (60M, 90M), and adjust the spi read line width to 2-wire mode or 4-wire
 *3. Increase the system clock
 * */
extern struct audio_dac_hdl dac_hdl;

#define MIDI_KEY_NUM  (18)//(How many keys are supported to sound simultaneously (1~18), the larger the number, the larger the clock required)

const u16 midi_samplerate_tab[9] = {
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

struct _midi_obj {
    u8 channel;
    u32 sample_rate;
    u32 id;				// Unique identifier, random value
    u32 start : 1;		// Decoding
    char *path;         //Sound file path
    struct audio_res_wait wait;		// resource wait handle
    struct midi_ctrl_decoder midi_ctrl_dec;
    struct audio_mixer_ch mix_ch;	// overlay handle
    struct audio_stream *stream;		// audio stream
};

struct _midi_obj *midi_ctrl_dec_hdl = NULL;

void midi_ctrl_ioctrl(u32 cmd, void *priv);
/*----------------------------------------------------------------------------*/
/**@brief midi ctrl decoding release
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_dec_relaese()
{
    if (midi_ctrl_dec_hdl) {
        audio_decoder_task_del_wait(&decode_task, &midi_ctrl_dec_hdl->wait);
        clock_remove(DEC_MIDI_CLK);
        local_irq_disable();
        free(midi_ctrl_dec_hdl);
        midi_ctrl_dec_hdl = NULL;
        local_irq_enable();
    }
}

/*----------------------------------------------------------------------------*/
/**@brief midi sound file acquisition
   @param
   @return
   @note internal call
*/
/*----------------------------------------------------------------------------*/
static int midi_get_cfg_addr(u8 **addr)
{
    if (!midi_ctrl_dec_hdl) {
        return -1;
    }

#ifndef CONFIG_MIDI_DEC_ADDR
    //The sound files can be stored in external memory cards or plug-in flash. The SDK uses this method by default.
    /* FILE *file = fopen("storage/sd0/C/MIDI.bin\0", "r"); */
    FILE  *file = fopen(midi_ctrl_dec_hdl->path, "r");

    /* FILE  *file = fopen(SDFILE_RES_ROOT_PATH"MIDI.bin\0", "r"); */
    if (!file) {
        log_e("MIDI.bin open err\n");
        return -1;
    }
    *addr = (u8 *)file;
    log_i("midi_file %x\n", file);
#else
    //Sound files are only supported in the built-in flash
    /* FILE *file = fopen(SDFILE_RES_ROOT_PATH"MIDI.bin\0", "r"); */
    FILE  *file = fopen(midi_ctrl_dec_hdl->path, "r");
    if (!file) {
        log_e("MIDI.bin open err\n");
        return -1;
    }

    struct vfs_attr attr = {0};
    fget_attrs(file, &attr);
    *addr = (u8 *)attr.sclust;
    fclose(file);
#endif

    return 0;
}



/*----------------------------------------------------------------------------*/
/**@brief midi sound file reading
   @param
   @return
   @note internal call
*/
/*----------------------------------------------------------------------------*/
static int midi_fread(void *file, void *buf, u32 len)
{
#ifndef CONFIG_MIDI_DEC_ADDR
    FILE *hd = (FILE *)file;
    if (hd) {
        len = fread(hd, buf, len);
    }
#endif
    return len;
}
/*----------------------------------------------------------------------------*/
/**@brief midi tone file seek
   @param
   @return
   @note internal call
*/
/*----------------------------------------------------------------------------*/
static int midi_fseek(void *file, u32 offset, int seek_mode)
{
#ifndef CONFIG_MIDI_DEC_ADDR
    FILE *hd = (FILE *)file;
    if (hd) {
        fseek(hd, offset, seek_mode);
    }
#endif
    return 0;
}
/*----------------------------------------------------------------------------*/
/**@brief midi ctrl initialization function, which is called by the library
   @param parameter return address
   @return 0
   @note This function is a weakly defined function and the definition cannot be modified.
*/
/*----------------------------------------------------------------------------*/
int midi_ctrl_init(void *info)
{
    if (!midi_ctrl_dec_hdl) {
        return -1;
    }
    u8 *cache_addr;
    if (midi_get_cfg_addr(&cache_addr)) {
        return -1;
    }
    midi_ctrl_open_parm *parm = (midi_ctrl_open_parm *)info;
    parm->ctrl_parm.tempo = 1024;//Decoding will change the playback speed, 1024 is the normal value
    parm->ctrl_parm.track_num = 1;//The maximum number of audio tracks supported is 0~15

    parm->sample_rate = midi_ctrl_dec_hdl->midi_ctrl_dec.sample_rate;//midi_samplerate_tab[5];
    parm->cfg_parm.player_t = MIDI_KEY_NUM; //(How many keys are supported to sound at the same time, user can modify)
    parm->cfg_parm.spi_pos = (unsigned int)cache_addr;
    parm->cfg_parm.fread = midi_fread;
    parm->cfg_parm.fseek = midi_fseek;

    for (int i = 0; i < ARRAY_SIZE(midi_samplerate_tab); i++) {
        if (parm->sample_rate == midi_samplerate_tab[i]) {
            parm->cfg_parm.sample_rate = i;
            break;
        }
    }
    return 0;
}
/*----------------------------------------------------------------------------*/
/**@brief midi ctrl sound file close
   @param
   @return
   @note This function is called when midi is closed. This function is a weakly defined function and the definition cannot be modified.
*/
/*----------------------------------------------------------------------------*/
int midi_ctrl_uninit(void *priv)
{
#ifndef CONFIG_MIDI_DEC_ADDR
    if (priv) {
        fclose((FILE *)priv);
        priv = NULL;
    }
#endif
    return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief instrument update
   @param prog:instrument number
   @param trk_num: audio track (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_set_porg(u8 prog, u8 trk_num)
{
    struct set_prog_parm parm = {0};
    parm.prog = prog;
    parm.trk_num = trk_num;
    midi_ctrl_ioctrl(MIDI_CTRL_SET_PROG, &parm);
}

/*----------------------------------------------------------------------------*/
/**@brief key pressed
   @param nkey: key sequence number (0~127)
   @param nvel: key strength (0~127)
   @param chn: channel (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_note_on(u8 nkey, u8 nvel, u8 chn)
{
    struct note_on_parm parm = {0};
    parm.nkey = nkey;
    parm.nvel = nvel;
    parm.chn = chn;
    midi_ctrl_ioctrl(MIDI_CTRL_NOTE_ON, &parm);
}
/*----------------------------------------------------------------------------*/
/**@brief Release the button
   @param nkey: key sequence number (0~127)
   @param chn: channel (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_note_off(u8 nkey, u8 chn)
{
    struct note_off_parm parm = {0};
    parm.nkey = nkey;
    parm.chn = chn;
    midi_ctrl_ioctrl(MIDI_CTRL_NOTE_OFF, &parm);
}
/*----------------------------------------------------------------------------*/
/**@brief midi configuration interface
   @param cmd: command
   @param priv: structure corresponding to cmd
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_confing(u32 cmd, void *priv)
{
    midi_ctrl_ioctrl(cmd, priv);
}

/*----------------------------------------------------------------------------*/
/**@brief midi keyboard Set the attenuation coefficient of the note sound when the key is pressed
   @param obj: control handle
   @param samp:corresponds to samplerate_tab coordinates
   @return
   @note The lower 11 bits are used to adjust the attenuation coefficient. The smaller the value, the faster the attenuation. 1024 is the default value, range: 0~1024
            Greater than 11bit is the delay coefficient. For the length of the end of the section, the larger the value, the longer the rad. 0 is the default value, 31 is extended by 1s, range: 0~31 (the delay coefficient is invalid)
   @example midi_ctrl_confing_set_melody_decay((attenuation coefficient&0x7fff) | (delay coefficient&0x1f <<11));
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_confing_set_melody_decay(u16 val)
{
    u32 cmd = CMD_MIDI_CTRL_TEMPO;
    MIDI_PLAY_CTRL_TEMPO tempo = {0};
    tempo.decay_val = val;
    tempo.tempo_val = 1024;//Just set it to fixed 1024
    midi_ctrl_confing(cmd, (void *)&tempo);
}
/*----------------------------------------------------------------------------*/
/**@brief pitch bend wheel configuration
   @param pitch_val: pitch bend wheel value, 1 -65535; 256 is a normal value, which has an effect on pitch
   @param chn: channel (0~15)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_pitch_bend(u16 pitch_val, u8 chn)
{
    struct pitch_bend_parm parm = {0};
    parm.pitch_val = pitch_val;
    parm.chn = chn;
    midi_ctrl_ioctrl(MIDI_CTRL_PITCH_BEND, &parm);
}



/*----------------------------------------------------------------------------*/
/**@brief midi ctrl decoding data stream activation
   @param *p: private handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void midi_ctrl_dec_out_stream_resume(void *p)
{
    struct _midi_obj *dec = p;
#if FILE_DEC_USE_OUT_TASK
    if (dec->midi_ctrl_dec.dec_no_out_sound == 0) {
        audio_decoder_resume_out_task(&dec->midi_ctrl_dec.decoder);
        return ;
    }
#endif
    audio_decoder_resume(&dec->midi_ctrl_dec.decoder);
}


/*----------------------------------------------------------------------------*/
/**@brief midi ctrl decoding event processing
   @param *decoder: decoder handle
   @param argc: number of parameters
   @param *argv: parameter
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void midi_ctrl_dec_event_handler(struct audio_decoder *decoder, int argc, int *argv)
{
    switch (argv[0]) {
    case AUDIO_DEC_EVENT_END:
        if (!midi_ctrl_dec_hdl) {
            log_i("midi_ctrl_dec_hdl handle err ");
            break;
        }

        if (midi_ctrl_dec_hdl->id != argv[1]) {
            log_w("midi_ctrl_dec_hdl id err : 0x%x, 0x%x \n", midi_ctrl_dec_hdl->id, argv[1]);
            break;
        }

        midi_ctrl_dec_close();
        //audio_decoder_resume_all(&decode_task);
        break;
    }
}
/*----------------------------------------------------------------------------*/
/**@brief midi ctrl decoding starts
   @param
   @return 0: success
   @return non-0: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int midi_ctrl_dec_start()
{
    int err;
    struct _midi_obj *dec = midi_ctrl_dec_hdl;

    struct audio_mixer *p_mixer = &mixer;

    if (!dec) {
        return -EINVAL;
    }

    log_i("midi_ctrl dec start: in\n");
// Open midi ctrl decoder
    err = midi_ctrl_decoder_open(&dec->midi_ctrl_dec, &decode_task);
    if (err) {
        goto __err1;
    }

    midi_ctrl_decoder_set_event_handler(&dec->midi_ctrl_dec, midi_ctrl_dec_event_handler, dec->id);

// Set up overlay functionality
    audio_mixer_ch_open_head(&dec->mix_ch, p_mixer);
    audio_mixer_ch_set_src(&dec->mix_ch, 1, 0);

#if FILE_DEC_USE_OUT_TASK
    if (dec->midi_ctrl_dec.dec_no_out_sound == 0) {
        audio_decoder_out_task_ch_enable(&dec->midi_ctrl_dec.decoder);
    }
#endif


// Data stream concatenation
    struct audio_stream_entry *entries[8] = {NULL};
    u8 entry_cnt = 0;

    entries[entry_cnt++] = &dec->midi_ctrl_dec.decoder.entry;
    entries[entry_cnt++] = &dec->mix_ch.entry;

    // Create a data flow and connect all nodes

    dec->stream = audio_stream_open(dec, midi_ctrl_dec_out_stream_resume);
    audio_stream_add_list(dec->stream, entries, entry_cnt);

// Set audio output volume
    audio_output_set_start_volume(APP_AUDIO_STATE_MUSIC);
// set clock
    clock_set_cur();

    // Start decoding
    dec->midi_ctrl_dec.status = FILE_DEC_STATUS_PLAY;
    err = audio_decoder_start(&dec->midi_ctrl_dec.decoder);
    dec->start = 1;
    if (err) {
        goto __err3;
    }
    return 0;
__err3:
    audio_mixer_ch_close(&dec->mix_ch);

    midi_ctrl_decoder_close(&dec->midi_ctrl_dec);

    if (dec->stream) {
        audio_stream_close(dec->stream);
        dec->stream = NULL;
    }
__err1:
    log_w(" start err close\n");
    midi_ctrl_dec_relaese();
    return -1;
}
/*----------------------------------------------------------------------------*/
/**@brief midi ctrl decoding off
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void __midi_ctrl_dec_close(void)
{
    if (midi_ctrl_dec_hdl && midi_ctrl_dec_hdl->start) {
        midi_ctrl_dec_hdl->start = 0;

        midi_ctrl_decoder_close(&midi_ctrl_dec_hdl->midi_ctrl_dec);

        audio_mixer_ch_close(&midi_ctrl_dec_hdl->mix_ch);

        // Close each node first, and finally close the data stream.
        if (midi_ctrl_dec_hdl->stream) {
            audio_stream_close(midi_ctrl_dec_hdl->stream);
            midi_ctrl_dec_hdl->stream = NULL;
        }

    }
}


/*----------------------------------------------------------------------------*/
/**@brief Turn off midi ctrl decoding
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_dec_close(void)
{
    if (!midi_ctrl_dec_hdl) {
        return;
    }
    __midi_ctrl_dec_close();
    midi_ctrl_dec_relaese();
    clock_set_cur();
    log_i("midi ctrl dec close \n\n ");
}

/*----------------------------------------------------------------------------*/
/**@brief midi ctrl decoding resource waiting
   @param *wait: handle
   @param event: event
   @return 0: success
   @note is used for multi-decoding interrupt processing
*/
/*----------------------------------------------------------------------------*/
static void __midi_ctrl_dec_close(void);
static int midi_ctrl_wait_res_handler(struct audio_res_wait *wait, int event)
{
    int err = 0;
    log_i("midi_ctrl_wait_res_handler, event:%d\n", event);
    if (event == AUDIO_RES_GET) {
        // Start decoding
        err = midi_ctrl_dec_start();
    } else if (event == AUDIO_RES_PUT) {
        // interrupted
        __midi_ctrl_dec_close();
    }

    return err;
}

/*----------------------------------------------------------------------------*/
/**@brief Open midi ctrl decoding
   @param sample_rate: sampling rate
   @param *path: sound file path
   @return 0: success
   @return non-0: failure
   @note
*/
/*----------------------------------------------------------------------------*/
int midi_ctrl_dec_open(u32 sample_rate, char *path)
{
    int err = 0;
    int i = 0;
    struct _midi_obj *dec;
    dec = zalloc(sizeof(*dec));
    if (!dec) {
        return -ENOMEM;
    }
    midi_ctrl_dec_hdl = dec;
    dec->id = rand32();
    dec->path = path;

    dec->midi_ctrl_dec.ch_num = 2;

    dec->midi_ctrl_dec.output_ch_num = audio_output_channel_num();
    dec->midi_ctrl_dec.output_ch_type = audio_output_channel_type();
#if TCFG_MIC_EFFECT_ENABLE
    dec->midi_ctrl_dec.sample_rate = MIC_EFFECT_SAMPLERATE;
#else
    for (i = 0; i < ARRAY_SIZE(midi_samplerate_tab); i++) {
        if (sample_rate == midi_samplerate_tab[i]) {
            dec->midi_ctrl_dec.sample_rate = midi_samplerate_tab[i];
            break;
        }
    }
    if (i >= ARRAY_SIZE(midi_samplerate_tab)) {
        dec->midi_ctrl_dec.sample_rate = 16000;
        log_e("midi sample_rate check err ,will set default 16000 Hz\n");
    }
#endif
    dec->wait.priority = 2;
    dec->wait.preemption = 0;
    dec->wait.snatch_same_prio = 1;
    /* dec->wait.protect = 1; */
    dec->wait.handler = midi_ctrl_wait_res_handler;
    clock_add(DEC_MIDI_CLK);


    err = audio_decoder_task_add_wait(&decode_task, &dec->wait);
    return err;
}
/*----------------------------------------------------------------------------*/
/**@brief midi ctrl control function
	@param cmd:
			 MIDI_CTRL_NOTE_ON,     //When the button is pressed, the parameter structure corresponds to struct note_on_parm
			 MIDI_CTRL_NOTE_OFF,    //Release the button, the parameter structure corresponds to struct note_off_parm
			 MIDI_CTRL_SET_PROG,    //Change the instrument, the parameter structure corresponds to struct set_prog_parm
			 MIDI_CTRL_PITCH_BEND,  //Pitch bend wheel, parameter structure corresponds to struct pitch_bend_parm
		     CMD_MIDI_CTRL_TEMPO,    //Change the rhythm, the parameter structure corresponds to MIDI_PLAY_CTRL_TEMPO
   @param priv: Parameter address corresponding to cmd
   @return 0
   @note midi decoding control routine
*/
/*----------------------------------------------------------------------------*/
void midi_ctrl_ioctrl(u32 cmd, void *priv)
{
    struct _midi_obj *dec = midi_ctrl_dec_hdl;
    if (!dec) {
        log_e("midi ctrl dec NULL\n");
        return ;
    }

    log_i("midi ctrl cmd %x", cmd);
    audio_decoder_ioctrl(&dec->midi_ctrl_dec.decoder, cmd, priv);
}

#if 0
/*----------------------------------------------------------------------------*/
/**@brief   midi key test sample
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void midi_paly_test(u32 key)
{
    static u8 open_close = 0;
    static u8 change_prog = 0;
    static u8 note_on_off = 0;
    switch (key) {
    case KEY_IR_NUM_0:
        if (!open_close) {
            /*midi_ctrl_dec_open(16000);//Start midi key */
            /*midi_ctrl_dec_open(16000, "storage/sd0/C/MIDI.bin\0");//Start midi key */
            midi_ctrl_dec_open(16000, SDFILE_RES_ROOT_PATH"MIDI.bin\0");//Start midi key

        } else {
            midi_ctrl_dec_close();//Close midi key
        }
        open_close = !open_close;
        break;
    case KEY_IR_NUM_1:
        if (!change_prog) {
            midi_ctrl_set_porg(0, 0);//Set instrument number 0, track 0
        } else {
            midi_ctrl_set_porg(22, 0);//Set instrument No. 22, track 0
        }
        change_prog = !change_prog;
        break;
    case KEY_IR_NUM_2:
        if (!note_on_off) {
            //Simulate buttons 57, 58, 59, 60, 61, 62, press and test with strength 127, channel 0
            midi_ctrl_note_on(57, 127, 0);
            midi_ctrl_note_on(58, 127, 0);
            midi_ctrl_note_on(59, 127, 0);
            midi_ctrl_note_on(60, 127, 0);
            midi_ctrl_note_on(61, 127, 0);
            midi_ctrl_note_on(62, 127, 0);
        } else {
            //Simulate the release test of buttons 57, 58, 59, 60, 61 and 62
            midi_ctrl_note_off(57,  0);
            midi_ctrl_note_off(58,  0);
            midi_ctrl_note_off(59,  0);
            midi_ctrl_note_off(60,  0);
            midi_ctrl_note_off(61,  0);
            midi_ctrl_note_off(62,  0);
        }
        note_on_off = !note_on_off;
        break;
    default:
        break;
    }
}
#endif
#endif
