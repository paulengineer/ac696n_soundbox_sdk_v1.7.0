#include "music/music_player.h"
#include "key_event_deal.h"
#include "app_config.h"
#include "audio_enc.h"
#include "app_main.h"
#include "vm.h"

#define LOG_TAG_CONST       APP_MUSIC
#define LOG_TAG             "[APP_MUSIC]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"



#define MUSIC_PLAYER_CYCLE_ALL_DEV_EN					1//Whether the Fcycle all cycle mode enables all devices to cycle
#define MUSIC_PLAYER_PLAY_FOLDER_PREV_FIRST_FILE_EN     0//Switch to the previous folder, 1: play the first song of the folder, 0: the last song


///music player total control handle
struct __music_player {
    struct __dev 			*dev;//Current playback device node
    struct vfscan			*fsn;//Device scan handle
    FILE		 			*file;//Current playing file handle
    FILE		 			*lrc_file;//Current playing file handle
    void 					*priv;//Music callback function, private parameters
    struct __player_parm 	parm;//Callback and parameter configuration
};

static struct __music_player *music_player = NULL;
#define __this 	music_player

static volatile u16 magic_cnt = 0;

///Playback parameters, used for file scanning, file suffix, etc.
static const char scan_parm[] = "-t"
#if (TCFG_DEC_MP3_ENABLE)
                                "MP1MP2MP3"
#endif
#if (TCFG_DEC_WMA_ENABLE)
                                "WMA"
#endif
#if ( TCFG_DEC_WAV_ENABLE || TCFG_DEC_DTS_ENABLE)
                                "WAVDTS"
#endif
#if (TCFG_DEC_FLAC_ENABLE)
                                "FLA"
#endif
#if (TCFG_DEC_APE_ENABLE)
                                "APE"
#endif
#if (TCFG_DEC_M4A_ENABLE)
                                "M4AAAC"
#endif
#if (TCFG_DEC_M4A_ENABLE || TCFG_DEC_ALAC_ENABLE)
                                "MP4"
#endif
#if (TCFG_DEC_AMR_ENABLE)
                                "AMR"
#endif
#if (TCFG_DEC_DECRYPT_ENABLE)
                                "SMP"
#endif
#if (TCFG_DEC_MIDI_ENABLE)
                                "MID"
#endif
                                " -sn -r"
#if (TCFG_RECORD_FOLDER_DEV_ENABLE)
                                " -m"
                                REC_FOLDER_NAME
#endif
                                ;

