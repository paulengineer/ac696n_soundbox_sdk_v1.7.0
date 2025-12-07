#ifndef __GENERAL_PLAYER_H__
#define __GENERAL_PLAYER_H__

#include "system/app_core.h"
#include "system/includes.h"
#include "system/event.h"
#include "dev_manager.h"

///Decoding error code table
enum {
    GENERAL_PLAYER_ERR_NULL = 0x0,		///No errors, no need to do anything
    GENERAL_PLAYER_SUCC	  = 0x1,		///If the playback is successful, related display, breakpoint memory, etc. can be processed.
    GENERAL_PLAYER_ERR_PARM,	    	///Parameter error
    GENERAL_PLAYER_ERR_DECODE_FAIL,		///Decoder startup failed error
    GENERAL_PLAYER_ERR_NO_RAM,			///no ram space error
    GENERAL_PLAYER_ERR_DEV_NOFOUND,		///The specified device was not found
    GENERAL_PLAYER_ERR_DEV_OFFLINE,		///Device is not online error
    GENERAL_PLAYER_ERR_FSCAN,			///Device scan failed
    GENERAL_PLAYER_ERR_FILE_NOFOUND,	///File not found
};

int general_player_init(struct __scan_callback *scan_cb);
void general_player_stop(u8 fsn_release);
int general_play_by_sculst(char *logo, u32 sclust);
void general_player_exit();
void general_player_test();
int general_player_scandisk_break(void);
#endif
