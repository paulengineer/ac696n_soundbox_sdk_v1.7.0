/*********************************************************************************************
    *Filename: lib_driver_config.c

    *Description: Optimized Code & RAM (compilation optimization configuration)

    *Author: Bingquan

    *Email: caibingquan@zh-jieli.com

    *Last modified : 2019-03-18 14:58

    *Copyright:(c)JIELI 2011-2019 @ , All Rights Reserved.
*********************************************************************************************/
#include "app_config.h"
#include "system/includes.h"
#include "audio_config.h"
#include "media/includes.h"


#if (TCFG_AUDIO_DECODER_OCCUPY_TRACE)
const u8 audio_decoder_occupy_trace_enable = 1;
const u8 audio_decoder_occupy_trace_dump = 0;
#else
const u8 audio_decoder_occupy_trace_enable = 0;
const u8 audio_decoder_occupy_trace_dump = 0;
#endif/*Tcfg audio decoder occupy trace*/


/*************************************************************************************************/
const int config_audio_eq_en = 0
#if TCFG_EQ_ENABLE
                               | EQ_EN         //Eq enable
#if TCFG_EQ_ONLINE_ENABLE
                               | EQ_ONLINE_EN  //Online debugging enabled
                               | EQ_ONLINE_FILE_SAVE //Eq online debugging saved to vm enable
#endif/*Tcfg audio out eq enable*/
#if TCFG_USE_EQ_FILE
                               | EQ_FILE_EN   //Effect of using eq_cfg_hw.bin file
                               //|EQ_FILE_SWITCH_EN //Enable eq_cfg_hw.bin multi-file switching, corresponding to the old version of config_audio_eq_file_sw_en
#endif/*Tcfg use eq file*/
#if TCFG_AUDIO_OUT_EQ_ENABLE
                               | EQ_HIGH_BASS_EN //Enable treble and bass interface
                               | EQ_HIGH_BASS_FADE_EN  //The treble and bass interface data update uses fade-in and fade-out, and is used in conjunction with config audio eq fade step.
#endif/*Tcfg audio out eq enable*/
#if (RCSP_ADV_EN)&&(JL_EARPHONE_APP_EN)&&(TCFG_DRC_ENABLE == 0)
                               /* |Eq filter coeff limiter zero one */
#endif
#ifndef CONFIG_SOUNDBOX_FLASH_256K
                               | EQ_HW_UPDATE_COEFF_ONLY_EN
                               | EQ_HW_LR_ALONE
#endif/* Config soundbox flash 256 k */
#if defined(EQ_CORE_V1) && TCFG_DRC_ENABLE
                               | EQ_SUPPORT_MULIT_CHANNEL_EN //Whether eq supports multi-channel (3~8) Open: Supported Otherwise: Only supports 1~2 channels*/
                               | EQ_HW_CROSSOVER_TYPE0_EN //Hardware divider is dequeued using serial in sequence
                               //|EQ_HW_CROSSOVER_TYPE1_EN //The hardware frequency divider uses the block output method, which will increase mem (this method only supports mono channel processing)
#endif/*(EQ_CORE_V1) && TCFG_DRC_ENABLE*/
#if defined(TCFG_EQ_DIVIDE_ENABLE) && TCFG_EQ_DIVIDE_ENABLE
                               | EQ_LR_DIVIDE_EN
#endif/*Tcfg eq divide enable*/
                               | EQ_SUPPORT_32BIT_SYNC_EN //32bit synchronization mode eq is enabled. After eq lite en, this macro needs to be enabled.
                               | EQ_DRC_PROCESS_SPLIT

#if defined(EQ_LITE_CODE) && EQ_LITE_CODE
                               | EQ_LITE_VER_EN //Does not support asynchronous, does not support the default effect switching interface, only supports file parsing
#if TCFG_DRC_ENABLE
                               | EQ_SUPPORT_32BIT_SYNC_EN //32bit synchronization mode eq is enabled. After eq lite en, this macro needs to be enabled.
