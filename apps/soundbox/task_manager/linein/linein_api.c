#include "system/includes.h"
#include "app_config.h"
#include "app_task.h"
#include "media/includes.h"
#include "tone_player.h"
#include "audio_dec_linein.h"
#include "asm/audio_linein.h"
#include "app_main.h"
#include "ui_manage.h"
#include "vm.h"
#include "linein/linein_dev.h"
#include "linein/linein.h"
#include "key_event_deal.h"
#include "user_cfg.h"
#include "ui/ui_api.h"
#include "fm_emitter/fm_emitter_manage.h"
#include "clock_cfg.h"
#include "bt.h"
#include "bt_tws.h"
#ifndef CONFIG_MEDIA_NEW_ENABLE
#include "application/audio_output_dac.h"
#endif

/*************************************************************
   This file function is mainly linein to implement the API
**************************************************************/


#if TCFG_APP_LINEIN_EN

#define LOG_TAG_CONST       APP_LINEIN
#define LOG_TAG             "[APP_LINEIN]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"


struct linein_opr {
    void *rec_dev;
    u8 volume : 7;
    u8 onoff  : 1;
    u8 audio_state; /*Determine whether linein mode uses analog volume or digital volume*/
};
static struct linein_opr linein_hdl = {0};
#define __this 	(&linein_hdl)


/**@brief linein volume setting function
   @param the volume to be set
   @return
   @note In the case of linein, certain scenarios have been processed. Setting the volume requires the use of an independent interface.
*/
/*----------------------------------------------------------------------------*/
int linein_volume_set(u8 vol)
{
    if (TCFG_LINEIN_LR_CH == AUDIO_LIN_DACL_CH) {
        app_audio_output_ch_analog_gain_set(BIT(0), 0);
        /* app_audio_output_ch_analog_gain_set(BIT(1), vol); */
    } else if (TCFG_LINEIN_LR_CH == AUDIO_LIN_DACR_CH) {
        app_audio_output_ch_analog_gain_set(BIT(1), 0);
        /* app_audio_output_ch_analog_gain_set(BIT(0), vol); */
    }
    app_audio_set_volume(__this->audio_state, vol, 1);
    log_info("linein vol: %d", __this->volume);
    __this->volume = vol;

#if (TCFG_DEC2TWS_ENABLE)
    bt_tws_sync_volume();
#endif

#if (TCFG_LINEIN_INPUT_WAY != LINEIN_INPUT_WAY_ADC)
    if (__this->volume) {
        audio_linein_mute(0);
    } else {
        audio_linein_mute(1);
    }
#endif

    return true;
}




