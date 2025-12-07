/*******************************************************************************************
  File: audio_dig_vol.h
  By: LinHaibin
  brief: Data digital volume and group management
         mem : sizeof(audio_dig_vol_hdl) + 12 *channels (Byte)
         mips: 6MHz /44100 points /2ch /sec (soft)
               3MHz /44100 points /2ch /sec (asm)
  Email: linhaibin@zh-jieli.com
  date: Fri, 24 Jul 2020 18:00:39 +0800
********************************************************************************************/
#ifndef _AUDIO_DIG_VOL_H_
#define _AUDIO_DIG_VOL_H_


#define AUDIO_DIG_VOL_CH(x)     (BIT(x))
#define AUDIO_DIG_VOL_ALL_CH    (0xFFFF)

typedef struct _audio_dig_vol_param {
    u8  vol_start;          // Starting volume level after turning on digital volume
    u8  vol_max;            // Maximum volume level for digital volume
    u8  ch_total;           // Total number of audio data channels
    u8  fade_en;            // Fade enabled
    u16 fade_points_step;   // Fade in and out point step size
    u16 fade_gain_step;     // Fade gain step size
    u16 *vol_list;          // Customize the volume level gain mapping table, if null, use the default
} audio_dig_vol_param;

/*******************************************************
*Function name: audio_dig_vol_entry_get
*Description: Get the digital volume data stream entry handle
*Parameter:
*@_hdl digital volume handle
*Return: return handle, NULL: failure
*******************************************************/
extern void *audio_dig_vol_entry_get(void *_hdl);

/*******************************************************
*Function name: audio_dig_vol_open
*Description: Create a new digital volume handle
*Parameter:
*   @param configuration
*Return: return handle, NULL: failed to open
*******************************************************/
extern void *audio_dig_vol_open(audio_dig_vol_param *param);

/*******************************************************
*Function name: audio_dig_vol_run
*Description: Digital volume calculation
*Parameter:
*@_hdl handle
*@data data address
*@len data byte length
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_run(void *hdl, s16 *data, u32 len);

/*******************************************************
*Function name: audio_dig_vol_set
*Description: Digital volume volume level setting
*Parameter:
*@_hdl handle
*@channel channel (BIT(0) corresponds to channel 0, supports multiple simultaneous settings)
*@vol volume level
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_set(void *hdl, u32 channel, u8 vol);

/*******************************************************
*Function name: audio_dig_vol_get
*Description: Get digital volume level
*Parameter:
*@_hdl handle
*@channel channel (BIT(0) corresponds to channel 0, and so on)
*Return: The volume level of the channel -1: Error
********************************************************/
extern int audio_dig_vol_get(void *hdl, u32 channel);

/*******************************************************
*Function name: audio_dig_vol_skip
*Description: Digital volume skips calculation (no data operation)
*Parameter:
*@_hdl handle
*@channel channel (BIT(0) corresponds to channel 0, and so on)
*@skip_en 1: skip 0: normal calculation
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_skip(void *hdl, u32 channel, u8 skip_en);

/*******************************************************
*Function name: audio_dig_vol_fade
*Description: Digital volume fade in and out enable
*Parameter:
*@_hdl handle
*@channel channel (BIT(0) corresponds to channel 0, and so on)
*@fade_en 1: enable 0: disable
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_fade(void *hdl, u32 channel, u8 fade_en);


/*******************************************************
*Function name: audio_dig_vol_close
*Description: Digital volume handle is closed
*Parameter:
*@_hdl handle
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_close(void *_hdl);


/******************************************************************************
                audio digital vol Access audio stream demo

INCLUDE:
    #include "application/audio_dig_vol.h"
    void *digvol_last = NULL;
    void *digvol_last_entry = NULL;

OPEN:
    audio_dig_vol_param digvol_last_param = {
        .vol_start = 30,
        .vol_max = 30,
        .ch_total = 2,
        .fade_en = 1,
        .fade_points_step = 5,
        .fade_gain_step = 10,
        .vol_list = NULL,
    };
    digvol_last = audio_dig_vol_open(&digvol_last_param);
    digvol_last_entry = audio_dig_vol_entry_get(digvol_last);
    entries[entry_cnt++] = digvol_last_entry;

SET:
    audio_dig_vol_set(digvol_last, AUDIO_DIG_VOL_CH(0), vol);

CLOSE:
    audio_stream_del_entry(digvol_last_entry);
    audio_dig_vol_close(digvol_last);

******************************************************************************/