#endif/*Tcfg drc enable*/
#endif/* Eq lite code */
#if defined(SOUND_TRACK_2_P_X_CH_CONFIG) &&SOUND_TRACK_2_P_X_CH_CONFIG
                               | EQ_SUPPORT_32BIT_SYNC_EN //32bit synchronization mode eq enable
#endif

                               //|Eq filter coeff fade en//Default coefficient switching update uses fade in and out
#endif/* Tcfg eq enable */
                               | 0; //End

const float config_audio_eq_fade_step = 0.1f;//Playing high and low bass gain adjustment steps

const int const_eq_debug = 0;
const int AUDIO_EQ_CLEAR_MEM_BY_MUTE_TIME_MS = 0;//300 //How long to mute continuously before clearing EQ MEM
const int AUDIO_EQ_CLEAR_MEM_BY_MUTE_LIMIT = 0; //Silence judgment threshold

const int config_audio_drc_en = 0
#if TCFG_DRC_ENABLE
                                | DRC_EN  //Drc enable
                                | WDRC_TYPE_EN
                                /* |DRC_COMPRESSOF_DIS //Turn off the compressor */
                                /* |DRC_NBAND_DIS //Turn off the multi-band compressor, turn off the multi-band limiter */
#endif
                                | 0; //end
/*************************************************************************************************/
#if TCFG_MIC_EFFECT_ENABLE
const int config_audio_dac_mix_enable = 1;
#else
const int config_audio_dac_mix_enable = 0;
#endif

const int config_audio_dac_noisefloor_optimize_enable = 0;

#ifdef CONFIG_SOUNDBOX_FLASH_256K
// Mixer module is enabled. Disabling it will turn off most functions, and mix will be pass-through.
const int config_mixer_en = 0;
// Mixer variable sampling enable
const int config_mixer_src_en = 0;

// Audio decoding resource overlay function is enabled. Disabled. If overlay mode is configured, it will be changed to preemption mode.
const int config_audio_dec_wait_protect_en = 0;

// Audio data stream branch function is enabled.
const int config_audio_stream_frame_copy_en = 0;

// The audio dec app calls mixer related functions to control. After closing, the upper layer needs to set the output node of the data flow.
const int audio_dec_app_mix_en = 0;

#else

// Mixer module is enabled. Disabling it will turn off most functions, and mix will be pass-through.
const int config_mixer_en = 1;
// Mixer variable sampling enable
const int config_mixer_src_en = 1;

// Audio decoding resource overlay function is enabled. Disabled. If overlay mode is configured, it will be changed to preemption mode.
const int config_audio_dec_wait_protect_en = 1;

// Audio data stream branch function is enabled.
const int config_audio_stream_frame_copy_en = 1;

// The audio dec app calls mixer related functions to control. After closing, the upper layer needs to set the output node of the data flow.
const int audio_dec_app_mix_en = 1;

#endif

//Wts decoding supports selectable sampling rate, which can be opened at the same time or separately.
const  int  silk_fsN_enable = 1;   //Support 8 12k sampling rate
const  int  silk_fsW_enable = 1;  //Support 16 24k sampling rate

// Audio data stream branch cbuf size control
#if RECORDER_MIX_EN
const int config_audio_stream_frame_copy_cbuf_min = 1024;//Add flow control buf to avoid outputting small buf data multiple times, which affects efficiency.
#else
const int config_audio_stream_frame_copy_cbuf_min = 128;
#endif
const int config_audio_stream_frame_copy_cbuf_max = 1024;

#if RECORDER_MIX_EN
// Timeout waiting for other decoding unactive steps to complete
const int config_audio_dec_unactive_to = 50;
// Audio data stream ioctrl enable
const int config_audio_stream_frame_ioctrl_en = 1;
#else
// Timeout waiting for other decoding unactive steps to complete
const int config_audio_dec_unactive_to = 0;
// Audio data stream ioctrl enable
const int config_audio_stream_frame_ioctrl_en = 0;
#endif

