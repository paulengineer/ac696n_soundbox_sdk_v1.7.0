#include "generic/gpio.h"
#include "asm/includes.h"
#include "system/timer.h"
#include "board_config.h"
#include "record/record.h"
#include "dev_manager.h"
#include "media/audio_base.h"
#include "audio_enc.h"
#include "tone_player.h"
#include "audio_dec.h"
#include "clock_cfg.h"
#ifdef CONFIG_BOARD_AC696X_DEMO
#include "effect_reg.h"


//*------------------------------------------------------------------------------------------*/
/**@brief User-defined recording input example
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
u16 rec_test_timer = 0;
FILE *pcm_file = NULL;
/*Call recorder userdata to enc to input data into the encoder*/
void rec_userinput_sun()
{
    char data2[512];
    fread(pcm_file, data2, 512);
    recorder_userdata_to_enc((s16 *)data2, 512);
}
/*Close the pcm file and close the timer*/
void rec_userinput_del()
{
    if (pcm_file) {
        fclose(pcm_file);
        pcm_file = NULL;
    }
    if (rec_test_timer) {
        sys_timer_del(rec_test_timer);
        rec_test_timer = 0;
    }
}
/*Open the pcm file and start a timer to send the pcm data to the encoder*/
void rec_userinput_init()
{
    pcm_file = fopen(SDFILE_RES_ROOT_PATH"sine.pcm", "r");
    if (pcm_file == NULL) {
        printf("sine.pcm open err\n");
        return;
    }
    rec_test_timer = sys_timer_add(NULL, rec_userinput_sun, 100);
}
//*------------------------------------------------------------------------------------------*/
/**@brief file recording interface
   @param
   @return
   @note 1.
*/
/*----------------------------------------------------------------------------*/
void record_file_start(void)
{
    struct record_file_fmt fmt = {0};
    //char *logo = dev_manager_get_logo(dev_manager_find_active(0));//Recording device
    char logo[] = {"sd0"};
    char folder[] = {"JL_REC"};        //Recording folder name
    char filename[] = {"REC_TEST"};     //The recording file name does not need to be added with a suffix. The recording interface will add a suffix according to the encoding format.

    fmt.dev = logo;
    fmt.folder = folder;
    fmt.filename = filename;
    fmt.coding_type = AUDIO_CODING_MP3; //Coding format: AUDIO_CODING_WAV, AUDIO_CODING_MP3
    fmt.channel = 1;                    //Number of channels: 1: Mono 2: Dual channel
    fmt.sample_rate = 16000;            //Sampling rate: 8000, 16000, 32000, 44100
    fmt.cut_head_time = 300;            //Heading time of recording file, unit: ms
    fmt.cut_tail_time = 300;            //Tail-off time of recording file, unit: ms
    fmt.limit_size = 3000;              //Minimum limit on recording file size, unit: byte
    fmt.gain = 8;
    fmt.source = ENCODE_SOURCE_MIC;     //Recording input source: ENCODE_SOURCE_MIC, ENCODE_SOURCE_LINE0_LR, ENCODE_SOURCE_USER

    int ret = recorder_encode_start(&fmt);

    if (fmt.source == ENCODE_SOURCE_USER) {
        rec_userinput_init();//Initialize custom recording source
    }
}

#endif
