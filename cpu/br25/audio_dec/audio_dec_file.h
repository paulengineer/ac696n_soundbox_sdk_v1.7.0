
#ifndef _AUDIO_DEC_FILE_H_
#define _AUDIO_DEC_FILE_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "media/file_decoder.h"
#include "system/includes.h"
#include "media/audio_decoder.h"
#include "app_config.h"
#include "music/music_decrypt.h"
#include "music/music_id3.h"
#include "application/audio_vocal_tract_synthesis.h"
#include "application/audio_pitchspeed.h"
#include "media/audio_surround.h"
#include "media/audio_vbass.h"
#include "media/effects_adj.h"
#include "audio_effect/audio_dynamic_eq_demo.h"
#include "audio_effect/audio_eff_default_parm.h"


#define FILE_DEC_REPEAT_EN			0 // Seamless loop playback

#define FILE_DEC_AB_REPEAT_EN		0 // Ab point review

#define FILE_DEC_DEST_PLAY			0 // Play at specified time

#define FILE_DEC_SAVE_FAT_TABLE_EN  1//Seek speeds up and optimizes the sound jam problem of ape/m4a songs.
#define FILE_DEC_SAVE_FAT_TABLE_SIZE	512

enum {
    FILE_DEC_STREAM_CLOSE = 0,
    FILE_DEC_STREAM_OPEN,
};

struct file_dec_hdl {
    struct audio_stream *stream;	// audio stream
    struct file_decoder file_dec;	// File decoding handle
    struct audio_res_wait wait;		// resource wait handle
    struct audio_mixer_ch mix_ch;	// overlay handle
#if AUDIO_SURROUND_CONFIG
    surround_hdl *surround;         //surround sound handler
#endif

#if AUDIO_VBASS_CONFIG
    struct aud_gain_process *vbass_prev_gain;
    NOISEGATE_API_STRUCT *ns_gate;
    vbass_hdl *vbass;               //virtual bass handle
#endif

#if TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    struct audio_eq  *high_bass;
    struct audio_drc *hb_drc;//drc after treble and bass
    struct convert_data *hb_convert;
#endif

    struct audio_eq *eq;    //eq drc handle
    struct audio_drc *drc;    // Drc handle
    struct convert_data *convert;
#if defined(MUSIC_EXT_EQ_AFTER_DRC) && MUSIC_EXT_EQ_AFTER_DRC
    struct audio_eq *ext_eq;    //eq drc handle extended eq
#endif
#if defined(TCFG_DYNAMIC_EQ_ENABLE) && TCFG_DYNAMIC_EQ_ENABLE
    struct audio_eq *eq2;    //eq drc handle
    struct dynamic_eq_hdl *dy_eq;
    struct convert_data *convert2;
#endif
#if defined(TCFG_PHASER_GAIN_AND_CH_SWAP_ENABLE) && TCFG_PHASER_GAIN_AND_CH_SWAP_ENABLE
    struct aud_gain_process *gain;
#endif
    struct audio_dec_breakpoint *dec_bp; // breakpoint
    s_pitchspeed_hdl *p_pitchspeed_hdl; // Variable speed and pitch handle


    u32 id;					// Unique identifier, random value
    void *file;				// file handle
    u32 pick_flag : 1;		// Pick out data frames to send (such as mp3, etc.). It is not output to PCM, and the post-stage cannot be connected to any sound effects processing, etc.
    u32 pcm_enc_flag : 1;	// Pcm is compressed into data frames and sent (such as wav, etc.)
    u32 read_err : 2;		// Reading error 0:no err, 1:fat err, 2:disk err
    u32 ab_repeat_status : 3;	// Ab repeat status
    u32 wait_add : 1;

#if TCFG_DEC_DECRYPT_ENABLE
    CIPHER mply_cipher;		// Decryption play
#endif
#if TCFG_DEC_ID3_V1_ENABLE
    MP3_ID3_OBJ *p_mp3_id3_v1;	// ID3 v1 information
#endif
#if TCFG_DEC_ID3_V2_ENABLE
    MP3_ID3_OBJ *p_mp3_id3_v2;	// ID3 v2 information
#endif

#if FILE_DEC_REPEAT_EN
    u8 repeat_num;			// Number of seamless loops
    struct fixphase_repair_obj repair_buf;	// seamless loop handle
#endif

#if FILE_DEC_SAVE_FAT_TABLE_EN
    u8	*fat_table;
#endif//FILE_DEC_SAVE_FAT_TABLE_EN

    struct audio_dec_breakpoint *bp;	// Breakpoint information

    void *evt_priv;			// Event callback private parameters
    void (*evt_cb)(void *, int argc, int *argv);	// Event callback handle

    void (*stream_handler)(void *priv, int event, struct file_dec_hdl *);	// Data flow setting callback
    void *stream_priv;						// Data flow settings callback private handle

};



struct file_decoder *file_dec_get_file_decoder_hdl(void);

#define file_dec_is_stop()				file_decoder_is_stop(file_dec_get_file_decoder_hdl())
#define file_dec_is_play()				file_decoder_is_play(file_dec_get_file_decoder_hdl())
#define file_dec_is_pause()				file_decoder_is_pause(file_dec_get_file_decoder_hdl())
#define file_dec_pp()				    file_decoder_pp(file_dec_get_file_decoder_hdl())
#define file_dec_FF(x)					file_decoder_FF(file_dec_get_file_decoder_hdl(),x)
#define file_dec_FR(x)					file_decoder_FR(file_dec_get_file_decoder_hdl(),x)
#define file_dec_get_breakpoint(x)		file_decoder_get_breakpoint(file_dec_get_file_decoder_hdl(),x)
#define file_dec_get_total_time()		file_decoder_get_total_time(file_dec_get_file_decoder_hdl())
#define file_dec_get_cur_time()			file_decoder_get_cur_time(file_dec_get_file_decoder_hdl())
#define file_dec_get_decoder_type()		file_decoder_get_decoder_type(file_dec_get_file_decoder_hdl())

// Create a file to decode
int file_dec_create(void *priv, void (*handler)(void *, int argc, int *argv));
// Open file decoding
int file_dec_open(void *file, struct audio_dec_breakpoint *bp);
// Turn off file decoding
void file_dec_close();

// File decoding restarts
int file_dec_restart(int id);
// Push file decoding restart command
int file_dec_push_restart(void);
// Get file dec status
int file_dec_get_status(void);

// Set decoding data stream setting callback interface
void file_dec_set_stream_set_hdl(struct file_dec_hdl *dec,
                                 void (*stream_handler)(void *priv, int event, struct file_dec_hdl *),
                                 void *stream_priv);
// Get file decoding hdl
void *get_file_dec_hdl();

#if (FILE_DEC_AB_REPEAT_EN)
int file_dec_ab_repeat_switch(void);
int file_dec_ab_repeat_close(void);
#else
#define file_dec_ab_repeat_switch()
#define file_dec_ab_repeat_close()
#endif/*FILE_DEC_AB_REPEAT_EN*/

#if (FILE_DEC_DEST_PLAY)
int file_dec_set_start_play(u32 start_time);
int file_dec_set_start_dest_play(u32 start_time, u32 dest_time, u32(*cb)(void *), void *cb_priv);
#else
#define file_dec_set_start_play(a)
#define file_dec_set_start_dest_play(a,b,c,d)
#endif/*FILE_DEC_DEST_PLAY*/

#endif /*TCFG_APP_MUSIC_EN*/