#if TCFG_TONE2TWS_ENABLE

// audio dec app tws synchronization enable
const int audio_dec_app_sync_en = 1;

// wma tws decoding control
const int WMA_TWSDEC_EN = 1;

// Wav's maximum supported bit rate, unit kbps
const int WAV_MAX_BITRATEV = (48 * 2 * 12);

#else

// audio dec app tws synchronization enable
const int audio_dec_app_sync_en = 0;

// wma tws decoding control
const int WMA_TWSDEC_EN = 0;

// Wav's maximum supported bit rate, unit kbps
const int WAV_MAX_BITRATEV = (48 * 2 * 32);

#endif


#if TCFG_DEC2TWS_ENABLE || SOUNDCARD_ENABLE || TCFG_MIC_EFFECT_ENABLE || RECORDER_MIX_EN || TCFG_USER_EMITTER_ENABLE

// Decode the output points once, 1 represents 32 pairs of points, n is n*32 pairs of points
// When it exceeds 1, malloc needs to be used for decoding, such as config_mp3_dec_use_malloc=1
#if(CONFIG_CPU_BR25)
const int MP3_OUTPUT_LEN = 4;
const int WMA_OUTPUT_LEN = 4;
#else
const int MP3_OUTPUT_LEN = 4;
const int WMA_OUTPUT_LEN = 4;
#endif

// When the output exceeds 1, if malloc is not used, the corresponding buf needs to be increased.
// You can see the size required by the decoder in printing. Generally, the length of the output increases by 32*2*2 for every 1 increase.
int mp3_mem_ext[(16100 + 3) / 4] SEC(.mp3_mem);
int wma_mem_ext[(23900 + 3) / 4] SEC(.wma_mem);
int wma_mem_tws_ext[(29314 + 3) / 4] SEC(.wma_mem);

#else

// Decode the output points once, 1 represents 32 pairs of points, n is n*32 pairs of points
// When it exceeds 1, malloc needs to be used for decoding, such as config_mp3_dec_use_malloc=1
const int MP3_OUTPUT_LEN = 1;
const int WMA_OUTPUT_LEN = 1;
#endif

// Mixer outputs in separate tasks
#if TCFG_MIXER_CYCLIC_TASK_EN
const int config_mixer_task = 1;
#else
const int config_mixer_task = 0;
#endif

// TWS audio decoding automatically sets the output channel.
// Mono: AUDIO_CH_L/AUDIO_CH_R. Dual channel: AUDIO_CH_DUAL_L/AUDIO_CH_DUAL_R
// After closing, set the output channel according to output_ch_num and output_ch_type/ch_type
const int audio_tws_auto_channel = 1;


// Decoding uses a separate task for output
#if TCFG_AUDIO_DEC_OUT_TASK
const int config_audio_dec_out_task_en = 1;
#else
const int config_audio_dec_out_task_en = 0;
#endif


/*Capacitor saving mic configuration*/
#if TCFG_SUPPORT_MIC_CAPLESS
const u8 const_mic_capless_en = 1;
#else
const u8 const_mic_capless_en = 0;
#endif/*Tcfg support mic capless*/

#if AUDIO_EQUALLOUDNESS_CONFIG
const int const_equall_loundness_en = 1;
#else
const int const_equall_loundness_en = 0;
#endif

#if AUDIO_VBASS_CONFIG
const int const_vbass_en = 1;
#else
const int const_vbass_en = 0;
#endif

#if AUDIO_SURROUND_CONFIG
const int const_surround_en = 1;//|BIT(1);//or up bit1 will enable effect_3d_type2 mips consume 55M ram and occupy 33k
#else
const int const_surround_en = 0;
#endif


// Pcm dual to dual or single() function function control
const int config_pcm_dual_to_dual_or_single_ch = 0xff;//BIT(AUDIO_CHANNEL_DIFF); //Channel enable
const int config_pcm_dual_to_dual_or_single_half_en = 1; // Enable left and right channel superposition except 2