/*******************************************************
*Function name: audio_dig_vol_group_open
*Description: Create a new digital volume group
*Parameter:
*Return: return handle, NULL: failed to open
********************************************************/
extern void *audio_dig_vol_group_open(void);

/*******************************************************
*Function name: audio_dig_vol_group_add
*Description: Add a digital volume member
*Parameter:
*@group_head digital volume group handle
*@dig_vol_hdl Handle of digital volume member
*@logo member identification string
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_group_add(void *group_head, void *dig_vol_hdl, char *logo);

/*******************************************************
*Function name: audio_dig_vol_group_del
*Description: Delete a digital volume member
*Parameter:
*@group_head digital volume group handle
*@logo member identification string
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_group_del(void *group_head, char *logo);

/*******************************************************
*Function name: audio_dig_vol_group_close
*Description: Digital volume group disbanded
*Parameter:
*@group_head digital volume group handle
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_group_close(void *group_head);


/*******************************************************
*Function name: audio_dig_vol_group_vol_set
*Description: Set the digital volume of digital volume members
*Parameter:
*@group_head digital volume group handle
*@logo member identification string
*@channel channel (BIT(0) corresponds to channel 0, supports multiple simultaneous settings)
*@vol volume level
*Return: 0: normal other: error
********************************************************/
int audio_dig_vol_group_vol_set(void *group_head, char *logo, u32 channel, u8 vol);

/*******************************************************
*Function name: audio_dig_vol_group_vol_set_by_head
*Description: Set the digital volume of the digital volume member (match the front part of the logo)
*Parameter:
*@group_head digital volume group handle
*@head The front part of the member identification string
*@channel channel (BIT(0) corresponds to channel 0, supports multiple simultaneous settings)
*@vol volume level
*Return: 0: normal other: error
********************************************************/
int audio_dig_vol_group_vol_set_by_head(void *group_head, char *head, u32 channel, u8 vol);

/*******************************************************
*Function name: audio_dig_vol_group_hdl_get
*Description: Get the digital volume handle of the digital volume member
*Parameter:
*@group_head digital volume group handle
*@logo member identification string
*Return: return handle NULL: error
********************************************************/
extern void *audio_dig_vol_group_hdl_get(void *group_head, char *logo);

/*******************************************************
*Function name: audio_dig_vol_group_dodge
*Description: Dodge
*Parameter:
*@group_head digital volume group handle
*@logo specifies the member identification string
*@weight specifies member weight
*@other_weight weight of other members
*Return: 0: normal other: error
********************************************************/
extern int audio_dig_vol_group_dodge(void *group_head, char *logo, u8 weight, u8 other_weight);

/******************************************************************************
                audio digital group demo

OPEN:
    void *dig_vol_group1;
    dig_vol_group1 = audio_dig_vol_group_open();

ADD:
    audio_dig_vol_group_add(dig_vol_group1, dig_vol_hdl1 ,"dig_vol_1");
    audio_dig_vol_group_add(dig_vol_group1, dig_vol_hdl2 ,"dig_vol_2");
    audio_dig_vol_group_add(dig_vol_group1, dig_vol_hdl3 ,"dig_vol_3");

DEL:
    audio_dig_vol_group_del(dig_vol_group1, "dig_vol_2");

CLOSE:
    audio_dig_vol_group_close(dig_vol_group1);

DODGE:
    audio_dig_vol_group_dodge(dig_vol_group1, "dig_vol_1", 100, 0);         // dodge
    audio_dig_vol_group_dodge(dig_vol_group1, "dig_vol_1", 100, 100);       // no dodge

******************************************************************************/

#endif  // #ifndef _AUDIO_DIG_VOL_H_