/*----------------------------------------------------------------------------*/
/**@brief linein Use analog pass-through mode
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static inline void __linein_way_analog_start()
{
    app_audio_state_switch(__this->audio_state, get_max_sys_vol());//
    app_audio_set_volume(__this->audio_state, __this->volume, 1);
    if (!app_audio_get_volume(__this->audio_state)) {
        audio_linein_mute(1);    //During analog output, there is data even when dac is 0.
    }

    if (TCFG_LINEIN_LR_CH & (BIT(0) | BIT(1))) {
        audio_linein0_open(TCFG_LINEIN_LR_CH, 1);
    } else if (TCFG_LINEIN_LR_CH & (BIT(2) | BIT(3))) {
        audio_linein1_open(TCFG_LINEIN_LR_CH, 1);
    } else if (TCFG_LINEIN_LR_CH & (BIT(4) | BIT(5))) {
        audio_linein2_open(TCFG_LINEIN_LR_CH, 1);
    }

    if (TCFG_LINEIN_LR_CH != AUDIO_LIN0_LR && TCFG_LINEIN_LR_CH != AUDIO_LIN1_LR && TCFG_LINEIN_LR_CH != AUDIO_LIN2_LR) {
        audio_linein_ch_combine(1, 1);
    }

    audio_linein_gain(1);   // high gain
    if (app_audio_get_volume(__this->audio_state)) {
        audio_linein_mute(0);
        app_audio_set_volume(__this->audio_state, app_audio_get_volume(__this->audio_state), 1);//Prevent the inability to adjust
    }
    //During analog output, there is data even when dac is 0.
}

/*----------------------------------------------------------------------------*/
/**@brief linein uses dac IO input method
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static inline void __linein_way_dac_analog_start()
{
    app_audio_state_switch(__this->audio_state, get_max_sys_vol());

    app_audio_set_volume(__this->audio_state, __this->volume, 1);


    if ((TCFG_LINEIN_LR_CH == AUDIO_LIN_DACL_CH) \
        || (TCFG_LINEIN_LR_CH == AUDIO_LIN_DACR_CH)) {
        audio_linein_via_dac_open(TCFG_LINEIN_LR_CH, 1);
    } else {
        ASSERT(0, "linein ch err\n");
    }
    linein_volume_set(app_audio_get_volume(__this->audio_state));

}

/*----------------------------------------------------------------------------*/
/**@brief linein Use the collection adc input method
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static inline void __linein_way_adc_start()
{

#if (TCFG_LINEIN_MULTIPLEX_WITH_FM && (defined(CONFIG_CPU_BR25)))
    linein_dec_open(AUDIO_LIN1R_CH, 44100);		//696X series FM and LINEIN multiplex pins, binding select AUDIO_LIN1R_CH
#elif ((TCFG_LINEIN_LR_CH & AUDIO_LIN1R_CH ) && (defined(CONFIG_CPU_BR25)))		//FM and LINEIN multiplexing is not enabled, AUDIO_LIN1R_CH cannot be selected
    log_e("FM is not multiplexed with linein. channel selection err\n");
    ASSERT(0, "err\n");
#else
    linein_dec_open(TCFG_LINEIN_LR_CH, 44100);
#endif

}

///*------------------------------------------------------------------------------------------*/
/**@brief linein Set up hardware
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
int linein_start(void)
{
    if (__this->onoff == 1) {
        log_info("linein is aleady start\n");
        return true;
    }

#if (TCFG_LINEIN_INPUT_WAY == LINEIN_INPUT_WAY_ADC)
    set_dac_start_delay_time(1, 1); //Set the start delay of dac channel
    __linein_way_adc_start();
    __this->audio_state = APP_AUDIO_STATE_MUSIC;
#elif (TCFG_LINEIN_INPUT_WAY == LINEIN_INPUT_WAY_ANALOG)
    __this->volume = app_audio_get_volume(__this->audio_state);
    log_info("current sys vol:%d\n", __this->volume);
    __this->audio_state = APP_AUDIO_STATE_LINEIN;
    __linein_way_analog_start();
    audio_dac_vol_mute_lock(1);
#ifndef CONFIG_MEDIA_NEW_ENABLE
#if AUDIO_OUTPUT_AUTOMUTE
    extern void mix_out_automute_skip(u8 skip);
    mix_out_automute_skip(1);
#endif  // #if AUDIO_OUTPUT_AUTOMUTE
#endif

#elif (TCFG_LINEIN_INPUT_WAY == LINEIN_INPUT_WAY_DAC)
    __this->volume = app_audio_get_volume(__this->audio_state);
    log_info("current sys vol:%d\n", __this->volume);
    __this->audio_state = APP_AUDIO_STATE_LINEIN;

    __linein_way_dac_analog_start();
    audio_dac_vol_mute_lock(1);
#ifndef CONFIG_MEDIA_NEW_ENABLE
#if AUDIO_OUTPUT_AUTOMUTE
    extern void mix_out_automute_skip(u8 skip);
    mix_out_automute_skip(1);
#endif  // #if AUDIO_OUTPUT_AUTOMUTE
#endif

#endif
    __this->volume = app_audio_get_volume(__this->audio_state);
    __this->onoff = 1;
    UI_REFLASH_WINDOW(false);//Refresh the homepage and support interrupt display
    return true;
}




/*----------------------------------------------------------------------------*/
/**@brief linein stop
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
void linein_stop(void)
{

    if (__this->onoff == 0) {
        log_info("linein is aleady stop\n");
        return;
    }
#if (TCFG_LINEIN_INPUT_WAY == LINEIN_INPUT_WAY_ADC)
    set_dac_start_delay_time(0, 0);  //Set the dac delay back to the default configuration
    linein_dec_close();
#elif (TCFG_LINEIN_INPUT_WAY == LINEIN_INPUT_WAY_ANALOG)

    if (TCFG_LINEIN_LR_CH & (BIT(0) | BIT(1))) {
        audio_linein0_close(TCFG_LINEIN_LR_CH, 0);
    } else if (TCFG_LINEIN_LR_CH & (BIT(2) | BIT(3))) {
        audio_linein1_close(TCFG_LINEIN_LR_CH, 0);
    } else if (TCFG_LINEIN_LR_CH & (BIT(4) | BIT(5))) {
        audio_linein2_close(TCFG_LINEIN_LR_CH, 0);
    }
    audio_dac_vol_mute_lock(0);
#ifndef CONFIG_MEDIA_NEW_ENABLE
#if AUDIO_OUTPUT_AUTOMUTE
    extern void mix_out_automute_skip(u8 skip);
    mix_out_automute_skip(0);
#endif  // #if AUDIO_OUTPUT_AUTOMUTE
#endif

#elif (TCFG_LINEIN_INPUT_WAY == LINEIN_INPUT_WAY_DAC)
    audio_linein_via_dac_close(TCFG_LINEIN_LR_CH, 0);
    audio_dac_vol_mute_lock(0);
#ifndef CONFIG_MEDIA_NEW_ENABLE
#if AUDIO_OUTPUT_AUTOMUTE
    extern void mix_out_automute_skip(u8 skip);
    mix_out_automute_skip(0);
#endif // #if AUDIO_OUTPUT_AUTOMUTE
#endif

#endif
    app_audio_set_volume(APP_AUDIO_STATE_MUSIC, __this->volume, 1);
    __this->onoff = 0;
}

/*----------------------------------------------------------------------------*/
/**@brief linein start stop playback pause switch
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/

int linein_volume_pp(void)
{
    if (__this->onoff) {
        linein_stop();
    } else {
        linein_start();
    }
    log_info("pp:%d \n", __this->onoff);
    UI_REFLASH_WINDOW(true);
    return  __this->onoff;
}







/**@brief Get linein playback status
   @param None
   @return 1: Currently opening 0: Currently closing
   @note
*/
/*----------------------------------------------------------------------------*/