#if TCFG_MEDIA_LIB_USE_MALLOC
const int config_mp3_dec_use_malloc     = 1;
const int config_mp3pick_dec_use_malloc = 1;
const int config_wma_dec_use_malloc     = 1;
const int config_wmapick_dec_use_malloc = 1;
const int config_m4a_dec_use_malloc     = 1;
const int config_m4apick_dec_use_malloc = 1;
const int config_wav_dec_use_malloc     = 1;
const int config_alac_dec_use_malloc    = 1;
const int config_dts_dec_use_malloc     = 1;
const int config_amr_dec_use_malloc     = 1;
const int config_flac_dec_use_malloc    = 1;
const int config_ape_dec_use_malloc     = 1;
const int config_aac_dec_use_malloc     = 1;
const int config_aptx_dec_use_malloc    = 1;
const int config_midi_dec_use_malloc    = 1;
#else
const int config_mp3_dec_use_malloc     = 0;
const int config_mp3pick_dec_use_malloc = 0;
const int config_wma_dec_use_malloc     = 0;
const int config_wmapick_dec_use_malloc = 0;
const int config_m4a_dec_use_malloc     = 0;
const int config_m4apick_dec_use_malloc = 0;
const int config_wav_dec_use_malloc     = 0;
const int config_alac_dec_use_malloc    = 0;
const int config_dts_dec_use_malloc     = 0;
const int config_amr_dec_use_malloc     = 0;
const int config_flac_dec_use_malloc    = 0;
const int config_ape_dec_use_malloc     = 0;
const int config_aac_dec_use_malloc     = 0;
const int config_aptx_dec_use_malloc    = 0;
const int config_midi_dec_use_malloc    = 0;
#endif

enum {
    PLATFORM_FREQSHIFT_CORDIC = 0,
    PLATFORM_FREQSHIFT_CORDICV2 = 1
};

/* Remarks:  */
/* br23/br25/br30/br34/br40 is PLATFORM_FREQSHIFT_CORDIC  */
/* , br36/br28/br27 is PLATFORM_FREQSHIFT_CORDICV2 */
const  int  howling_freshift_PLATFORM = PLATFORM_FREQSHIFT_CORDIC;

const int vc_pitchshift_fastmode_flag        = 1; //Voice changing fast mode enable
const  int  vc_pitchshift_only = 0;
//Voice change library mathematical function version configuration, br23/br25/br30/br34/br40 is platform voicechange cordic, br27/br28/br36 is platform voicechange cordic v2
const  int  voicechange_mathfun_PLATFORM = PLATFORM_FREQSHIFT_CORDIC;
//The fft configuration of the voice changing library, br28 is PLATFORM_VOICECHANGE_FFTV2, br23/br25/br30/br36/br40 is PLATFORM_VOICECHANGE_FFT
const  int  voicechange_fft_PLATFORM = PLATFORM_FREQSHIFT_CORDIC;

const  int  vc_pitchshift_downmode_flag = 0;  //Enable voice changing downsampling processing
const int  VC_KINDO_TVM = 1;       //The meaning is EFFECT_VOICECHANGE_KIN0. Is it another algorithm? 0 means the same as the original one, 1 means use another algorithm.
const  int  howling_freshift_highmode_flag = 0;              //Frequency shift fast mode
const int howling_pitchshift_fastmode_flag   = 1;//Frequency shift howling suppression fast mode enable
const  int RS_FAST_MODE_QUALITY = 2;	//Software variable sampling filter order configuration, ranging from 2 to 8, 8 represents the 16th order variable sampling mode, the speed is positively related to its size

