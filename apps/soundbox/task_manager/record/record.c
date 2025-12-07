
/*************************************************************
   This file function is mainly record mode key processing and event processing

	void app_record_task()
   record mode main function

	static int record_sys_event_handler(struct sys_event *event)
   All processing entrances for system events in record mode

	static void record_task_close(void)
	record mode exit

**************************************************************/
#include "system/app_core.h"
#include "system/includes.h"
#include "server/server_core.h"
#include "media/includes.h"
#include "app_config.h"
#include "app_task.h"
#include "tone_player.h"
#include "asm/charge.h"
#include "app_charge.h"
#include "app_main.h"
#include "app_online_cfg.h"
#include "app_power_manage.h"
#include "gSensor/gSensor_manage.h"
#include "ui_manage.h"
#include "vm.h"
#include "app_chargestore.h"
#include "key_event_deal.h"
#include "asm/pwm_led.h"
#include "user_cfg.h"
#include "record/record.h"
#include "audio_enc.h"
#include "audio_dec.h"
#include "ui/ui_api.h"
#include "fm_emitter/fm_emitter_manage.h"
#include "clock_cfg.h"
#include "dev_manager.h"

#if TCFG_APP_RECORD_EN

#define LOG_TAG_CONST       APP_RECORD
#define LOG_TAG             "[APP_RECORD]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"


//*------------------------------------------------------------------------------------------*/
/**@brief mic recording starts
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void record_mic_start(void)
{
    struct record_file_fmt fmt = {0};
    /* char logo[] = {"sd0"}; *///You can specify the device
    char folder[] = {REC_FOLDER_NAME};         //Recording folder name
    char filename[] = {"AC69****"};     //The recording file name does not need to be added with a suffix. The recording interface will add a suffix according to the encoding format.

#if (TCFG_NOR_REC)
    char logo[] = {"rec_nor"};		//External flash recording
#elif (FLASH_INSIDE_REC_ENABLE)
    char logo[] = {"rec_sdfile"};		//Built-in flash recording
#else
    char *logo = dev_manager_get_phy_logo(dev_manager_find_active(0));//Normal device recording, get the last active device
#endif

    fmt.dev = logo;
    fmt.folder = folder;
    fmt.filename = filename;
#if (RECORDER_MIX_EN)
    //If mixed recording is turned on, the encoding type obtained here is to make the saved recording file format consistent, mainly for 695
    fmt.coding_type = recorder_mix_get_coding_type();
#else
    fmt.coding_type = AUDIO_CODING_MP3; //Coding format: AUDIO_CODING_WAV, AUDIO_CODING_MP3
#endif/*RECORDER_MIX_EN*/
    fmt.channel = 1;                    //Number of channels: 1: Mono 2: Dual channel
    fmt.cut_head_time = 300;            //Heading time of recording file, unit: ms
    fmt.cut_tail_time = 300;            //Tail-off time of recording file, unit: ms
    fmt.limit_size = 3000;              //Minimum limit on recording file size, unit: byte
    fmt.gain = 8;
#if (TCFG_MIC_EFFECT_ENABLE && (RECORDER_MIX_EN == 0))
    fmt.sample_rate = 16000;            //Sampling rate: 8000, 16000, 32000, 44100
    fmt.source = ENCODE_SOURCE_MIX;     //Recording input source
#else
    fmt.sample_rate = 44100;            //Sampling rate: 8000, 16000, 32000, 44100
    fmt.source = ENCODE_SOURCE_MIC;     //Recording input source
#endif//TCFG_MIC_EFFECT_ENABLE
    fmt.err_callback = NULL;
    int ret = recorder_encode_start(&fmt);
    if (ret) {
        log_e("record_mic_start fail !!, dev = %s\n", logo);
    } else {
        log_i("record_mic_start succ !!, dev = %s\n", logo);
    }
}
//*------------------------------------------------------------------------------------------*/
/**@brief mic recording stops
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void record_mic_stop(void)
{
    recorder_encode_stop();
}

//*------------------------------------------------------------------------------------------*/
/**@brief mic switching between recording and playback
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void record_key_pp()
{
    if (recorder_is_encoding()) {
        log_i("mic record stop && replay\n");
        record_mic_stop();
        record_file_play();
    } else {
        record_file_close();
        record_mic_start();
        log_i("mic record start\n");
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief Recording mode prompt sound end processing
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void  record_tone_play_end_callback(void *priv, int flag)
{
    u32 index = (u32)priv;
    if (APP_RECORD_TASK != app_get_curr_task()) {
        log_e("tone callback task out \n");
        return;
    }
    switch (index == IDEX_TONE_RECORD) {
    case IDEX_TONE_RECORD:
        log_i("IDEX_TONE_RECORD end\n");
        break;
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief record key message entry
  @param None
  @return 1. The message has been processed and does not need to be sent to common 0. The message is sent to common for processing
  @note
 */
