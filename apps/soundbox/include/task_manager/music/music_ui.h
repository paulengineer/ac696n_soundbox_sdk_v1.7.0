#ifndef _MUSIC_UI_H__
#define _MUSIC_UI_H__

#if MUSIC_AB_RPT_EN
#define DECODE_AB_REPEAT 1
#else
#define DECODE_AB_REPEAT 0
#endif


typedef enum {
    SD0_DEVICE = 0x00,
    SD1_DEVICE,
    USB_DEVICE,
    NO_DEVICE = 0xff,
} UI_DEVICE;

#define   MUSIC_OPT_BIT_PLAY       (0<<0)
#define   MUSIC_OPT_BIT_DEL        (1<<0)
#define   MUSIC_OPT_BIT_PAUSE      (1<<1)
#define   MUSIC_OPT_BIT_FF         (1<<2)
#define   MUSIC_OPT_BIT_FR         (1<<3)
#define   MUSIC_OPT_BIT_SEL        (1<<4)

typedef struct _MUSIC_DIS_VAR {
    UI_DEVICE ui_curr_device;//Plugged device type
    u32 ui_curr_file;//Current file serial number
    u32 ui_total_file;//Total number of files
    u32 play_time;//play time
    void *file;//file handle
    u8  *eq_mode;
    u8  *play_mode;//Playback type, sequential playback, single loop, AB repeat, random
    u8 opt_state;//Playback status: pause, play, fast forward, rewind
    u8 lrc_flag;

} MUSIC_DIS_VAR;


#endif
