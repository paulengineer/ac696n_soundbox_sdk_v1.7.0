#include "system/includes.h"
#include "media/includes.h"
#include "app_config.h"
#include "app_task.h"
#include "tone_player.h"
#include "app_main.h"
#include "ui_manage.h"
#include "vm.h"
#include "key_event_deal.h"
#include "asm/pwm_led.h"
#include "user_cfg.h"
#include "fm/fm.h"
#include "fm/fm_manage.h"
#include "fm/fm_rw.h"
#include "ui/ui_api.h"
#include "clock_cfg.h"
#include "includes.h"
#include "fm/fm_api.h"
#include "bt/bt_tws.h"
#include "ui/ui_style.h"
#include "audio_dec/audio_dec_fm.h"
#include "fm/fm_inside/fm_inside.h"

#define LOG_TAG_CONST       APP_FM
#define LOG_TAG             "[APP_FM]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"



#if TCFG_APP_FM_EN

#define TCFG_FM_SC_REVERB_ENABLE 1//Turn off reverb during search

/*************************************************************
   This file function is mainly fm mode implementation function



   Initialization within task:
   fm_api_init mainly applies for space and reads vm information operations

   Release resources:
   fm_api_release

   Note: In terms of logical operations, most of the SDK uses virtual frequency points, that is, (1, 2, 3, 4) instead of real frequencies such as 8750, 8760, 8770, etc.
   Conversion rule: real = REAL_FREQ(virtual)
             virtual = VIRTUAL_FREQ(real)
**************************************************************/


struct fm_opr {
    void *dev;
    u8 volume: 7;
    u8 fm_dev_mute : 1;
    u8 scan_flag;//Search flag. If the customer adds his or her own search flag, the search flag should also be increased accordingly.
    u16 fm_freq_cur;		// This is the virtual frequency, calculated from 1 real_freq = fm_freq_cur + 874
    u16 fm_freq_channel_cur;//Current station number, calculated from 1
    u16 fm_total_channel;//Total number of units
    s16 scan_fre;//The virtual frequency of the search process, since will be less than 0, use signed
    u16 fm_freq_temp;		// This is the virtual frequency, calculated from 1 real_freq = fm_freq_cur + 874, used for recording
};

#define  SCANE_ALL         (0x01)
#define  SEMI_SCANE_DOWN   (0x02)//Semi-automatic search for flags
#define  SEMI_SCANE_UP     (0x03)


static struct fm_opr *fm_hdl = NULL;
#define __this 	(fm_hdl)
extern void fm_dec_pause_out(u8 pause);
/*----------------------------------------------------------------------------*/
/**@brief fm’s mute operation
   @param 1: mute 0: unmute
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static void fm_app_mute(u8 mute)
{
    if (!__this) {
        return;
    }
    if (mute) {
        if (!__this->fm_dev_mute) {
            fm_manage_mute(1);
            __this->fm_dev_mute = 1;
        }
    } else {
        if (__this->fm_dev_mute) {
            fm_manage_mute(0);
            __this->fm_dev_mute = 0;
        }
    }
    /* fm_dec_pause_out(mute); */
}


/*----------------------------------------------------------------------------*/
/**@brief fm Get vm save information
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/

static void fm_read_info_init(void)
{
    FM_INFO fm_info = {0};

    fm_vm_check();//Verification mask, if it does not match the mask, clear it to 0
    fm_read_info(&fm_info);//Get vm information

    __this->fm_freq_cur = fm_info.curFreq;//The last saved frequency (virtual frequency)
    printf("__this->fm_freq_cur = 0x%x\n", __this->fm_freq_cur);
    __this->fm_freq_channel_cur	= fm_info.curChanel;//Last saved channel
    printf("__this->fm_freq_channel_cur = 0x%x\n", __this->fm_freq_channel_cur);
    __this->fm_total_channel = fm_info.total_chanel;//Total number of units
    printf("__this->fm_total_channel = 0x%x\n", __this->fm_total_channel);

    if (__this->fm_freq_cur == 0 && __this->fm_freq_channel_cur && __this->fm_total_channel) {
        __this->fm_freq_cur = get_fre_via_channel(__this->fm_freq_channel_cur);//If the last recording operation is a channel, get the frequency corresponding to the channel.
        fm_manage_set_fre(REAL_FREQ(__this->fm_freq_cur));
    } else {
        fm_manage_set_fre(REAL_FREQ(__this->fm_freq_cur));//The last recorded operation was the frequency
    }

}



/*----------------------------------------------------------------------------*/
/**@brief fm ui update
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static  void __fm_ui_reflash_main()//Refresh homepage
{
    UI_REFLASH_WINDOW(true);
    UI_MSG_POST("fm_fre", NULL);
}

static  void __fm_ui_show_station()//Show station number
{
    UI_SHOW_MENU(MENU_FM_STATION, 1000, __this->fm_total_channel, NULL);
    /* ui_menu_reflash(true); */
    UI_MSG_POST("fm_fre", NULL);
}