u8 linein_get_status(void)
{
    return __this->onoff;
}




/*
   @note In the case of linein, certain scenarios have been processed. Setting the volume requires the use of an independent interface.
*/

void linein_tone_play_callback(void *priv, int flag) //To simulate linein and use digital volume adjustment to play prompts, you need to use this callback.
{
    linein_volume_pp();

}


void linein_tone_play(u8 index, u8 preemption)
{
    if (preemption) { //steal play
        linein_volume_pp();

        tone_play_index_with_callback(index, preemption, linein_tone_play_callback, NULL);
    }

    else {
        tone_play_index_with_callback(index, preemption, NULL, NULL);
    }




}








void linein_key_vol_up()
{
    u8 vol;
    if (__this->volume < get_max_sys_vol()) {
        __this->volume ++;
        linein_volume_set(__this->volume);
    } else {
        linein_volume_set(__this->volume);
        if (tone_get_status() == 0) {
            /* Tone play(tone max vol); */
#if TCFG_MAX_VOL_PROMPT
            tone_play_by_path(tone_table[IDEX_TONE_MAX_VOL], 0);
#endif
        }
    }
    vol = __this->volume;
    UI_SHOW_MENU(MENU_MAIN_VOL, 1000, vol, NULL);
    log_info("vol+:%d\n", __this->volume);
}



/*
   @note In the case of linein, certain scenarios have been processed. Setting the volume requires the use of an independent interface.
*/
void linein_key_vol_down()
{
    u8 vol;
    if (__this->volume) {
        __this->volume --;
        linein_volume_set(__this->volume);
    }
    vol = __this->volume;
    UI_SHOW_MENU(MENU_MAIN_VOL, 1000, vol, NULL);
    log_info("vol-:%d\n", __this->volume);
}










#endif
