#include "system/includes.h"
#include "media/includes.h"
#include "app_config.h"
#include "app_online_cfg.h"
/* #include "audio_drc.h" */
/* #include "audio_reverb.h" */
#include "clock_cfg.h"
#include "audio_config.h"
#include "storage_dev/storage_dev.h"
#include "loud_speaker.h"
#include "audio_dec.h"
#include "audio_enc.h"
#include "media/pcm_decoder.h"
#include "media/audio_howling.h"
#include "media/audio_voice_changer.h"
#include "media/audio_echo_reverb.h"
#define LOG_TAG     "[APP-SPEAKER]"
#define LOG_ERROR_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#include "debug.h"

#define ECHO_ENABLE    			    0 //Karaoke reverb
#define HOWLING_ENABLE    			0 //Howling suppression
#define PITCH_ENABLE    			0 //Change voice

// Mic sampling rate If there is a situation that is equivalent to mic recording/usb mic, the sampling rate must be consistent
#define LOUND_SPEAKER_MIC_SAMPLE_RATE  44100


//The simple amplifier function uses the decoding data process to connect the mic data to the mix, and can output the data to DAC/FM/IIS, etc. (The reverb in mic_effect.c can only be output to DAC)
// Can be used for mic to dac testing/mic reverb data to fm/iis output function
//
#if 0
There are more than 10000 characters with translation, please reduce the translation content.
#endif /*TCFG_LOUDSPEAKER_ENABLE*/