static  void __fm_ui_cur_station()//Display current station number
{
    UI_SHOW_MENU(MENU_FM_STATION, 1000, __this->fm_freq_channel_cur, NULL);
    /* ui_menu_reflash(true); */
    UI_MSG_POST("fm_fre", NULL);
}
/*----------------------------------------------------------------------------*/
/**@brief fm After searching the channel, turn on the reverb
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static void __fm_reverb_resume()
{
#if ((TCFG_MIC_EFFECT_ENABLE) &&(TCFG_FM_SC_REVERB_ENABLE))
    mic_effect_pause(0);
#endif
}
/*----------------------------------------------------------------------------*/
/**@brief fm Turn off the reverb before searching the channel
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static void __fm_reverb_pause()
{
#if ((TCFG_MIC_EFFECT_ENABLE) &&(TCFG_FM_SC_REVERB_ENABLE))
    mic_effect_pause(1);
#endif
}


/*----------------------------------------------------------------------------*/
/**@brief fm next station
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
static void __set_fm_station()
{
    fm_app_mute(1);
    __this->fm_freq_cur = get_fre_via_channel(__this->fm_freq_channel_cur);
    fm_manage_set_fre(REAL_FREQ(__this->fm_freq_cur));
    fm_last_ch_save(__this->fm_freq_channel_cur);
    fm_app_mute(0);
}

static void __set_fm_frq()
{
    fm_app_mute(1);
    fm_manage_set_fre(REAL_FREQ(__this->fm_freq_cur));
    fm_last_freq_save(REAL_FREQ(__this->fm_freq_cur));
    fm_app_mute(0);
}



static void __fm_scan_all(void)
{
    if ((!__this) || (__this->scan_flag != SCANE_ALL)) {
        return;
    }

    if (__this->scan_fre > VIRTUAL_FREQ(REAL_FREQ_MAX)) {
        __this->scan_fre = VIRTUAL_FREQ(REAL_FREQ_MIN);
        //After searching, run here
        fm_app_mute(1);

        /////////////////////////////////////
        //Here set the default station number after searching
        if (__this->fm_freq_channel_cur) { //When a station is found in the search, it will automatically jump to the first station 1
            __this->fm_freq_cur = get_fre_via_channel(1);
            __this->fm_freq_channel_cur = 1;
        } else {
            __this->fm_freq_cur = 1;    //If it cannot be searched, it will default to the first one.
        }
        ///////////////////////////
        fm_manage_set_fre(REAL_FREQ(__this->fm_freq_cur));
        __this->scan_flag = 0;
        fm_app_mute(0);
        __fm_ui_reflash_main();
        __fm_reverb_resume();
        return;
    }

    fm_app_mute(1);

    if (fm_manage_set_fre(REAL_FREQ(__this->scan_fre))) {
        __this->fm_freq_cur  = __this->scan_fre;
        __this->fm_total_channel++;
        __this->fm_freq_channel_cur = __this->fm_total_channel;//++;
        save_fm_point(REAL_FREQ(__this->scan_fre));
        sys_timeout_add(NULL, __fm_scan_all, 1500); //play for one second
        __fm_ui_show_station();
        fm_app_mute(0);
    } else {
        __this->fm_freq_cur  = __this->scan_fre;
        sys_timeout_add(NULL, __fm_scan_all, 20);

        __fm_ui_reflash_main();
    }
    __this->scan_fre++;

}


static void __fm_semi_scan(void)//Semi-automatic closing
{
    if ((!__this) || (__this->scan_flag != SEMI_SCANE_UP && __this->scan_flag != SEMI_SCANE_DOWN)) {
        return;
    }


    if (__this->scan_flag == SEMI_SCANE_DOWN) {
        __this->scan_fre++;
    } else {
        __this->scan_fre--;
    }

    if (__this->scan_fre > VIRTUAL_FREQ(REAL_FREQ_MAX)) {
        __this->scan_fre = VIRTUAL_FREQ(REAL_FREQ_MIN);
#if TCFG_FM_INSIDE_ENABLE
        save_scan_freq_org(REAL_FREQ(__this->scan_fre) * 10);
#endif
    }

    if (__this->scan_fre <  VIRTUAL_FREQ(REAL_FREQ_MIN)) {
        __this->scan_fre = VIRTUAL_FREQ(REAL_FREQ_MAX);
#if TCFG_FM_INSIDE_ENABLE
        save_scan_freq_org(REAL_FREQ(__this->scan_fre) * 10);
#endif
    }


    if (__this->scan_fre == __this->fm_freq_temp) {
        fm_app_mute(1);
        __this->fm_freq_cur = __this->fm_freq_temp;
        fm_manage_set_fre(REAL_FREQ(__this->fm_freq_cur));
        fm_app_mute(0);
        __this->scan_flag = 0;
        __fm_ui_reflash_main();
        __fm_reverb_resume();
        return;
    }

    fm_app_mute(1);

    if (fm_manage_set_fre(REAL_FREQ(__this->scan_fre))) {
        __this->fm_freq_cur  = __this->scan_fre;
        save_fm_point(REAL_FREQ(__this->scan_fre));//Save current frequency point
        __this->fm_freq_channel_cur = get_channel_via_fre(REAL_FREQ(__this->scan_fre));//Get the current station number
        __this->fm_total_channel = get_total_mem_channel();//Get the new total number of units
        fm_app_mute(0);
        __fm_ui_show_station();
        __fm_reverb_resume();
        __this->scan_flag = 0;
        return;
    } else {
        __fm_ui_reflash_main();
        __this->fm_freq_cur  = __this->scan_fre; //It affects the end conditions of semi-automatic station search. Please comment first, and the app problem needs to be solved again.
        sys_timeout_add(NULL, __fm_semi_scan, 20);
    }

}





void fm_delete_freq()
{
    if (!__this || __this->scan_flag) {
        return;
    }
    delete_fm_point(__this->fm_freq_cur);
}





void fm_scan_up()//Semi-automatic closing
{
    log_info("KEY_FM_SCAN_UP\n");
    if (!__this || __this->scan_flag) {
        return;
    }
    __this->scan_fre =  __this->fm_freq_cur;
    __this->scan_flag = SEMI_SCANE_UP;
    __this->fm_freq_temp = __this->fm_freq_cur;
    __fm_reverb_pause();
    fm_app_mute(1);

#if TCFG_FM_INSIDE_ENABLE
    fm_inside_trim(REAL_FREQ(__this->scan_fre) * 10);
#endif
    sys_timeout_add(NULL, __fm_semi_scan, 20);
}



void fm_scan_down()//Semi-automatic closing
{
    log_info("KEY_FM_SCAN_DOWN\n");
    if (!__this || __this->scan_flag) {
        return;
    }
    __this->scan_fre = __this->fm_freq_cur;
    __this->scan_flag = SEMI_SCANE_DOWN;
    __this->fm_freq_temp = __this->fm_freq_cur;

    __fm_reverb_pause();
    fm_app_mute(1);

#if TCFG_FM_INSIDE_ENABLE
    fm_inside_trim(REAL_FREQ(__this->scan_fre) * 10);
#endif

    sys_timeout_add(NULL, __fm_semi_scan, 20);

}

void fm_scan_stop(void)
{
    if (__this && __this->scan_flag) {
        __this->scan_flag = 0;
        os_time_dly(1);
        __set_fm_station();
        __fm_reverb_resume();
    }
}

void fm_scan_all()
{
    log_info("KEY_FM_SCAN_ALL\n");
    if (!__this) {
        return;
    }

    if (__this->scan_flag) {
        fm_scan_stop();
        return;
    }

    clear_all_fm_point();

    __this->fm_freq_cur  = 1;;
    __this->fm_total_channel = 0;
    __this->fm_freq_channel_cur = 0;

    __this->scan_fre = VIRTUAL_FREQ(REAL_FREQ_MIN);
    __this->scan_flag = SCANE_ALL;

    __fm_reverb_pause();
    fm_app_mute(1);

#if TCFG_FM_INSIDE_ENABLE
    fm_inside_trim(REAL_FREQ(__this->scan_fre) * 10);
#endif
    sys_timeout_add(NULL, __fm_scan_all, 20);
}

void fm_volume_pp(void)
{
    log_info("KEY_MUSIC_PP\n");
    if (!__this || __this->scan_flag) {
        return ;
    }
    if (__this->fm_dev_mute == 0) {
        fm_app_mute(1);
    } else {
        fm_app_mute(0);
    }
}


void fm_prev_freq()
{
    log_info("KEY_FM_PREV_FREQ\n");
    if (!__this || __this->scan_flag) {
        return;
    }

    if (__this->fm_freq_cur <= VIRTUAL_FREQ(REAL_FREQ_MIN)) {
        __this->fm_freq_cur = VIRTUAL_FREQ(REAL_FREQ_MAX);
    } else {
        __this->fm_freq_cur -= 1;
    }
    __set_fm_frq();
    __fm_ui_reflash_main();
}

void fm_next_freq()
{
    log_info("KEY_FM_NEXT_FREQ\n");
    if (!__this || __this->scan_flag) {
        return;
    }
    if (__this->fm_freq_cur >= VIRTUAL_FREQ(REAL_FREQ_MAX)) {
        __this->fm_freq_cur = VIRTUAL_FREQ(REAL_FREQ_MIN);
    } else {
        __this->fm_freq_cur += 1;
    }
    __set_fm_frq();
    __fm_ui_reflash_main();

}

void fm_volume_up()
{
    u8 vol = 0;
    log_info("KEY_VOL_UP\n");
    if (!__this || __this->scan_flag) {
        return;
    }

    app_audio_volume_up(1);
    log_info("fm vol+: %d", app_audio_get_volume(APP_AUDIO_CURRENT_STATE));

#if (TCFG_DEC2TWS_ENABLE)
    bt_tws_sync_volume();
#endif

    vol = app_audio_get_volume(APP_AUDIO_CURRENT_STATE);
    UI_SHOW_MENU(MENU_MAIN_VOL, 1000, vol, NULL);

}

void fm_volume_down()
{
    u8 vol = 0;
    log_info("KEY_VOL_DOWN\n");
    if (!__this || __this->scan_flag) {
        return;
    }
    app_audio_volume_down(1);
    log_info("fm vol-: %d", app_audio_get_volume(APP_AUDIO_CURRENT_STATE));

#if (TCFG_DEC2TWS_ENABLE)
    bt_tws_sync_volume();
#endif

    vol = app_audio_get_volume(APP_AUDIO_CURRENT_STATE);
    UI_SHOW_MENU(MENU_MAIN_VOL, 1000, vol, NULL);

}


void fm_prev_station()
{
    log_info("KEY_FM_PREV_STATION\n");

    if (!__this || __this->scan_flag || (!__this->fm_total_channel)) {
        return;
    }

    if (__this->fm_freq_channel_cur <= 1) {
        __this->fm_freq_channel_cur = __this->fm_total_channel;
    } else {
        __this->fm_freq_channel_cur -= 1;
    }
    __set_fm_station();
    __fm_ui_cur_station();
}


void fm_next_station()
{
    log_info("KEY_FM_NEXT_STATION\n");
    if (!__this || __this->scan_flag || (!__this->fm_total_channel)) {
        return;
    }


    if (__this->fm_freq_channel_cur >= __this->fm_total_channel) {
        __this->fm_freq_channel_cur = 1;
    } else {
        __this->fm_freq_channel_cur += 1;
    }

    __set_fm_station();
    __fm_ui_cur_station();
}

/*----------------------------------------------------------------------------*/
/**@brief fm entrance initialization
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
void fm_api_init()
{
    fm_hdl = (struct fm_opr *)malloc(sizeof(struct fm_opr));
    memset(fm_hdl, 0x00, sizeof(struct fm_opr));
    if (fm_hdl == NULL) {
        puts("fm_state_machine fm_hdl malloc err !\n");
    }
    __this->fm_dev_mute = 0;
    fm_app_mute(1);
    fm_read_info_init();
    os_time_dly(1);
    fm_app_mute(0);
    UI_SHOW_WINDOW(ID_WINDOW_FM);
}


/*----------------------------------------------------------------------------*/
/**@brief fm task resource release
   @param None
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/


void fm_api_release()
{
    int err = 0;
    if (!__this) {
        return;
    }

    if (__this->scan_flag) {
        __this->scan_flag = 0;
        __fm_reverb_resume();
    }

    if (__this != NULL) {
        free(__this);
        __this = NULL;
    }
    UI_HIDE_CURR_WINDOW();
}

u8 fm_get_scan_flag(void)
{
    return __this->scan_flag;
}

u8 fm_get_fm_dev_mute(void)
{
    return __this->fm_dev_mute;
}

u8 fm_get_cur_channel(void)
{
    if (!__this) {
        return 0;
    }

    return (u8)__this->fm_freq_channel_cur;
}

u16 fm_get_cur_fre(void)
{
    if (!__this) {
        return 0;
    }
    if (__this->fm_freq_cur > 1080) {
        __this->fm_freq_cur /= 10;
    }
    return	(__this->fm_freq_cur % 874) + 874;
}

u8 fm_get_mode(void)
{
    u32 freq_min = REAL_FREQ_MIN / VIRTUAL_FREQ_STEP;
    if (freq_min < 875) {
        return 1;
    } else {
        return 0;
    }
}

void fm_sel_station(u8 channel)
{
    if (!__this) {
        return;
    }

    if (channel > __this->fm_total_channel)	{
        printf("channel sel err!\n");
        return;
    }
    __this->fm_freq_channel_cur = channel;
    __set_fm_station();
}

u8 fm_set_fre(u16 fre)
{
    if (!__this) {
        return -1;
    }

    if ((fre < REAL_FREQ_MIN) || (fre > REAL_FREQ_MAX)) {
        return -1;
    }
    __this->fm_freq_cur = VIRTUAL_FREQ(fre);
    __set_fm_frq();
    return 0;
}

u8 get_fm_scan_status(void)
{
    return __this->scan_flag;
}

//Scan for strong stations in FM transmitting mode and avoid transmitting from strong stations
//Run in the lowest priority thread, turn off demodulation, turn off FM decoding
void txmode_fm_inside_freq_scan(void)
{
    u16 scan_cnt = 0;
    fm_vm_check();
    fm_inside_init(NULL);//Initialize fm module
    save_scan_freq_org(REAL_FREQ_MIN * 10); //Starting frequency point for searching stations
    for (scan_cnt = 1; scan_cnt <= MAX_CHANNEL; scan_cnt++) {
        wdt_clear();//The channel search takes a long time, and the watchdog needs to be cleared every time the frequency is switched.
        if (fm_inside_set_fre(NULL, REAL_FREQ(scan_cnt))) {  //True, judged as having a platform
            save_fm_point(REAL_FREQ(scan_cnt));//Save frequency points to vm

            //REAL_FREQ(scan_cnt) *10 ---->87.5M corresponds to 87500
            printf("get_freq = %d\n", REAL_FREQ(scan_cnt) * 10);
        }
    }
    fm_inside_powerdown(NULL);//Close fm module
}

//Acquire scanned strong stations in FM transmit mode
//REAL_FREQ(get_fre_via_channel(freq_channel)) *10 ---->87.5M corresponds to 87500
void txmode_fm_inside_freq_get(void)
{
    u16 freq_channel = 0;
    FM_INFO info;
    fm_vm_check();
    fm_read_info(&info);//Read the information of the scanned table
    for (freq_channel = 1; freq_channel < info.total_chanel; freq_channel++) {
        printf("freq_channel_%d : %dKHz\n", freq_channel,
               REAL_FREQ(get_fre_via_channel(freq_channel)) * 10);
    }
}
#endif
