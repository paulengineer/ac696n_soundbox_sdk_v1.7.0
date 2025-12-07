#include "system/includes.h"
#include "media/includes.h"
#include "tone_player.h"
#include "audio_config.h"
#include "app_main.h"
#include "clock_cfg.h"
#include "audio_dec.h"

//////////////////////////////////////////////////////////////////////////////

static FILE *record_file = NULL;

//////////////////////////////////////////////////////////////////////////////

extern int last_enc_file_path_get(char path[64]);

//////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------------*/
/**@brief Close recording file playback
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void record_file_close(void)
{
    file_dec_close();
    if (record_file) {
        fclose(record_file);
        record_file = NULL;
    }
}

/*----------------------------------------------------------------------------*/
/**@brief Recording playback event callback
   @param *priv: private handle
   @param argc: number of parameters
   @param *argv: parameter
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void record_file_play_evt_handler(void *priv, int argc, int *argv)
{
    /* printf("fun = %s\n", __FUNCTION__); */
    u8 event = (u8)argv[0];
    if (event == AUDIO_DEC_EVENT_END) {
        record_file_close();
    }
}

/*----------------------------------------------------------------------------*/
/**@brief Recording file playback
   @param
   @return 0:success
   @note
*/
/*----------------------------------------------------------------------------*/
int record_file_play(void)
{
    int ret;
    record_file_close();

    char path[64] = {0};
    ret = last_enc_file_path_get(path);
    if (ret) {
        return -1;
    }
    record_file = fopen(path, "r");
    if (!record_file) {
        return -1;
    }
    ret = file_dec_create(NULL, record_file_play_evt_handler);
    if (ret) {
        return -1;
    }
    ret = file_dec_open(record_file, NULL);
    return ret;
}

/*----------------------------------------------------------------------------*/
/**@brief Play the recording file according to the path
   @param
   @return 0:success
   @note For special needs, users can directly specify the recording path for playback, and the drive letter is directly specified in the path.
*/
/*----------------------------------------------------------------------------*/
int record_file_play_by_path(char *path)
{
    int ret;
    record_file_close();

    record_file = fopen(path, "r");
    if (!record_file) {
        return -1;
    }
    ret = file_dec_create(NULL, record_file_play_evt_handler);
    if (ret) {
        return -1;
    }
    ret = file_dec_open(record_file, NULL);
    return ret;
}


/*----------------------------------------------------------------------------*/
/**@brief Get the total events of recording playback
   @param
   @return total time
   @note
*/
/*----------------------------------------------------------------------------*/
int record_file_get_total_time(void)
{
    if (!record_file) {
        return 0;
    }
    return file_dec_get_total_time();
}

/*----------------------------------------------------------------------------*/
/**@brief Get the current time of recording playback
   @param
   @return current time
   @note
*/
/*----------------------------------------------------------------------------*/
int record_file_dec_get_cur_time(void)
{
    if (!record_file) {
        return 0;
    }
    return file_dec_get_cur_time();
}



