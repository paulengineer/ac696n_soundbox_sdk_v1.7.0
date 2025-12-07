#ifndef _EQ_FUNC_DEFINE_H
#define _EQ_FUNC_DEFINE_H

#include "generic/typedef.h"

extern u32 EQ_PRIV_SECTION_NUM;
extern u32 EQ_SECTION_NUM;
extern const int const_eq_debug;
extern const int config_audio_drc_en;
extern const int config_audio_eq_en;
enum {
    EQ_EN = BIT(0),//Eq mode enable
    EQ_SUPPORT_OLD_VER_EN = BIT(1),//ac700N, enabling this bit can be version 0.7.1.0, 0.7.1.1
    EQ_LITE_VER_EN = BIT(2),//The streamlined version of the eq driver does not support asynchronous, does not support the default effect switching interface, and only supports file parsing.
    EQ_ONLINE_EN = BIT(3),  //Online debugging module enable
    EQ_FILE_EN = BIT(4),//Open to support file parsing. If closed, you can only use the default effect table to do eq.
    EQ_FILE_SWITCH_EN = BIT(5),//Open the eq cfg hw.bin file to switch the update effect
    EQ_HIGH_BASS_EN  = BIT(6),//Eq’s internal integrated treble and bass interface enables
    EQ_HIGH_BASS_FADE_EN = BIT(7),//Eq internally integrates high and low bass fade-in and fade-out effect modes to enable, and is used with config audio eq fade step
    EQ_FILTER_COEFF_FADE_EN = BIT(8),//Eq default coefficient table effect switching, or online debugging effect update, use the fade-in and fade-out method to avoid noise problems caused by gain jumps
    EQ_FILTER_COEFF_LIMITER_ZERO_EN = BIT(9),//
    EQ_HW_UPDATE_COEFF_ONLY_EN = BIT(10),// If there are free segments available, there is no need to switch coefficients */
    EQ_HW_LR_ALONE = BIT(11),//// The left and right channels are processed separately with bit(10), and can be enabled or disabled at the same time.
    EQ_SUPPORT_32BIT_SYNC_EN = BIT(12),//// Support synchronous mode 32biteq
    EQ_SUPPORT_MULIT_CHANNEL_EN = BIT(13),//Does AC699N, AC700N eq support multi-channel (3~8) Open: Supported Close: Only supports 1~2 channels
    EQ_HW_CROSSOVER_TYPE0_EN  = BIT(14),//Supports hardware dividers, and the dividers are listed using sequence in sequence, bit(13) needs to be enabled.
    EQ_HW_CROSSOVER_TYPE1_EN  = BIT(15),//The hardware frequency divider uses the block output method, which will increase mem (this method only supports mono channel processing)
    EQ_LR_DIVIDE_EN = BIT(16),//Eq splits the left and right channel effects, which may be used when using four channels
    EQ_ONLINE_FILE_SAVE = BIT(17),//Eq online debugging saved to vm enable
    EQ_DRC_PROCESS_SPLIT = BIT(18),//Eq/drc node processing, support splitting
};

#define config_audio_eq_online_en      (config_audio_eq_en & EQ_ONLINE_EN)
#define config_audio_eq_file_en        (config_audio_eq_en & EQ_FILE_EN)
#define config_audio_eq_file_sw_en     (config_audio_eq_en & EQ_FILE_SWITCH_EN)
#define config_filter_coeff_fade_en    (config_audio_eq_en & EQ_FILTER_COEFF_FADE_EN)
#define config_high_bass_en            (config_audio_eq_en & EQ_HIGH_BASS_EN)
#define config_audio_eq_fade_en        (config_audio_eq_en & EQ_HIGH_BASS_FADE_EN)
#define config_filter_coeff_limit_zero (config_audio_eq_en & EQ_FILTER_COEFF_LIMITER_ZERO_EN)
#define HW_EQ_UPDATE_COEFF_ONLY_EN     (config_audio_eq_en & EQ_HW_UPDATE_COEFF_ONLY_EN)
#define HW_EQ_LR_ALONE                 (config_audio_eq_en & EQ_HW_LR_ALONE)
#define SUPPORT_32BIT_SYNC_EQ          (config_audio_eq_en & EQ_SUPPORT_32BIT_SYNC_EN)
#define hw_eq_support_multi_channels   (config_audio_eq_en & EQ_SUPPORT_MULIT_CHANNEL_EN)
#define hw_crossover_type0             (config_audio_eq_en & EQ_HW_CROSSOVER_TYPE0_EN)
#define hw_crossover_type1             (config_audio_eq_en & EQ_HW_CROSSOVER_TYPE1_EN)
#define config_eq_lite_en              (config_audio_eq_en & EQ_LITE_VER_EN)
#define config_eq_support_old_ver_en   (config_audio_eq_en & EQ_SUPPORT_OLD_VER_EN)
#define config_divide_en               (config_audio_eq_en & EQ_LR_DIVIDE_EN)
#define config_eq_online_file_save     (config_audio_eq_en & EQ_ONLINE_FILE_SAVE)
#define config_eq_drc_process_split    (config_audio_eq_en & EQ_DRC_PROCESS_SPLIT)

extern const int config_audio_drc_en;
enum {
    DRC_EN = BIT(0),   //drc enable
    DRC_NBAND_MERGING_ASM_EN = BIT(1),//After drc multi-band processing, multi-band merging uses assembly acceleration
    DRC_NBAND_DIS = BIT(2),//Close drc multi-band
    DRC_LIMITER_DIS = BIT(3),//Turn off drc limiter
    DRC_COMPRESSOF_DIS = BIT(4),//Turn off drc compressor
    WDRC_TYPE_EN = BIT(5),//Wdrc enable
};

#define config_drc_limiter_en         (!(config_audio_drc_en & DRC_LIMITER_DIS))
#define config_drc_compressor_en      (!(config_audio_drc_en & DRC_COMPRESSOF_DIS))
#define config_drc_nband_en           (!(config_audio_drc_en & DRC_NBAND_DIS))
#define config_drc_nband_merg_asm_en  (!(config_audio_drc_en & DRC_NBAND_MERGING_ASM_EN))
#define config_wdrc_en                (config_audio_drc_en & WDRC_TYPE_EN)


#endif
