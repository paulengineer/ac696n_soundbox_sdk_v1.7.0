#ifndef __SMARTBOX_MISC_SETTING__
#define __SMARTBOX_MISC_SETTING__

#include "system/includes.h"

#define REGISTER_APP_MISC_SETTING_OPT(smart_misc_opt) \
int smart_misc_opt##_setting_init(void) {\
   return register_smartbox_setting_misc_setting(&smart_misc_opt);\
}\
late_initcall(smart_misc_opt##_setting_init);

#define SMARTBOX_REVERBERATION_SETTING	1
#define SMARTBOX_DRC_VAL_SETTING		1
#define SMARTBOX_KARAOKE_SOUND_EFFECT	1
#define SMARTBOX_KARAOKE_ATMOSPHERE		1
#define SMARTBOX_KARAOKE_SOUND_PARAM	1

enum {
    MISC_SETTING_REVERBERATION = 0,
    MISC_SETTING_DRC_VAL = 1,
    MISC_SETTING_MASK_MAX, // Only supports up to 32
};

#pragma pack(1)
typedef struct _SMARTBOX_MISC_SETTING_OPT {
    struct _SMARTBOX_MISC_SETTING_OPT *next;
    bool be_notify_app;	// Whether it is necessary to notify the app after receiving the data and updating the effect. If it is necessary to notify the app, set it to 1
    u32 misc_data_len;
    int misc_setting_type;
    int misc_syscfg_id;

    // misc_set_setting function parameters:
    // misc_setting: incoming data
    // is_conversion: 1 -Conversion is required, from big endian to little endian
    // 				   0 -no conversion required
    int (*misc_set_setting)(u8 *misc_setting, u8 is_conversion);

    // misc_get_setting function parameters:
    // misc_setting: outgoing data
    // is_conversion: 1 -Conversion required, from little endian to big endian
    // 				   0 -no conversion required
    int (*misc_get_setting)(u8 *misc_setting, u8 is_conversion);
    int (*misc_state_update)(u8 *misc_setting);	// Parameters are used to determine whether the current update is setting state (not empty) or initialization/synchronization (not empty)

    // The above is required, the following is optional
    int (*misc_custom_setting_init)(void);
    int (*misc_custom_write_vm)(u8 *misc_setting);
    int (*misc_custom_key_event_callback_deal)(int event, void *param);
    int (*misc_custom_setting_release)(void);
} SMARTBOX_MISC_SETTING_OPT;
#pragma pack()

int register_smartbox_setting_misc_setting(void *misc_setting);
#endif