#if TCFG_MIC_EFFECT_ENABLE
const int config_howling_enable_pemafrow_mode = 0;
const int config_howling_enable_trap_mode     = 1;//Notch howling suppression mode enabled
const int config_howling_enable_pitchps_mode  = 1; //Frequency shift howling suppression mode enabled
#else
const int config_howling_enable_pemafrow_mode = 0;
const int config_howling_enable_trap_mode     = 0;//Notch howling suppression mode enabled
const int config_howling_enable_pitchps_mode  = 0; //Frequency shift howling suppression mode enabled
#endif
const  int  ECHO_INT_VAL_OUT = 0;       //  Set to 1: The output of echo is int. The subsequent stage needs to be connected to DRC limiting. The function is not implemented.

#if(CONFIG_CPU_BR25)
const  int DOWN_S_FLAG 				= 0; //Reverb downsampling processing enabled
#else
const  int DOWN_S_FLAG 				= 0; //Reverb downsampling processing enabled
#endif
#if (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DONGLE)
const int config_mp3_enc_use_layer_3	= 1;
#else
const int config_mp3_enc_use_layer_3	= 0;
#endif

#define FAST_FREQ_restrict				0x01 //I’m confused about the frequency limit exceeding 16k [generally beyond the hearing range of the human ear, but the instrument will detect it]
#define FAST_FILTER_restrict			0x02 //Limit the filter length [the side lobes of the sub-band filter increase and the edge is not steep enough]
#define FAST_CHANNEL_restrict			0x04 //Mix the left and right channels and then decode [If it is a song with strong left and right channel independence, the sense of space will be sacrificed, especially if you listen to it with headphones]
const int config_mp3_dec_speed_mode 	=  0;//FAST_FREQ_restrict | FAST_FILTER_restrict | FAST_CHANNEL_restrict; //Set all three switches, which is the fastest decoding mode

// Fast forward and rewind to the end of the file and return the end message
const int config_decoder_ff_fr_end_return_event_end = 0;

const int USE_PREFILT_EN = 1;

/**
 * @brief Log (Verbose/Info/Debug/Warn/Error)
 */
/*-----------------------------------------------------------*/
const char log_tag_const_v_EQ_CFG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(FALSE);
const char log_tag_const_i_EQ_CFG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(FALSE);
const char log_tag_const_d_EQ_CFG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(FALSE);
const char log_tag_const_w_EQ_CFG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_EQ_CFG AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_EQ_CFG_TOOL AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(FALSE);
const char log_tag_const_i_EQ_CFG_TOOL AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(FALSE);
const char log_tag_const_d_EQ_CFG_TOOL AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(FALSE);
const char log_tag_const_w_EQ_CFG_TOOL AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_EQ_CFG_TOOL AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_EQ_APPLY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_EQ_APPLY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_EQ_APPLY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_EQ_APPLY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_EQ_APPLY AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_APP_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_APP_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_APP_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_APP_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_APP_DRC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);


const char log_tag_const_v_EQ AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_EQ AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_EQ AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_EQ AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_EQ AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);


const char log_tag_const_v_VBASS AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_VBASS AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_VBASS AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_VBASS AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_VBASS AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_AUD_ADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AUD_ADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AUD_ADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_AUD_ADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_AUD_ADC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);

const char log_tag_const_v_AUD_DAC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AUD_DAC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AUD_DAC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_AUD_DAC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_AUD_DAC AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);

const char log_tag_const_v_AUD_AUX AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AUD_AUX AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AUD_AUX AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_AUD_AUX AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_AUD_AUX AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);



const char log_tag_const_v_MIXER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_c_MIXER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_MIXER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_MIXER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_MIXER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_AUDIO_STREAM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_c_AUDIO_STREAM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AUDIO_STREAM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AUDIO_STREAM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_AUDIO_STREAM AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_AUDIO_DECODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_c_AUDIO_DECODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AUDIO_DECODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AUDIO_DECODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_AUDIO_DECODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);

const char log_tag_const_v_AUDIO_ENCODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_c_AUDIO_ENCODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AUDIO_ENCODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AUDIO_ENCODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);
const char log_tag_const_e_AUDIO_ENCODER AT(.LOG_TAG_CONST) = CONFIG_DEBUG_LIB(TRUE);