/*----------------------------------------------------------------------------*/
static int record_key_event_opr(struct sys_event *event)
{
    int ret = false;
    int err = 0;

#if TCFG_APP_FM_EMITTER_EN
#if TCFG_UI_ENABLE
    if (ui_get_app_menu(GRT_CUR_MENU) == MENU_FM_SET_FRE) {
        return ret;
    }

#endif
#endif
    int key_event = event->u.key.event;
    int key_value = event->u.key.value;//

    log_i("key_event:%d \n", key_event);
    switch (key_event) {
    case KEY_ENC_START:
        log_i("  KEY_ENC_START \n");
        record_key_pp();
        return true;

#if 0//(TCFG_MIC_EFFECT_ENABLE)
    case KEY_REVERB_OPEN:
        log_i("record mode ignore mic_effect!!\n");
        ret = true;
        break;
#endif
    default:
        break;
    }

    return ret;
}
//*------------------------------------------------------------------------------------------*/
/**@brief record mode initialization
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void record_task_start(void)
{
    UI_SHOW_WINDOW(ID_WINDOW_REC);
    sys_key_event_enable();
    ui_update_status(STATUS_RECORD_MODE);

    clock_idle(REC_IDLE_CLOCK);
}


//*------------------------------------------------------------------------------------------*/
/**@brief record exit
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/

static void record_task_close()
{
    UI_HIDE_CURR_WINDOW();
    //Stop playback mode tone
    tone_play_stop_by_path(tone_table[IDEX_TONE_RECORD]);
    ///Stop mic recording
    record_mic_stop();
    ///Stop playback
    record_file_close();
}

//*------------------------------------------------------------------------------------------*/
/**@brief record mode active status all message entries
   @param None
   @return 1. The current message has been processed and there is no need to send comomon.
   			 0. The current message is not processed by linein and is sent to common for unified processing.
   @note
*/
/*----------------------------------------------------------------------------*/
static int record_sys_event_handler(struct sys_event *event)
{
    const char *logo = NULL;
    int err = 0;
    switch (event->type) {
    case SYS_KEY_EVENT:
        return record_key_event_opr(event);
    case SYS_DEVICE_EVENT:
        ///All device-related events cannot return true and must be left for public processing to respond to the device going online and offline.
        switch ((u32)event->arg) {
        case DRIVER_EVENT_FROM_SD0:
        case DRIVER_EVENT_FROM_SD1:
        case DRIVER_EVENT_FROM_SD2:
            logo = (char *)event->u.dev.value;
        case DEVICE_EVENT_FROM_OTG:
            if ((u32)event->arg == DEVICE_EVENT_FROM_OTG) {
                logo = (char *)"udisk0";
            }

            if (event->u.dev.event == DEVICE_EVENT_IN) {
            } else if (event->u.dev.event == DEVICE_EVENT_OUT) {
                //Determine whether the recording device is offline
                recorder_device_offline_check(logo);
            }
            break;//DEVICE_EVENT_FROM_USB_HOST
        }//switch((u32)event->arg)
        break;//SYS_DEVICE_EVENT
    default:
        break;;
    }//switch (event->type)

    return false;
}

//*------------------------------------------------------------------------------------------*/
/**@brief record Online detection Switch mode judgment use
   @param None
   @return 1 The device is online 0 The device is not online
   @note
*/
/*----------------------------------------------------------------------------*/
int record_app_check(void)
{
#if 0//(TCFG_MIC_EFFECT_ENABLE)
    if (mic_effect_get_status()) {
        log_i("mic_effect working!!\n");
        return false;
    }
#endif
    if (dev_manager_get_total(0)) {
        return true;
    }
    return false;
}

//*------------------------------------------------------------------------------------------*/
/**@brief record main task
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
void app_record_task()
{
    int res;
    int msg[32];
    record_task_start();
    tone_play_with_callback_by_name(tone_table[IDEX_TONE_RECORD], 1, record_tone_play_end_callback, (void *)IDEX_TONE_RECORD);

    while (1) {
        app_task_get_msg(msg, ARRAY_SIZE(msg), 1);

        switch (msg[0]) {
        case APP_MSG_SYS_EVENT:
            if (record_sys_event_handler((struct sys_event *)(&msg[1])) == false) {
                app_default_event_deal((struct sys_event *)(&msg[1]));    //Processed uniformly by common
            }
            break;
        default:
            break;
        }

        if (app_task_exitting()) {
            record_task_close();
            return;
        }
    }
}

#else

int record_app_check(void)
{
    return false;
}

void app_record_task()
{

}

#endif

