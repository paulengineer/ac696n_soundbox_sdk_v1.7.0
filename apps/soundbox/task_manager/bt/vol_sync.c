#include "typedef.h"
#include "app_main.h"
#include "app_config.h"
#include "bt/vol_sync.h"
#include "tone_player.h"

#if TCFG_APP_BT_EN

u8 vol_sys_tab[17] =  {0, 2, 3, 4, 6, 8, 10, 11, 12, 14, 16, 18, 19, 20, 22, 23, 25};
const u8 vol_sync_tab[17] = {0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 127};

extern u8 get_max_sys_vol(void);
extern bool get_esco_busy_flag(void);

void vol_sys_tab_init(void)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC

#if 1
    u8 i = 0;
    u8 max_vol = get_max_sys_vol();
    for (i = 0; i < 17; i++) {
        vol_sys_tab[i] = i * max_vol / 16;
    }
#else
    u8 i = 0;
    u8 max_vol = get_max_sys_vol();
    vol_sys_tab[0] = 0;

    //Maximum volume <16, fill in the maximum value
    if (max_vol <= 16) {
        for (i = 1; i <= max_vol; i++) {
            vol_sys_tab[i] = i;
        }
        for (; i < 17; i++) {
            vol_sys_tab[i] = max_vol;
        }
    } else {
        u8 j = max_vol - 16;
        u8 k = 1;
        for (i = 1; i <= max_vol; i++) {
            /*g_printf("i=%d j=%d k=%d",i,j,k); */
            if (i % 2) {
            } else {
                //Ignore redundant series
                if (j > 0) {
                    j--;
                    continue;
                }
            }

            if (k < 17) {
                vol_sys_tab[k] = i;
            }
            k++;
        }

        vol_sys_tab[16] = max_vol;
    }

#endif
#if 1
    for (i = 0; i < 17; i++) {
        g_printf("[%d]:%d ", i, vol_sys_tab[i]);
    }
#endif
#endif //Bt support music vol sync
}

//The callback function registered to the library, the user's mobile phone sets the device volume
void set_music_device_volume(int volume)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC
    s16 music_volume;

#if (TCFG_DEC2TWS_ENABLE)
    extern u8 get_a2dp_start_flag();
    extern u8 is_tws_all_in_bt();
    if (!is_tws_all_in_bt() && !get_a2dp_start_flag()) { //Get a2dp start flag in order to prevent the volume synchronization from being filtered out after the phone plays music in background mode and returns to Bluetooth mode.
        return;
    }
#endif

    //The maximum volume synchronization is 127, please count the ratio
    if (volume > 127) {
        /*log_info("vol %d invalid\n",  volume);*/
#if TCFG_VOL_RESET_WHEN_NO_SUPPORT_VOL_SYNC
        /*For devices that do not support volume synchronization, the default setting is the maximum value, which can be modified according to actual needs.
         Caution If it is not the maximum value and the device does not have a button to adjust the volume to the maximum, the output will not reach the maximum*/
        music_volume = get_max_sys_vol();
        log_i("unsupport vol_sync,reset vol:%d\n", music_volume);
        app_audio_set_volume(APP_AUDIO_STATE_MUSIC, music_volume, 1);
#endif
        return;
    }
    if (tone_get_status() || get_esco_busy_flag()) {
        log_i("It's not smart to sync a2dp vol now\n");
        app_var.music_volume = vol_sys_tab[(volume + 1) / 8];
        return;
    }
    /* s16 music_volume = (volume *get_max_sys_vol() /127); */

    music_volume = vol_sys_tab[(volume + 1) / 8];
    app_var.opid_play_vol_sync = vol_sync_tab[(volume + 1) / 8];

    app_audio_set_volume(APP_AUDIO_STATE_MUSIC, music_volume, 1);

#endif
}

//Callback function registered to the library, used for mobile phones to obtain the current device volume
int phone_get_device_vol(void)
{
    //The maximum volume synchronization is 127, please count the ratio
#if 0
    return (app_var.sys_vol_l *get_max_sys_vol() /127) ;
#else
    return app_var.opid_play_vol_sync;
#endif
}


void opid_play_vol_sync_fun(u8 *vol, u8 mode)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC
    u8 i = 0;
    vol_sys_tab[16] =  get_max_sys_vol();

    if (*vol == 0) {
        if (mode) {
            *vol = vol_sys_tab[1];
            app_var.opid_play_vol_sync = vol_sync_tab[1];
        } else {
            *vol = vol_sys_tab[0];
            app_var.opid_play_vol_sync = vol_sync_tab[0];
        }
    } else if (*vol >= get_max_sys_vol()) {
        if (mode) {
            *vol = vol_sys_tab[16];
            app_var.opid_play_vol_sync = vol_sync_tab[16];
        } else {
            *vol = vol_sys_tab[15];
            app_var.opid_play_vol_sync = vol_sync_tab[15];
        }
    } else {
        for (i = 0; i < sizeof(vol_sys_tab); i++) {
            if (*vol == vol_sys_tab[i]) {
                if (mode) {
                    app_var.opid_play_vol_sync = vol_sync_tab[i + 1];
                    *vol = vol_sys_tab[i + 1];
                } else {
                    app_var.opid_play_vol_sync = vol_sync_tab[i - 1];
                    *vol = vol_sys_tab[i - 1];
                }
                break;
            } else if (*vol < vol_sys_tab[i]) {
                if (mode) {
                    *vol = vol_sys_tab[i + 1];
                    app_var.opid_play_vol_sync = vol_sync_tab[i];
                } else {
                    *vol = vol_sys_tab[i - 1];
                    app_var.opid_play_vol_sync = vol_sync_tab[i - 1];
                }
                break;
            }
        }
    }
#endif
}

#endif