static volatile u8 save_mode_cnt = 0;
static volatile u16 save_mode_timer = 0;
//*------------------------------------------------------------------------------------------*/
/**@brief music_player loop mode processing interface
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void music_player_mode_save_do(void *priv)
{
    local_irq_disable();
    if (++save_mode_cnt >= 5) {
        if (save_mode_timer) {
            sys_timer_del(save_mode_timer);
        }
        save_mode_timer = 0;
        save_mode_cnt = 0;
        local_irq_enable();
        syscfg_write(CFG_MUSIC_MODE, &app_var.cycle_mode, 1);
        return;
    }
    local_irq_enable();
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player release interface
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void music_player_destroy(void)
{
    if (__this) {
        music_player_stop(1);
        free(__this);
        __this = NULL;
    }
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player creates interface
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
bool music_player_creat(void *priv, struct __player_parm *parm)
{
    __this = zalloc(sizeof(struct __music_player));
    if (__this == NULL) {
        return false;
    }

    __this->priv = priv;
    memcpy(&__this->parm, parm, sizeof(struct __player_parm));
    ASSERT(__this->parm.cb, "music_player parm error!!\n");
    ASSERT(__this->parm.scan_cb, "music_player parm error 1 !!\n");
    return true;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player playback end processing
   @param parm: end parameter
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_end_deal(int parm)
{
    int err = 0;
    u8 event = (u8)parm;
    u8 read_err = (u8)(parm >> 8);
    u16 magic = (u16)(parm >> 16);
    switch (event) {
    ///The end of file playback, including the end of normal playback and the end caused by file reading errors, such as the error end caused by unplugging the device.
    case AUDIO_DEC_EVENT_END:
        log_i("AUDIO_DEC_EVENT_END\n");
        if (read_err) {
            log_e("read err, magic err = %d, %d\n", magic, magic_cnt);
            if (magic == magic_cnt - 1) {
                if (read_err == 1) {
                    err = MUSIC_PLAYER_ERR_FILE_READ;///File read error
                } else {
                    err = MUSIC_PLAYER_ERR_DEV_READ;///Device read error
                }
            } else {
                err = MUSIC_PLAYER_ERR_NULL;///The serial number is no longer correct and will not be processed.
            }

        } else {
            ///End normally, next song automatically
#if (MUSIC_PLAYER_CYCLE_ALL_DEV_EN)
            u32 cur_file = music_player_get_file_cur();
            if ((music_player_get_record_play_status() == false)
                && (app_var.cycle_mode == FCYCLE_ALL)
                && (cur_file >= music_player_get_file_total())
                && (dev_manager_get_total(1) > 1)) {
                char *logo = music_player_get_dev_flit("_rec", 1);
                if (logo) {
                    err = music_player_play_first_file(logo);
                    break;
                }
            }
#endif/*MUSIC_PLAYER_CYCLE_ALL_DEV_EN*/
            err = music_player_play_auto_next();
        }
        break;
    ///Decoder errors, file corruption, etc.
    case AUDIO_DEC_EVENT_ERR:
        log_i("AUDIO_DEC_EVENT_ERR\n");
        err = music_player_play_auto_next();///Error occurred during file playback, next song automatically
        break;
    default:
        break;
    }
    return err;
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player decoding error handling
   @param event: err event
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_decode_err_deal(int event)
{
    int err = 0;
    switch (event) {
    case AUDIO_DEC_EVENT_ERR:
        ///Decoding startup error, here the error code is converted into music_player error type
        err = MUSIC_PLAYER_ERR_DECODE_FAIL;
        break;
    default:
        break;
    }
    return err;
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player playback end event callback
   @param
   @return
   @note non-api layer interface
*/
/*----------------------------------------------------------------------------*/
static void music_player_decode_event_callback(void *priv, int argc, int *argv)
{
    u8 event = (u8)argv[0];
    if (event == AUDIO_DEC_EVENT_END) {
        u8 read_err = (u8)argv[1];
        u16 magic = (u16)priv;
        log_i("AUDIO_DEC_EVENT_END\n");
        int parm = event | (read_err << 8) | (magic << 16);
        if (__this->parm.cb && __this->parm.cb->end) {
            __this->parm.cb->end(__this->priv, parm);
        }
    } else if (event == AUDIO_DEC_EVENT_START) {
        log_i("AUDIO_DEC_EVENT_START\n");
        if (__this->parm.cb && __this->parm.cb->start) {
            __this->parm.cb->start(__this->priv, 0);
        }
    } else if (event == AUDIO_DEC_EVENT_ERR) {
        log_i("AUDIO_DEC_EVENT_ERR\n");
        if (__this->parm.cb && __this->parm.cb->err) {
            __this->parm.cb->err(__this->priv, AUDIO_DEC_EVENT_ERR);
        }
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player decoder startup interface
   @param
			 file:
			 	file handle
			 dbp:
			 	Breakpoint information
   @return music_player error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_decode_start(FILE *file, struct audio_dec_breakpoint *dbp)
{
    if (file) {
        ///get file short name
        u8 file_name[12 + 1] = {0}; //8.3+\0
        fget_name(music_player_get_file_hdl(), file_name, sizeof(file_name));
        log_i("\n");
        log_i("file name: %s\n", file_name);
        log_i("\n");
    }
    int ret;
    ret = file_dec_create((void *)magic_cnt, music_player_decode_event_callback);
    if (ret) {
        return MUSIC_PLAYER_ERR_NO_RAM;
    }
    magic_cnt ++;
    ret = file_dec_open(file, dbp);
    if (ret) {
        return MUSIC_PLAYER_ERR_DECODE_FAIL;
    }

    //if (__this->parm.cb && __this->parm.cb->start) {
    //    __this->parm.cb->start(__this->priv, 0);
    //}

    return MUSIC_PLAYER_SUCC;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the breakpoint information of the current playback device
   @param
			 bp:
			 	Breakpoint cache, provided by external calls
			 flag:
			 	1: Need to obtain song breakpoint information and file information, 0: Only obtain file information
   @return success or failure
   @note
*/
/*----------------------------------------------------------------------------*/
bool music_player_get_playing_breakpoint(struct __breakpoint *bp, u8 flag)
{
    if (__this == NULL || bp == NULL) {
        return false;
    }
    int data_len = bp->dbp.data_len;
    memset(bp, 0, sizeof(struct __breakpoint) + data_len);
    bp->dbp.data_len = data_len;
    if (dev_manager_online_check(__this->dev, 1)) {
        if (file_dec_is_play() == true || file_dec_is_pause() == true) {
            if (__this->file) {
                if (flag) {
                    ///Get breakpoint decoding information
                    int ret = file_dec_get_breakpoint(&bp->dbp);
                    if (ret) {
                        ///Getting breakpoint decoding information error
                        log_e("file_dec_get_breakpoint err !!\n");
                    }
                }
                ///Get breakpoint file information
                struct vfs_attr attr = {0};
                fget_attrs(__this->file, &attr);
                bp->sclust = attr.sclust;
                bp->fsize = attr.fsize;
                log_i("get playing breakpoint ok\n");
                return true;
            }
        }
    }
    return false;

}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the total number of files on the current playback device
   @param
   @return total number of files
   @note
*/
/*----------------------------------------------------------------------------*/
u16 music_player_get_file_total(void)
{
    if (__this && __this->fsn) {
        return __this->fsn->file_number;
    }
    return 0;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the serial number of the currently playing file
   @param
   @return current file serial number
   @note
*/
/*----------------------------------------------------------------------------*/
u16 music_player_get_file_cur(void)
{
    if (__this && __this->fsn) {
        return __this->fsn->file_counter;
    }
    return 0;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the total number of files in the folder where the currently playing file is located
   @param
   @return total number of files
   @note
*/
/*----------------------------------------------------------------------------*/
u16 music_player_get_fileindir_number(void)
{
    if (__this && __this->fsn) {
        return __this->fsn->fileTotalInDir;
    }
    return 0;

}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the folder where the currently playing file is located
   @param
   @return current folder serial number
   @note
*/
/*----------------------------------------------------------------------------*/
u16 music_player_get_dir_cur(void)
{
    if (__this && __this->fsn) {
        return __this->fsn->musicdir_counter;
    }
    return 0;

}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Get the total number of folders
   @param
   @return total number of folders
   @note
*/
/*----------------------------------------------------------------------------*/
u16 music_player_get_dir_total(void)
{
    if (__this && __this->fsn) {
        return __this->fsn->dir_totalnumber;
    }
    return 0;

}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player gets the file handle
   @param
   @return file handle
   @note You need to pay attention to the life cycle of the file handle
*/
/*----------------------------------------------------------------------------*/
FILE *music_player_get_file_hdl(void)
{
    if (__this && __this->file) {
        return __this->file;
    }
    return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player gets the file cluster number
   @param
   @return file cluster number, -1: invalid
   @note
*/
/*----------------------------------------------------------------------------*/
u32 music_player_get_file_sclust(void)
{
    if (__this && __this->file) {

        struct vfs_attr tmp_attr = {0};
        fget_attrs(__this->file, &tmp_attr);
        return tmp_attr.sclust;
    }
    return (u32) - 1;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the drive letter of the current playback device
   @param
   @return device drive letter
   @note
*/
/*----------------------------------------------------------------------------*/
char *music_player_get_dev_cur(void)
{
    if (__this) {
        return dev_manager_get_logo(__this->dev);
    }
    return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the next device of the current playing device
   @param
   @return device drive letter
   @note
*/
/*----------------------------------------------------------------------------*/
char *music_player_get_dev_next(u8 auto_next)
{
    if (__this) {
        if (auto_next) {
            return dev_manager_get_logo(dev_manager_find_next(__this->dev, 1));
        } else {
            //skip recording device
            struct __dev *next = dev_manager_find_next(__this->dev, 1);
            if (next) {
                char *logo = dev_manager_get_logo(next);
                if (logo) {
                    char *str = strstr(logo, "_rec");
                    if (str) {
                        char *cur_phy_logo = dev_manager_get_phy_logo(__this->dev);
                        char *next_phy_logo = dev_manager_get_phy_logo(next);
                        if (cur_phy_logo && next_phy_logo && strcmp(cur_phy_logo, next_phy_logo) == 0)	{
                            //are recording devices of the same physical device, skip
                            next = dev_manager_find_next(next, 1);
                            if (next != __this->dev) {
                                logo = dev_manager_get_logo(next);
                                return logo;
                            } else {
                                //There are no other devices (only the recording folder device and itself)
                                return NULL;
                            }
                        }
                    }
                    return logo;
                }
            }
        }
    }
    return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the previous device of the current playing device
   @param
   @return device drive letter
   @note
*/
/*----------------------------------------------------------------------------*/
char *music_player_get_dev_prev(void)
{
    if (__this) {
        return dev_manager_get_logo(dev_manager_find_prev(__this->dev, 1));
    }
    return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player gets the current playback status
   @param
   @return The return value is as follows:
  				 FILE_DEC_STATUS_STOP,//Decoding stops
  				 FILE_DEC_STATUS_PLAY,//Decoding
  				 FILE_DEC_STATUS_PAUSE,//Decoding pause
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_get_play_status(void)
{
    int status = file_dec_get_status();
    if (status == FILE_DEC_STATUS_WAIT_PAUSE || status == FILE_DEC_STATUS_PAUSE || status == FILE_DEC_STATUS_PAUSE_SUCCESS) {
        return FILE_DEC_STATUS_PAUSE;
    } else if (status == FILE_DEC_STATUS_WAIT_PLAY || status == FILE_DEC_STATUS_PLAY) {
        return FILE_DEC_STATUS_PLAY;
    } else {
        return FILE_DEC_STATUS_STOP;
    }
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the current playing song time
   @param
   @return current playback time
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_get_dec_cur_time(void)
{
    if (__this) {
        return file_dec_get_cur_time();
    }
    return 0;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the total time of the currently playing song
   @param
   @return current total playback time
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_get_dec_total_time(void)
{
    if (__this) {
        return file_dec_get_total_time();
    }
    return 0;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the current playback loop mode
   @param
   @return current playback loop mode
   @note
*/
/*----------------------------------------------------------------------------*/
u8 music_player_get_repeat_mode(void)
{
    return app_var.cycle_mode;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the music device corresponding to the current playback
   @param
   @return device drive letter
   @note When playing recording distinction, you can use this interface to determine what music device is currently playing so that you can make recording distinction judgments.
*/
/*----------------------------------------------------------------------------*/
char *music_player_get_cur_music_dev(void)
{
    if (__this) {
        char music_dev_logo[16] = {0};
        char *logo = dev_manager_get_logo(__this->dev);
        if (logo) {
            char *str = strstr(logo, "_rec");
            if (str) {
                ///Recording device, switch to music device for playback
                strncpy(music_dev_logo, logo, strlen(logo) - strlen(str));
                logo = dev_manager_get_logo(dev_manager_find_spec(music_dev_logo, 1));
            }
        }
        return logo;
    }
    return NULL;
}

const char *music_player_get_phy_dev(int *len)
{
    if (__this) {
        char *logo = dev_manager_get_logo(__this->dev);
        if (logo) {
            char *str = strstr(logo, "_rec");
            if (str) {
                ///Recording device, switch to music device for playback
                if (len) {
                    *len =  strlen(logo) - strlen(str);
                }
            } else {
                if (len) {
                    *len =  strlen(logo);
                }
            }
            return logo;
        }
    }
    if (len) {
        *len =  0;
    }
    return NULL;
}



//*------------------------------------------------------------------------------------------*/
/**@brief music_player Gets the current recording playback status
   @param
   @return true: Play in the recording folder, false: Play in the non-recording folder
   @note When playing recordings, you can use this interface to determine whether the current playing folder is a recording folder or a non-recording folder.
*/
/*----------------------------------------------------------------------------*/
bool music_player_get_record_play_status(void)
{
    if (__this) {
        char *logo = dev_manager_get_logo(__this->dev);
        if (logo) {
            char *str = strstr(logo, "_rec");
            if (str) {
                return true;
            }
        }
    }
    return false;
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player searches the device list forward or backward, and filters out the devices with the specified string
   @param
   			flit: Filter string. When searching for a device, if the device logo contains this string, it will be filtered.
			direct: search direction, 1: backward, 0: forward
   @return The logical drive letter of the device that meets the conditions is found. If not found, NULL is returned.
   @note
*/
/*----------------------------------------------------------------------------*/
char *music_player_get_dev_flit(char *flit, u8 direct)
{
    if (__this) {
        u32 counter = 0;
        struct __dev *dev = __this->dev;
        u32 dev_total = dev_manager_get_total(1);
        if (dev_manager_online_check(__this->dev, 1) == 1) {
            if (dev_total > 1) {
                while (1) {
                    if (direct) {
                        dev = dev_manager_find_next(dev, 1);
                    } else {
                        dev = dev_manager_find_prev(dev, 1);
                    }
                    if (dev) {
                        char *logo = dev_manager_get_logo(dev);
                        if (flit) {
                            char *str = strstr(logo, flit);
                            if (!str) {
                                return logo;
                            }
                            counter++;
                            if (counter >= (dev_total - 1)) {
                                break;
                            }
                        } else {
                            return logo;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player play/pause
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_pp(void)
{
    if (__this) {
        file_dec_pp();
    }
    return MUSIC_PLAYER_ERR_NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player decoding stopped
   @param
			 fsn_release：
				1: Release the disk sweep handle
				0: Do not release the disk sweep handle
   @return
   @note If the disk scanning handle is released, you need to scan the disk again, otherwise the playback will fail.
*/
/*----------------------------------------------------------------------------*/
void music_player_stop(u8 fsn_release)
{
    if (__this == NULL) {
        return ;
    }

#if (defined(TCFG_LRC_LYRICS_ENABLE) && (TCFG_LRC_LYRICS_ENABLE))
    extern void lrc_set_analysis_flag(u8 flag);
    lrc_set_analysis_flag(0);
#endif
    ///Stop decoding
    file_dec_close();
    if (__this->file) {
        fclose(__this->file);
        __this->file = NULL;
    }

    if (__this->lrc_file) {
        fclose(__this->lrc_file);
        __this->lrc_file = NULL;
    }

    if (fsn_release && __this->fsn) {
        ///According to the playback scenario, you can decide whether to release fscan by setting the flag. After releasing, you need to scan the disk again!!!
        dev_manager_scan_disk_release(__this->fsn);
        __this->fsn = NULL;
    }
    //Check and organize vm
    vm_check_all(0);
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player fast forward
   @param step：Quickly advance
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void music_player_ff(int step)
{
    if (__this) {
        file_dec_FF(step);
    }
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player rewind
   @param step: fast backward and forward
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void music_player_fr(int step)
{
    if (__this) {
        file_dec_FR(step);
    }
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player sets the playback loop mode
   @param mode: loop mode
				FCYCLE_ALL
				FCYCLE_ONE
				FCYCLE_FOLDER
				FCYCLE_RANDOM
   @return loop pattern
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_set_repeat_mode(u8 mode)
{
    if (__this) {
        if (mode >= FCYCLE_MAX) {
            return -1;
        }
        app_var.cycle_mode = mode;
        if (__this->fsn) {
            __this->fsn->cycle_mode = mode;
            log_i("cycle_mode = %d\n", mode);
            local_irq_disable();
            save_mode_cnt = 0;
            if (save_mode_timer == 0) {
                save_mode_timer = sys_timer_add(NULL, music_player_mode_save_do, 1000);
            }
            local_irq_enable();
            return mode;
        }
    }
    return -1;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player switches loop mode
   @param
   @return loop pattern
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_change_repeat_mode(void)
{
    if (__this) {
        app_var.cycle_mode++;
        if (app_var.cycle_mode >= FCYCLE_MAX) {
            app_var.cycle_mode = FCYCLE_ALL;
        }
        return  music_player_set_repeat_mode(app_var.cycle_mode);
    }
    return -1;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player deletes the currently playing file and plays the next song
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_delete_playing_file(void)
{
    if (__this && __this->file) {
        ///Get the serial number of the currently playing file. After the file is deleted, play the next song.
        int err = 0;
        int cur_file = music_player_get_file_cur();
        char *cur_dev = music_player_get_dev_cur();
        file_dec_close();
        err = fdelete(__this->file);
        if (err) {
            log_info("[%s, %d] fail!!, replay cur file\n", __FUNCTION__, __LINE__);
        } else {
            log_info("[%s, %d] ok, play next file\n", __FUNCTION__, __LINE__);
            __this->file = NULL;
            __this->dev = NULL;//Purpose: Scan the disk again and update the total number of files
            return music_player_play_by_number(cur_dev, cur_file);
        }
    }
    return MUSIC_PLAYER_ERR_NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player plays the previous song
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_prev_cycle_single_dev(void)
{
    ///close player first
    music_player_stop(0);
    ///check dev, check whether the device is offline
    if (dev_manager_online_check(__this->dev, 1) == 0) {
        return MUSIC_PLAYER_ERR_DEV_OFFLINE;
    }
    ///No need to find new equipment or scan disks
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_PREV_FILE, 0, __this->parm.scan_cb);///Select previous song
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}

int music_player_play_prev(void)
{
    int err;
#if (MUSIC_PLAYER_CYCLE_ALL_DEV_EN)
    u32 cur_file = music_player_get_file_cur();
    if ((music_player_get_record_play_status() == false)
        && (app_var.cycle_mode == FCYCLE_ALL)
        && (cur_file == 1)
        && (dev_manager_get_total(1) > 1)) {
        char *logo = music_player_get_dev_flit("_rec", 0);
        err = music_player_play_last_file(logo);
        return err;
    }
#endif/*MUSIC_PLAYER_CYCLE_ALL_DEV_EN*/
    err = music_player_play_prev_cycle_single_dev();
    return err;
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_playerplay next song
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_next_cycle_single_dev(void)
{
    ///close player first
    music_player_stop(0);
    ///check dev, check whether the device is offline
    if (dev_manager_online_check(__this->dev, 1) == 0) {
        return MUSIC_PLAYER_ERR_DEV_OFFLINE;
    }
    ///No need to find new equipment or scan disks
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_NEXT_FILE, 0, __this->parm.scan_cb);///Select next song
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}

int music_player_play_next(void)
{
    int err;
#if (MUSIC_PLAYER_CYCLE_ALL_DEV_EN)
    u32 cur_file = music_player_get_file_cur();
    if ((music_player_get_record_play_status() == false)
        && (app_var.cycle_mode == FCYCLE_ALL)
        && (cur_file >= music_player_get_file_total())
        && (dev_manager_get_total(1) > 1)) {
        char *logo = music_player_get_dev_flit("_rec", 1);
        err = music_player_play_first_file(logo);
        return err;
    }
#endif/*MUSIC_PLAYER_CYCLE_ALL_DEV_EN*/
    err = music_player_play_next_cycle_single_dev();
    return err;
}

//*------------------------------------------------------------------------------------------*/
/**@brief music_player plays the first song
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_first_file(char *logo)
{
    if (logo == NULL) {
        music_player_stop(0);
        if (dev_manager_online_check(__this->dev, 1) == 0) {
            return MUSIC_PLAYER_ERR_DEV_OFFLINE;
        }
        ///If there is no specified device, there is no need to find the device or scan.
    } else {
        music_player_stop(1);
        __this->dev = dev_manager_find_spec(logo, 1);
        if (__this->dev == NULL) {
            return MUSIC_PLAYER_ERR_DEV_NOFOUND;
        }
        __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    }
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_FIRST_FILE, 0, __this->parm.scan_cb);
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player plays the last song
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_last_file(char *logo)
{
    if (logo == NULL) {
        music_player_stop(0);
        if (dev_manager_online_check(__this->dev, 1) == 0) {
            return MUSIC_PLAYER_ERR_DEV_OFFLINE;
        }
        ///If there is no specified device, there is no need to find the device or scan.
    } else {
        music_player_stop(1);
        __this->dev = dev_manager_find_spec(logo, 1);
        if (__this->dev == NULL) {
            return MUSIC_PLAYER_ERR_DEV_NOFOUND;
        }
        __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    }
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_LAST_FILE, 0, __this->parm.scan_cb);
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player automatically plays the next song
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_auto_next(void)
{
    ///close player first
    music_player_stop(0);
    ///get dev, check whether the device is offline
    if (dev_manager_online_check(__this->dev, 1) == 0) {
        return MUSIC_PLAYER_ERR_DEV_OFFLINE;
    }
    ///No need to find new equipment or scan disks
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_AUTO_FILE, 0, __this->parm.scan_cb);///Select automatic next song
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_playerPrevious folder
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_folder_prev(void)
{
    ///close player first
    music_player_stop(0);
    ///get dev, check whether the device is offline
    if (dev_manager_online_check(__this->dev, 1) == 0) {
        return MUSIC_PLAYER_ERR_DEV_OFFLINE;
    }
    ///No need to find new equipment or scan disks
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_PREV_FOLDER_FILE, 0, __this->parm.scan_cb);///Select to play the previous folder
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
#if (MUSIC_PLAYER_PLAY_FOLDER_PREV_FIRST_FILE_EN)
    struct ffolder folder_info = {0};
    if (fget_folder(__this->fsn, &folder_info)) {
        log_e("folder info err!!\n");
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }

    //Close the file first
    fclose(__this->file);
    //Play the first song in the folder
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_NUMBER, folder_info.fileStart, __this->parm.scan_cb);
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
#endif
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_playernext folder
   @param
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_folder_next(void)
{
    ///close player first
    music_player_stop(0);
    ///get dev, check whether the device is offline
    if (dev_manager_online_check(__this->dev, 1) == 0) {
        return MUSIC_PLAYER_ERR_DEV_OFFLINE;
    }
    ///No need to find new equipment or scan disks
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_NEXT_FOLDER_FILE, 0, __this->parm.scan_cb);///Select to play the previous folder
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_playerPrevious device
   @param bp: breakpoint information
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_devcie_prev(struct __breakpoint *bp)
{
    ///close player first
    music_player_stop(1);
    ///get dev
    __this->dev = dev_manager_find_prev(__this->dev, 1);
    if (__this->dev == NULL) {
        return MUSIC_PLAYER_ERR_DEV_NOFOUND;
    }
    ///get fscan
    __this->fsn = dev_manager_scan_disk(__this->dev, NULL, (const char *)scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    int err = 0;
    if (bp) {
        __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_SCLUST, bp->sclust, __this->parm.scan_cb);//Find breakpoint files based on file cluster number
        if (__this->file == NULL) {
            return MUSIC_PLAYER_ERR_FILE_NOFOUND;
        }
        err = music_player_decode_start(__this->file, &(bp->dbp));
    } else {
        /* __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_LAST_FILE, 0, __this->parm.scan_cb); */
        __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_FIRST_FILE, 0, __this->parm.scan_cb);
        if (__this->file == NULL) {
            return MUSIC_PLAYER_ERR_FILE_NOFOUND;
        }
        err = music_player_decode_start(__this->file, 0);
    }
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_playerNext device
   @param bp: breakpoint information
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_devcie_next(struct __breakpoint *bp)
{
    ///close player first
    music_player_stop(1);
    ///get dev
    __this->dev = dev_manager_find_next(__this->dev, 1);
    if (__this->dev == NULL) {
        return MUSIC_PLAYER_ERR_DEV_NOFOUND;
    }
    ///get fscan
    __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    int err = 0;
    if (bp) {
        __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_SCLUST, bp->sclust, __this->parm.scan_cb);//Find breakpoint files based on file cluster number
        if (__this->file == NULL) {
            return MUSIC_PLAYER_ERR_FILE_NOFOUND;
        }
        err = music_player_decode_start(__this->file, &(bp->dbp));
    } else {
        __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_FIRST_FILE, 0, __this->parm.scan_cb);//Select the first file to play
        if (__this->file == NULL) {
            return MUSIC_PLAYER_ERR_FILE_NOFOUND;
        }
        err = music_player_decode_start(__this->file, 0);
    }
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player breakpoint to play the specified device
   @param
   			 logo: logical drive letter, such as: sd0/sd1/udisk0
   			 bp: breakpoint information
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_by_breakpoint(char *logo, struct __breakpoint *bp)
{
    u32 bp_flag = 1;
    if (bp == NULL) {
        return music_player_play_first_file(logo);
        //return MUSIC_PLAYER_ERR_PARM;
    }
    if (logo == NULL) {
        music_player_stop(0);
        if (dev_manager_online_check(__this->dev, 1) == 0) {
            return MUSIC_PLAYER_ERR_DEV_OFFLINE;
        }
        ///If there is no specified device, there is no need to find the device or scan.
    } else {
        music_player_stop(1);
        __this->dev = dev_manager_find_spec(logo, 1);
        if (__this->dev == NULL) {
            return MUSIC_PLAYER_ERR_DEV_NOFOUND;
        }
        bp_flag = 0;
        set_bp_info(bp->sclust, bp->fsize, &bp_flag); //If the breakpoint is valid, set the bp flag to 1. Please note that you need to use put bp info later to release the resources.
        __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    }
    if (__this->fsn == NULL) {
        put_bp_info();
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    if (!bp_flag) { //Breakpoint is invalid
        put_bp_info();
        return MUSIC_PLAYER_ERR_PARM;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_SCLUST, bp->sclust, __this->parm.scan_cb);//Find breakpoint files based on file cluster number
    put_bp_info();
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }

    struct vfs_attr attr = {0};
    fget_attrs(__this->file, &attr);
    if (bp->fsize != attr.fsize) {
        return MUSIC_PLAYER_ERR_PARM;
    }

    ///start decoder
    int err = music_player_decode_start(__this->file, &(bp->dbp));
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player serial number plays the specified device
   @param
   			 logo: logical drive letter, such as: sd0/sd1/udisk0
   			 number: Specify the playback sequence number
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_by_number(char *logo, u32 number)
{
    char *cur_logo = dev_manager_get_logo(__this->dev);
    if (logo == NULL || (cur_logo && logo && (0 == strcmp(logo, cur_logo)))) {
        music_player_stop(0);
        if (dev_manager_online_check(__this->dev, 1) == 0) {
            return MUSIC_PLAYER_ERR_DEV_OFFLINE;
        }
        ///If there is no specified device, there is no need to find the device or scan.
    } else {
        music_player_stop(1);
        __this->dev = dev_manager_find_spec(logo, 1);
        if (__this->dev == NULL) {
            return MUSIC_PLAYER_ERR_DEV_NOFOUND;
        }
        __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    }

    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_NUMBER, number, __this->parm.scan_cb);
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player cluster number plays the specified device
   @param
   			 logo: logical drive letter, such as: sd0/sd1/udisk0
   			 sclust: Specify the playback cluster number
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_by_sclust(char *logo, u32 sclust)
{
    char *cur_logo = dev_manager_get_logo(__this->dev);
    if (logo == NULL || (cur_logo && logo && (0 == strcmp(logo, cur_logo)))) {
        music_player_stop(0);
        if (dev_manager_online_check(__this->dev, 1) == 0) {
            return MUSIC_PLAYER_ERR_DEV_OFFLINE;
        }
        ///If there is no specified device, there is no need to find the device or scan.
    } else {
        music_player_stop(1);
        __this->dev = dev_manager_find_spec(logo, 1);
        if (__this->dev == NULL) {
            return MUSIC_PLAYER_ERR_DEV_NOFOUND;
        }
        __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    }
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_SCLUST, sclust, __this->parm.scan_cb);//Find files based on cluster number
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_player path plays the specified device
   @param
   			 logo: logical drive letter, such as: sd0/sd1/udisk0, set to NULL, which is the default current playback device
   			 path: Specify the playback path
   @return playback error code
   @note
*/
/*----------------------------------------------------------------------------*/
int music_player_play_by_path(char *logo, const char *path)
{
    if (path == NULL) {
        return MUSIC_PLAYER_ERR_POINT;
    }
    if (logo == NULL) {
        music_player_stop(0);
        if (dev_manager_online_check(__this->dev, 1) == 0) {
            return MUSIC_PLAYER_ERR_DEV_OFFLINE;
        }
        ///If there is no specified device, there is no need to find the device or scan.
    } else {
        music_player_stop(1);
        __this->dev = dev_manager_find_spec(logo, 1);
        if (__this->dev == NULL) {
            return MUSIC_PLAYER_ERR_DEV_NOFOUND;
        }
        __this->fsn = dev_manager_scan_disk(__this->dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    }
    if (__this->fsn == NULL) {
        return MUSIC_PLAYER_ERR_FSCAN;
    }
    ///get file
    __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_PATH, (int)path, __this->parm.scan_cb);//Find files based on cluster number
    if (__this->file == NULL) {
        return MUSIC_PLAYER_ERR_FILE_NOFOUND;
    }
    ///start decoder
    int err = music_player_decode_start(__this->file, 0);
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d] ok\n", __FUNCTION__, __LINE__);
    }
    return err;
}
//*------------------------------------------------------------------------------------------*/
/**@brief music_playerRecording distinction switching playback
   @param
   			 logo: logical drive letter, such as: sd0/sd1/udisk0, set to NULL, which is the default current playback device
   			 bp: breakpoint information
   @return playback error code
   @note By specifying the device drive letter, the interface internally parses whether the drive letter is "_rec"
   			 to determine whether to switch to a recording and playback device or a non-recording and playback device
*/
/*----------------------------------------------------------------------------*/
int music_player_play_record_folder(char *logo, struct __breakpoint *bp)
{
    int err = MUSIC_PLAYER_ERR_NULL;
#if (TCFG_RECORD_FOLDER_DEV_ENABLE)
    char rec_dev_logo[16] = {0};
    char music_dev_logo[16] = {0};
    u8 rec_play = 0;
    struct __dev *dev;
    if (logo == NULL) {
        logo = dev_manager_get_logo(__this->dev);
        if (logo == NULL) {
            return MUSIC_PLAYER_ERR_RECORD_DEV;
        }
    }

    ///Determine whether it is a recording device
    char *str = strstr(logo, "_rec");
    if (str == NULL) {
        ///It is a non-recording device, switch to the recording device for playback
        sprintf(rec_dev_logo, "%s%s", logo, "_rec");
        dev = dev_manager_find_spec(rec_dev_logo, 1);
        logo = rec_dev_logo;
        rec_play = 1;
    } else {
        ///Recording device, switch to music device for playback
        strncpy(music_dev_logo, logo, strlen(logo) - strlen(str));
        log_i("music_dev_logo = %s, logo = %s, str = %s, len = %d\n", music_dev_logo, logo, str, strlen(logo) - strlen(str));
        dev = dev_manager_find_spec(music_dev_logo, 1);
        logo = music_dev_logo;
        rec_play = 0;
    }
    if (dev == NULL) {
        return MUSIC_PLAYER_ERR_RECORD_DEV;
    }

    ///Need to scan
    struct vfscan *fsn = dev_manager_scan_disk(dev, NULL, scan_parm, app_var.cycle_mode, __this->parm.scan_cb);
    if (fsn == NULL) {
        dev_manager_set_valid(dev, 0);
        return MUSIC_PLAYER_ERR_RECORD_DEV;
    } else {
        music_player_stop(1);
        __this->dev = dev;
        __this->fsn = fsn;
    }
    ///get file
    if (bp) {
        __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_BY_SCLUST, bp->sclust, __this->parm.scan_cb);
        if (__this->file == NULL) {
            return MUSIC_PLAYER_ERR_FILE_NOFOUND;
        }
        ///start decoder
        err = music_player_decode_start(__this->file, &bp->dbp);
    } else {
        __this->file = file_manager_select(__this->dev, __this->fsn, FSEL_FIRST_FILE, 0, __this->parm.scan_cb);//Play the first file in the recording folder
        if (__this->file == NULL) {
            return MUSIC_PLAYER_ERR_FILE_NOFOUND;
        }
        ///start decoder
        err = music_player_decode_start(__this->file, 0);//The recording folder does not support breakpoint playback
    }
    if (err == MUSIC_PLAYER_SUCC) {
        ///After the new device is selected for successful playback, the current device needs to be activated.
        dev_manager_set_active(__this->dev);
        log_i("[%s %d]  %s devcie play ok\n", __FUNCTION__, __LINE__, logo);
    }
#endif//TCFG_RECORD_FOLDER_DEV_ENABLE
    return err;
}


int music_player_lrc_analy_start()
{
#if (defined(TCFG_LRC_LYRICS_ENABLE) && (TCFG_LRC_LYRICS_ENABLE))
    extern bool lrc_analysis_api(FILE * file, FILE **newFile);
    extern void lrc_set_analysis_flag(u8 flag);
    log_i("lrc analys...");

    if (__this && __this->file) {
        if (lrc_analysis_api(__this->file, &(__this->lrc_file))) {
            lrc_set_analysis_flag(1);
            return 0;
        } else {
            lrc_set_analysis_flag(0);
            return -1;
        }
    }

#endif
    return -1;
}


/* --------------------------------------------------------------------------*/
/**
 * @brief When TCFG_KEEP_CARD_AT_ACTIVE_STATUS is 0, this function can be used to make the SD card operate under certain circumstances.
 *Do not enter idle mode
 *
 * @param en: When sd is idle, idle is allowed when en is 0, and idle is not allowed when en is 1.
 *
 * @return ret: if ret is less than 0, the operation failed
 */
/* ----------------------------------------------------------------------------*/
int sd_active_status_control(u8 en)
{
    int ret = -1;
#if TCFG_SD_ACTIVE_STATUS_CTL_EN
    struct __dev *dev;
    dev = dev_manager_find_active(1);
    if (dev != NULL) {
        if ((strcmp(dev_manager_get_logo(dev), "sd0") == 0) || (strcmp(dev_manager_get_logo(dev), "sd1") == 0)) {
            struct imount *mount_hdl = dev_manager_get_mount_hdl(dev);
            //When Sd is idle, idle is entered when en is 0, and idle is not allowed when en is 1.
            ret = dev_ioctl(mount_hdl->dev.fd, IOCTL_SET_ACTIVE_STATUS, en);
            /* printf("%s %d, en:%d, ret:%d\n",__FUNCTION__,__LINE__,en,ret); */
        }
    }
#endif
    return ret;
}

void sd_active_ctl_by_coding_type(u8 en)
{
#if TCFG_SD_ACTIVE_STATUS_CTL_EN
    struct file_decoder *file_dec = file_dec_get_file_decoder_hdl();
    if (file_dec) {
        int file_dec_coding_type = file_decoder_get_decoder_type(file_dec);
        int bit_rate = audio_decoder_get_bit_rate(&file_dec->decoder);
        if (file_dec_coding_type >= 0) {
            if ((file_dec_coding_type != AUDIO_CODING_MP3) || (bit_rate >= 1000)) {
                /* printf("%s %d, coding_type:0x%x, bit_rate:%d\n",__FUNCTION__,__LINE__,file_dec_coding_type,bit_rate); */
                sd_active_status_control(1);
            }
        }
    }
#endif
}



