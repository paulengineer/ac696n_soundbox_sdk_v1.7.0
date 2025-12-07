#ifndef __MUSIC_PLAYER_H__
#define __MUSIC_PLAYER_H__

#include "system/app_core.h"
#include "system/includes.h"
#include "server/server_core.h"
#include "media/audio_decoder.h"
#include "dev_manager/dev_manager.h"
#include "file_operate/file_manager.h"
#include "audio_dec/audio_dec_file.h"

///Decoding error code table
enum {
    MUSIC_PLAYER_ERR_NULL = 0x0,		///No errors, no need to do anything
    MUSIC_PLAYER_SUCC	  = 0x1,		///If the playback is successful, related display, breakpoint memory, etc. can be processed.
    MUSIC_PLAYER_ERR_PARM,	    		///Parameter error
    MUSIC_PLAYER_ERR_POINT,	    		///Parameter pointer error
    MUSIC_PLAYER_ERR_NO_RAM,			///no ram space error
    MUSIC_PLAYER_ERR_DECODE_FAIL,		///Decoder startup failed error
    MUSIC_PLAYER_ERR_DEV_NOFOUND,		///The specified device was not found
    MUSIC_PLAYER_ERR_DEV_OFFLINE,		///Device is not online error
    MUSIC_PLAYER_ERR_DEV_READ,			///Device read error
    MUSIC_PLAYER_ERR_FSCAN,				///Device scan failed
    MUSIC_PLAYER_ERR_FILE_NOFOUND,		///File not found
    MUSIC_PLAYER_ERR_RECORD_DEV,		///Recording folder operation error
    MUSIC_PLAYER_ERR_FILE_READ,			///File read error
};

///Breakpoint information structure
struct __breakpoint {
    ///File information
    u32 fsize;
    u32 sclust;
    ///decode information
    struct audio_dec_breakpoint dbp;
};

///Callback interface structure
struct __player_cb {
    ///Decoding success callback
    void (*start)(void *priv, int parm);
    ///Decoding end callback
    void (*end)(void *priv, int parm);
    ///Decoding error callback
    void (*err)(void *priv, int parm);
};

///Parameter setting structure
struct __player_parm {
    const struct __player_cb *cb;
    ///Other extensions
    const struct __scan_callback *scan_cb;//Scan to interrupt callback
};

//Music player creation interface
bool music_player_creat(void *priv, struct __player_parm *parm);
//Music player release interface
void music_player_destroy(void);
//Music player playback end processing
int music_player_end_deal(int parm);
//Music player decoding error handling
int music_player_decode_err_deal(int event);
//Music player decoder startup interface
int music_player_decode_start(FILE *file, struct audio_dec_breakpoint *dbp);
//Music player obtains breakpoint information of the current playback device
bool music_player_get_playing_breakpoint(struct __breakpoint *bp, u8 flag);
//Music player gets the total number of files on the current playing device
u16 music_player_get_file_total(void);
//Music player gets the serial number of the currently playing file
u16 music_player_get_file_cur(void);
//Music player gets the total number of files in the folder where the currently playing file is located
u16 music_player_get_fileindir_number(void);
//Music player gets the folder where the currently playing file is located
u16 music_player_get_dir_cur(void);
//Music player gets the total number of folders
u16 music_player_get_dir_total(void);
//Music player gets the current file handle
FILE *music_player_get_file_hdl(void);
//Music player gets the current file cluster number
u32 music_player_get_file_sclust(void);
//Music player gets the current device used
char *music_player_get_dev_cur(void);
//Music player obtains the music device corresponding to the current playback
char *music_player_get_cur_music_dev(void);
//Music player gets the next device of the current playing device
char *music_player_get_dev_next(u8 auto_next);
//Music player gets the previous device on the current playing device
char *music_player_get_dev_prev(void);
//Music player gets the current playing status
int music_player_get_play_status(void);
//Music player gets the current playing song time
int music_player_get_dec_cur_time(void);
//Music player gets the total time of the currently playing song
int music_player_get_dec_total_time(void);
//Music player gets the current playback loop mode
u8 music_player_get_repeat_mode(void);
//Music player gets the current recording playback status
bool music_player_get_record_play_status(void);
//Music player searches the device list forward or backward, and filters out the devices with the specified string.
char *music_player_get_dev_flit(char *flit, u8 direct);
//Music player play/pause
int music_player_pp(void);
//Music player fast forward
void music_player_ff(int step);
//Music player rewind
void music_player_fr(int step);
//Music player sets playback loop mode
int  music_player_set_repeat_mode(u8 mode);
//Music player switches loop mode
int  music_player_change_repeat_mode(void);
//Music player decoding stopped
void music_player_stop(u8 fsn_release);
//Music player deletes the currently playing file and plays the next song
int music_player_delete_playing_file(void);
//Music player plays the previous song
int music_player_play_prev(void);
//Music player plays next song
int music_player_play_next(void);
//Music player plays the first song
int music_player_play_first_file(char *logo);
//Music player plays the last song
int music_player_play_last_file(char *logo);
//Music player automatically plays the next song
int music_player_play_auto_next(void);
//Music player previous folder
int music_player_play_folder_prev(void);
//Music player next folder
int music_player_play_folder_next(void);
//Music player previous device
int music_player_play_devcie_prev(struct __breakpoint *bp);
//Music playernext device
int music_player_play_devcie_next(struct __breakpoint *bp);
//Music player breakspoint to play specified device
int music_player_play_by_breakpoint(char *logo, struct __breakpoint *pb);
//Music player serial number plays specified device
int music_player_play_by_number(char *logo, u32 number);
//Music player cluster number plays specified device
int music_player_play_by_sclust(char *logo, u32 sclust);
//Music player path plays the specified device
int music_player_play_by_path(char *logo, const char *path);
//Music player recording distinction switch playback
int music_player_play_record_folder(char *logo, struct __breakpoint *bp);
//Get the physical device of the current device
const char *music_player_get_phy_dev(int *len);
//Lyric analysis
int music_player_lrc_analy_start();
#endif//__MUSIC_PLAYER_H__

