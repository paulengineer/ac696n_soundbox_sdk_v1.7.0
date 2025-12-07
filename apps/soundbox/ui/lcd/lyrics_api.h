#ifndef __LYRICS_API_H__
#define __LYRICS_API_H__

#include "ui/lyrics.h"
#include "ui/ui.h"

///<Save lyrics time tags to flash, which can solve the incompatibility problem of longer lyrics files. To enable this function, you need to do the following:
//1. Configure the isd_tools.cfg file (refer to vm interval allocation, LRIF_LEN is set to 64K by default)
//		LRIF_ADDR=AUTO;
//		LRIF_LEN=0x10000;
//		LRIF_OPT=1;
//2. Enable LRC_ENABLE_SAVE_LABEL_TO_FLASH
//3. Configure the time tag temporary cache buf size LABEL_TEMP_BUF_LEN (2048 means that a lyric file containing a maximum of 1024 time tags can be interpreted)
//Note: If the flash space is not enough, LRC_ENABLE_SAVE_LABEL_TO_FLASH cannot be used, but it is not compatible with long lyrics files.
#define LRC_ENABLE_SAVE_LABEL_TO_FLASH		1  //Whether to enable saving lyrics time tags to flash, 1: Save, 0: Do not save


//Macro definition area
#define LRC_DISPLAY_TEXT_ID   DVcTxt1_11
#define LRC_DISPLAY_TEXT_LEN   32

#define  ONCE_READ_LENGTH     ALIGN_4BYTE(128)   ///<Involves memory alignment issues, the best value is a multiple of 4 (the maximum allowed value is 255)
#define  ONCE_DIS_LENGTH      ALIGN_4BYTE(64)    ///Display cache length of lyrics
#define  LABEL_TEMP_BUF_LEN   ALIGN_4BYTE(2048)  ///Temporarily use 2k cache time tags


#if(CONFIG_UI_STYLE == STYLE_JL_SOUNDBOX)
#define LRC_TEXT_ID_FIR  MUSIC_FILE             //Modify based on the id number of the actual text box
#define LRC_TEXT_ID_SEC  MUSIC_LYRICS 			//Modify based on the id number of the actual text box
#endif

extern int lrc_init(void);
extern void lrc_exit(void);
extern int lrc_find(FILE *file, FILE **newFile, void *ext_name);
extern bool lrc_analysis_api(FILE *file, FILE **newFile);
extern void lrc_set_analysis_flag(u8 flag);
extern bool lrc_show_api(int text_id, u16 dbtime_s, u8 btime_100ms);
extern bool lrc_get_api(u16 dbtime_s, u8 btime_100ms);

#endif//__LYRICS_API_H__
