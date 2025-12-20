
#include "system/includes.h"
#include "media/includes.h"
#include "app_config.h"
#include "clock_cfg.h"
#include "media/audio_eq_drc_apply.h"
#include "audio_eq_drc_demo.h"
#include "media/effects_adj.h"
#include "audio_effect/audio_sound_track_2_p_x.h"
#include "audio_eff_default_parm.h"

#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
struct music_parm_tool_set music_mode[mode_add];//music mode
#if TCFG_DYNAMIC_EQ_ENABLE
struct music_eq2_tool music_eq2_parm[mode_add];//Second eq in music mode
#endif
struct phone_parm_tool_set phone_mode[4];//Call uplink and downlink mode 0: Downlink wide 1: Downlink narrow 2: Uplink wide 3: Uplink narrow
#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
struct music_eq_tool rl_eq_parm[mode_add];//Rl channel eq
struct nband_drc rl_drc_parm[mode_add];//Rl channel drc
struct music_eq_tool fr_eq_parm[mode_add];//Fr channel eq
struct music_eq_tool rr_eq_parm[mode_add];//Rr channel eq
#endif
#if defined(MUSIC_EXT_EQ_AFTER_DRC) && MUSIC_EXT_EQ_AFTER_DRC
struct eq_tool muisc_ext_eq[mode_add];
#endif

extern u32 __app_movable_slot4_start[];
extern u32 __app_movable_slot_end[];
extern u8 __movable_region4_start[];
extern u8 __movable_region_end[];
static u8 *audio_drc_code_run_addr = NULL;
static u32 *start_of_region = NULL; // Record the starting address of the area where the current code is located
/*
 *drc part of the code is dynamically loaded into ram
 * */
void audio_drc_code_movable_load()
{
#if AUDIO_EFFECTS_DRC_AT_RAM
    int code_size = __movable_region_end - __movable_region4_start;
    g_printf("code_size:%d\n", code_size);
    mem_stats();
    if (code_size && audio_drc_code_run_addr == NULL) {
        audio_drc_code_run_addr = phy_malloc(code_size);
    }
    if (audio_drc_code_run_addr) {
        g_printf("audio_drc_code_run_addr:0x%x\n", audio_drc_code_run_addr);
        code_movable_load(__movable_region4_start, code_size, audio_drc_code_run_addr, __app_movable_slot4_start, __app_movable_slot_end, &start_of_region);
        mem_stats();
    }
#endif
}

void audio_drc_code_movable_unload()
{
#if AUDIO_EFFECTS_DRC_AT_RAM
    if (audio_drc_code_run_addr) {
        mem_stats();
        g_printf("audio_drc_code_run_addr >>>>>>");
        code_movable_unload(__movable_region4_start, __app_movable_slot4_start, __app_movable_slot_end, &start_of_region);
        phy_free(audio_drc_code_run_addr);
        audio_drc_code_run_addr = NULL;
        mem_stats();
    }
#endif
}

#if 0
//Coefficient switching
void eq_sw_demo()
{
    eq_mode_sw();//Seven default coefficient switching
}

//Get the current eq coefficient table type
void eq_mode_get_demo()
{
    u8 mode ;
    mode = eq_mode_get_cur();
}
//Macro TCFG_USE_EQ_FILE with 0
//Dynamic update of custom coefficient table
//This demo shows how to update the center cutoff frequency, gain, and total gain. If you need to set more parameters, please check the demo of the eq_config.h header file.
void eq_update_demo()
{
    eq_mode_set_custom_info(0, 200, 2);//Segment 0, 200Hz center cut-off frequency, 2db
    eq_mode_set_custom_info(5, 2000, 2);//Segment 5, 2000Hz center cut-off frequency, 2db

    cur_eq_set_global_gain(AEID_MUSIC_EQ, -1);//-1 means -1dB
    eq_mode_set(EQ_MODE_CUSTOM);//Set coefficients and total gain update
}

#endif

//User-defined eq drc coefficient
static const struct eq_seg_info your_audio_out_eq_tab[] = {//2-stage coefficient
    {0, EQ_IIR_TYPE_BAND_PASS, 125,   0, 0.7f},
    {1, EQ_IIR_TYPE_BAND_PASS, 12000, 0, 0.7f},
};
static int your_eq_coeff_tab[2][5];//The length of the 2-segment eq coefficient table
/*----------------------------------------------------------------------------*/
/**@brief User-defined eq coefficient callback
   @param eq: handle
   @param sr: sampling rate
   @param info: coefficient address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int eq_get_filter_info_demo(void *_eq, int sr, struct audio_eq_filter_info *info)
{
    if (!sr) {
        sr = 44100;
    }
#if TCFG_EQ_ENABLE
    local_irq_disable();
    u8 nsection = ARRAY_SIZE(your_audio_out_eq_tab);
    for (int i = 0; i < nsection; i++) {
        eq_seg_design((struct eq_seg_info *)&your_audio_out_eq_tab[i], sr, your_eq_coeff_tab[i]);//Recalculate the eq coefficient table according to the sampling rate to obtain the applicable coefficient table
    }
    local_irq_enable();
    info->L_coeff = info->R_coeff = (void *)your_eq_coeff_tab;//Coefficient pointer assignment
    info->L_gain = info->R_gain = 0;//Fill in the total gain, which can be modified by the user (20~20db). Note that there is a risk of distortion if it is greater than 0db.
    info->nsection = nsection;//The number of Eq segments is filled in according to the coefficient table provided. The example is 2.
#endif//TCFG_EQ_ENABLE

    return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief After updating the custom eq coefficient, you need to use this function to update the coefficient to the eq module
   @param *_drc: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void eq_filter_info_update_demo(void *_eq)
{
#if TCFG_EQ_ENABLE
    struct audio_eq *eq = (struct audio_eq *)_eq;
    local_irq_disable();
    if (eq) {
        eq->updata = 1;
    }
    local_irq_enable();
#endif//TCFG_EQ_ENABLE

}

/*----------------------------------------------------------------------------*/
/**@brief After updating the custom limiter coefficient, you need to use this function to update the coefficient to the drc module
   @param *_drc: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void drc_filter_info_update_demo(void *_drc)
{
#if TCFG_DRC_ENABLE
    struct audio_drc *drc = (struct audio_drc *)_drc;
    local_irq_disable();
    if (drc) {
        drc->updata = 1;
    }
    local_irq_enable();
#endif//TCFG_DRC_ENABLE

}

struct audio_eq *music_eq_open(u32 sample_rate, u8 ch_num)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_MUSIC_EQ;
    u8 tar = 0;
    parm.max_nsection = music_mode[tar].eq_parm.seg_num;
    parm.nsection = music_mode[tar].eq_parm.seg_num;
    parm.seg = music_mode[tar].eq_parm.seg;
    parm.global_gain = music_mode[tar].eq_parm.global_gain;

#if !SOUND_TRACK_2_P_X_CH_CONFIG && TCFG_EQ_DIVIDE_ENABLE
    //The number of EQ segments of the left and right channels must be consistent
    if (music_mode[tar].eq_parm.seg_num > fr_eq_parm[tar].seg_num) {
        fr_eq_parm[tar].seg_num	= music_mode[tar].eq_parm.seg_num;
    } else {
        music_mode[tar].eq_parm.seg_num = fr_eq_parm[tar].seg_num;
    }
    parm.max_nsection = fr_eq_parm[tar].seg_num;
    parm.nsection = fr_eq_parm[tar].seg_num;
    parm.seg_r = fr_eq_parm[tar].seg;
    parm.global_gain_r = fr_eq_parm[tar].global_gain;
#endif


#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) && AUDIO_DRC_CUT_DOWN_ENABLE
    parm.out_32bit = 0;//Turn off 32bit width output
    parm.no_wait = 0;
#endif


    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
    return NULL;
}

void music_eq_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}

struct audio_eq *music_eq2_open(u32 sample_rate, u8 ch_num)
{
#if TCFG_DYNAMIC_EQ_ENABLE
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_MUSIC_EQ2;
    u8 tar = 0;
    parm.max_nsection = music_eq2_parm[tar].seg_num;
    parm.nsection = music_eq2_parm[tar].seg_num;
    parm.seg = music_eq2_parm[tar].seg;
    parm.global_gain = music_eq2_parm[tar].global_gain;
    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
#endif
    return NULL;
}

void music_eq2_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}

struct audio_eq *linein_eq2_open(u32 sample_rate, u8 ch_num)
{
#if TCFG_DYNAMIC_EQ_ENABLE
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_AUX_EQ2;
    u8 tar = 1;
    parm.max_nsection = music_eq2_parm[tar].seg_num;
    parm.nsection = music_eq2_parm[tar].seg_num;
    parm.seg = music_eq2_parm[tar].seg;
    parm.global_gain = music_eq2_parm[tar].global_gain;
    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
#endif
    return NULL;
}

void linein_eq2_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}


struct audio_drc *music_drc_open(u32 sample_rate, u8 ch_num)
{
#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    return NULL;
#endif
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
    parm.out_32bit = 1;
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_MUSIC_DRC;
#if defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 1)
    parm.nband = CROSSOVER_EN;//
#elif defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 2)
    parm.nband = CROSSOVER_EN | MORE_BAND_EN;//
#endif/*TCFG_AUDIO_MDRC_ENABLE*/
    u8 tar = 0;
    parm.crossover = &music_mode[tar].drc_parm.crossover;
    parm.wdrc = music_mode[tar].drc_parm.wdrc_parm;
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#endif/*TCFG_DRC_ENABLE*/
    return NULL;
}

void music_drc_close(struct audio_drc *drc)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#endif
}



struct audio_eq *esco_eq_open(u32 sample_rate, u8 ch_num, u8 bit_wide)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = bit_wide;//32bit width output
#endif
    parm.no_wait = 0;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_ESCO_DL_EQ;
    u8 index = 0;
    if (sample_rate == 8000) { //narrowband
        index = 1;
    }
    parm.max_nsection = phone_mode[index].eq_parm.seg_num;
    parm.nsection = phone_mode[index].eq_parm.seg_num;
    parm.seg = phone_mode[index].eq_parm.seg;
    parm.global_gain = phone_mode[index].eq_parm.global_gain;
    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
    return NULL;
}

void esco_eq_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}

struct audio_drc *esco_drc_open(u32 sample_rate, u8 ch_num, u8 bit_wide)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
#if defined(TCFG_PHONE_DRC_ENABLE)&&TCFG_PHONE_DRC_ENABLE
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
    parm.out_32bit = bit_wide;
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_ESCO_DL_DRC;
    u8 index = 0;
    if (sample_rate == 8000) { //narrowband
        index = 1;
    }
    parm.wdrc = &phone_mode[index].drc_parm;
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#else
    audio_drc_code_movable_unload();
#endif
#endif/*TCFG_DRC_ENABLE*/
    return NULL;
}

void esco_drc_close(struct audio_drc *drc)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
#if defined(TCFG_PHONE_DRC_ENABLE)&&TCFG_PHONE_DRC_ENABLE
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#else
    audio_drc_code_movable_load();
#endif
#endif/*TCFG_DRC_ENABLE*/
}
//2.1/2.2 channel, bass total gain adjustment
__attribute__((weak))
void low_bass_set_global_gain(float left_global_gain, float right_global_gain)
{
    cur_eq_set_global_gain(AEID_MUSIC_RL_EQ, left_global_gain);
    cur_eq_right_ch_set_global_gain(AEID_MUSIC_RL_EQ, right_global_gain);
}

struct audio_eq *music_eq_rl_rr_open(u32 sample_rate, u8 ch_num)
{
#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
#if defined(SOUND_TRACK_2_P_X_CH_CONFIG) &&SOUND_TRACK_2_P_X_CH_CONFIG && HIGH_GRADE_LOW_PASS_FILTER_EN
    parm.cb = low_bass_eq_get_filter_info_demo;
#else
    parm.cb = eq_get_filter_info;
#endif
    parm.sr = sample_rate;
    parm.eq_name = AEID_MUSIC_RL_EQ;
    u8 tar = 0;
    parm.max_nsection = rl_eq_parm[tar].seg_num;
    parm.nsection = rl_eq_parm[tar].seg_num;
    parm.seg = rl_eq_parm[tar].seg;
    parm.global_gain = rl_eq_parm[tar].global_gain;

#if !SOUND_TRACK_2_P_X_CH_CONFIG && TCFG_EQ_DIVIDE_ENABLE
    //The number of EQ segments of the left and right channels must be consistent
    if (rl_eq_parm[tar].seg_num > rr_eq_parm[tar].seg_num) {
        rr_eq_parm[tar].seg_num	= rl_eq_parm[tar].seg_num;
    } else {
        rl_eq_parm[tar].seg_num = rr_eq_parm[tar].seg_num;
    }
    parm.max_nsection = rr_eq_parm[tar].seg_num;
    parm.nsection = rr_eq_parm[tar].seg_num;
    parm.seg_r = rr_eq_parm[tar].seg;
    parm.global_gain_r = rr_eq_parm[tar].global_gain;
#endif



#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    parm.out_32bit = 0;//Turn off 32bit width output
    parm.no_wait = 0;
#endif

    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
#endif
    return NULL;
}

void music_eq_rl_rr_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}

struct audio_eq *aux_eq_rl_rr_open(u32 sample_rate, u8 ch_num)
{

#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
#if defined(SOUND_TRACK_2_P_X_CH_CONFIG) &&SOUND_TRACK_2_P_X_CH_CONFIG && HIGH_GRADE_LOW_PASS_FILTER_EN
    parm.cb = low_bass_eq_get_filter_info_demo;
#else
    parm.cb = eq_get_filter_info;
#endif
    parm.sr = sample_rate;
    parm.eq_name = AEID_AUX_RL_EQ;
    u8 tar = 1;
    parm.max_nsection = rl_eq_parm[tar].seg_num;
    parm.nsection = rl_eq_parm[tar].seg_num;
    parm.seg = rl_eq_parm[tar].seg;
    parm.global_gain = rl_eq_parm[tar].global_gain;

#if !SOUND_TRACK_2_P_X_CH_CONFIG && TCFG_EQ_DIVIDE_ENABLE
    //The number of EQ segments of the left and right channels must be consistent
    if (rl_eq_parm[tar].seg_num > rr_eq_parm[tar].seg_num) {
        rr_eq_parm[tar].seg_num	= rl_eq_parm[tar].seg_num;
    } else {
        rl_eq_parm[tar].seg_num = rr_eq_parm[tar].seg_num;
    }
    parm.max_nsection = rr_eq_parm[tar].seg_num;
    parm.nsection = rr_eq_parm[tar].seg_num;
    parm.seg_r = rr_eq_parm[tar].seg;
    parm.global_gain_r = rr_eq_parm[tar].global_gain;
#endif



#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    parm.out_32bit = 0;//Turn off 32bit width output
    parm.no_wait = 0;
#endif

    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
#endif
    return NULL;
}

void aux_eq_rl_rr_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}


struct audio_drc *music_drc_rl_rr_open(u32 sample_rate, u8 ch_num)
{
#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    return NULL;
#endif

#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
    parm.out_32bit = 1;
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_MUSIC_RL_DRC;
#if !SOUND_TRACK_2_P_X_CH_CONFIG//2.1 channel bass does not turn on multiband
#if defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 1)
    parm.nband = CROSSOVER_EN;//
#elif defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 2)
    parm.nband = CROSSOVER_EN | MORE_BAND_EN;//
#endif/*TCFG_AUDIO_MDRC_ENABLE*/
#endif/*SOUND_TRACK_2_P_X_CH_CONFIG*/
    u8 tar = 0;
    parm.crossover = &rl_drc_parm[tar].crossover;//Parameters need to be modified
    parm.wdrc = rl_drc_parm[tar].wdrc_parm;
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#endif/*TCFG_DRC_ENABLE*/
#endif
    return NULL;
}

void music_drc_rl_rr_close(struct audio_drc *drc)
{
#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#endif
}

struct audio_drc *aux_drc_rl_rr_open(u32 sample_rate, u8 ch_num)
{
#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    return NULL;
#endif

#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
    parm.out_32bit = 1;
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_AUX_RL_DRC;

#if !SOUND_TRACK_2_P_X_CH_CONFIG//2.1 channel bass does not turn on multiband
#if defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 1)
    parm.nband = CROSSOVER_EN;//
#elif defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 2)
    parm.nband = CROSSOVER_EN | MORE_BAND_EN;//
#endif/*TCFG_AUDIO_MDRC_ENABLE*/
#endif/*SOUND_TRACK_2_P_X_CH_CONFIG*/
    u8 tar = 1;
    parm.crossover = &rl_drc_parm[tar].crossover;//Parameters need to be modified
    parm.wdrc = rl_drc_parm[tar].wdrc_parm;
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#endif/*TCFG_DRC_ENABLE*/
#endif
    return NULL;
}

void aux_drc_rl_rr_close(struct audio_drc *drc)
{
#if (TCFG_AUDIO_DAC_CONNECT_MODE == DAC_OUTPUT_FRONT_LR_REAR_LR)
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#endif
}



#if defined(LINEIN_MODE_SOLE_EQ_EN) && LINEIN_MODE_SOLE_EQ_EN
struct audio_eq *linein_eq_open(u32 sample_rate, u8 ch_num)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_AUX_EQ;
    u8 tar = 1;
    parm.max_nsection = music_mode[tar].eq_parm.seg_num;
    parm.nsection = music_mode[tar].eq_parm.seg_num;
    parm.seg = music_mode[tar].eq_parm.seg;
    parm.global_gain = music_mode[tar].eq_parm.global_gain;

#if !SOUND_TRACK_2_P_X_CH_CONFIG && TCFG_EQ_DIVIDE_ENABLE
    //The number of EQ segments of the left and right channels must be consistent
    if (music_mode[tar].eq_parm.seg_num > fr_eq_parm[tar].seg_num) {
        fr_eq_parm[tar].seg_num	= music_mode[tar].eq_parm.seg_num;
    } else {
        music_mode[tar].eq_parm.seg_num = fr_eq_parm[tar].seg_num;
    }
    parm.max_nsection = fr_eq_parm[tar].seg_num;
    parm.nsection = fr_eq_parm[tar].seg_num;
    parm.seg_r = fr_eq_parm[tar].seg;
    parm.global_gain_r = fr_eq_parm[tar].global_gain;
#endif



#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    parm.out_32bit = 0;//Turn off 32bit width output
    parm.no_wait = 0;
#endif

    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
    return NULL;
}

void linein_eq_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}

struct audio_drc *linein_drc_open(u32 sample_rate, u8 ch_num)
{
#if defined(AUDIO_DRC_CUT_DOWN_ENABLE) &&AUDIO_DRC_CUT_DOWN_ENABLE
    return NULL;
#endif

#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
    parm.out_32bit = 1;
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_AUX_DRC;

#if defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 1)
    parm.nband = CROSSOVER_EN;//
#elif defined(TCFG_AUDIO_MDRC_ENABLE) && (TCFG_AUDIO_MDRC_ENABLE == 2)
    parm.nband = CROSSOVER_EN | MORE_BAND_EN;//
#endif/*TCFG_AUDIO_MDRC_ENABLE*/
    u8 tar = 1;
    parm.crossover = &music_mode[tar].drc_parm.crossover;
    parm.wdrc = music_mode[tar].drc_parm.wdrc_parm;
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#endif/*TCFG_DRC_ENABLE*/
    return NULL;
}

void linein_drc_close(struct audio_drc *drc)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#endif
}
#endif

#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
struct music_eq_tool high_bass_eq_parm[mode_add] = {0};

struct eq_seg_info high_bass_eq_seg[] = {//Music mode treble and bass, default coefficient table
    {0, EQ_IIR_TYPE_BAND_PASS, 125,   0, 0.7f},
    {1, EQ_IIR_TYPE_BAND_PASS, 12000, 0, 0.3f},
};
struct eq_seg_info aux_high_bass_eq_seg[] = {//Treble and bass in Aux mode, default coefficient table
    {0, EQ_IIR_TYPE_BAND_PASS, 125,   0, 0.7f},
    {1, EQ_IIR_TYPE_BAND_PASS, 12000, 0, 0.3f},
};
#endif

struct audio_eq *high_bass_eq_open(u32 sample_rate, u8 ch_num)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    u8 tar = 0;
    u16 seg_num = high_bass_eq_parm[tar].seg_num;
    for (int i = 0; i < ARRAY_SIZE(high_bass_eq_seg); i++) {
        high_bass_eq_seg[i].index = seg_num + i;
        memcpy(&high_bass_eq_parm[tar].seg[seg_num + i], &high_bass_eq_seg[i], sizeof(struct eq_seg_info));
    }

    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE && TCFG_AUDIO_OUT_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_HIGH_BASS_EQ;
    seg_num += ARRAY_SIZE(high_bass_eq_seg);
    parm.max_nsection = seg_num;
    parm.nsection = seg_num;
    parm.seg = high_bass_eq_parm[tar].seg;
    parm.global_gain = high_bass_eq_parm[tar].global_gain;

    parm.fade = 1;//The difference between high and low gain update is large, which will introduce rattling sound. Here, enable the coefficient to fade in.
    parm.fade_step = 0.4f;//Fade in step (0.1f~1.0f)

    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif /*TCFG_EQ_ENABLE*/
    return NULL;
}

void high_bass_eq_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}
/*
 *index: 0, update bass center frequency freq, gain gain
 *index: 1, update treble center frequency freq, gain gain
 * */
void high_bass_eq_udpate(u8 index, int freq, float gain)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    if (freq) {
        high_bass_eq_seg[index].freq = freq;
    }
    high_bass_eq_seg[index].gain = gain;
    printf("index %d ,gain %d\n", index, (int)gain);

    struct audio_eq *hdl = get_cur_eq_hdl_by_name(AEID_HIGH_BASS_EQ);

    if (hdl) {
        if ((high_bass_eq_seg[index].index == 1) || (high_bass_eq_seg[index].index == 0)) {
            high_bass_eq_seg[index].index += high_bass_eq_parm[0].seg_num;
        }
        cur_eq_set_update(AEID_HIGH_BASS_EQ, &high_bass_eq_seg[index], high_bass_eq_parm[0].seg_num + ARRAY_SIZE(high_bass_eq_seg), 0);
    }
#endif

}



struct audio_eq *high_bass_aux_eq_open(u32 sample_rate, u8 ch_num)
{
    u8 tar = 1;
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    u16 seg_num = high_bass_eq_parm[tar].seg_num;
    for (int i = 0; i < ARRAY_SIZE(aux_high_bass_eq_seg); i++) {
        aux_high_bass_eq_seg[i].index = seg_num + i;
        memcpy(&high_bass_eq_parm[tar].seg[seg_num + i], &aux_high_bass_eq_seg[i], sizeof(struct eq_seg_info));
    }

    struct audio_eq_param parm = {0};
    parm.channels = ch_num;
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE && TCFG_AUDIO_OUT_DRC_ENABLE
    parm.out_32bit = 1;//32bit width output
#endif
    parm.no_wait = 1;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_AUX_HIGH_BASS_EQ;
    seg_num += ARRAY_SIZE(aux_high_bass_eq_seg);
    parm.max_nsection = seg_num;
    parm.nsection = seg_num;
    parm.seg = high_bass_eq_parm[tar].seg;
    parm.global_gain = high_bass_eq_parm[tar].global_gain;

    parm.fade = 1;//The difference between high and low gain update is large, which will introduce rattling sound. Here, enable the coefficient to fade in.
    parm.fade_step = 0.4f;//Fade in step (0.1f~1.0f)

    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif /*TCFG_EQ_ENABLE*/
    return NULL;
}
void high_bass_aux_eq_close(struct audio_eq *eq)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
}

void aux_high_bass_eq_udpate(u8 index, int freq, float gain)
{
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    if (freq) {
        aux_high_bass_eq_seg[index].freq = freq;
    }
    aux_high_bass_eq_seg[index].gain = gain;
    printf("index %d ,gain %d\n", index, (int)gain);

    struct audio_eq *hdl = get_cur_eq_hdl_by_name(AEID_AUX_HIGH_BASS_EQ);

    if (hdl) {
        if ((aux_high_bass_eq_seg[index].index == 1) || (aux_high_bass_eq_seg[index].index == 0)) {
            aux_high_bass_eq_seg[index].index += high_bass_eq_parm[1].seg_num;
        }
        cur_eq_set_update(AEID_AUX_HIGH_BASS_EQ, &aux_high_bass_eq_seg[index], high_bass_eq_parm[1].seg_num + ARRAY_SIZE(aux_high_bass_eq_seg), 0);
    }
#endif
}


//Compatible with old interfaces
void mix_out_high_bass(u32 cmd, struct high_bass *hb)
{
    if (cmd == AUDIO_EQ_HIGH) {
        high_bass_eq_udpate(1, hb->freq, hb->gain);
    } else if (cmd == AUDIO_EQ_BASS) {
        high_bass_eq_udpate(0, hb->freq, hb->gain);
    }
}

wdrc_struct_TOOL_SET high_bass_drc_parm[mode_add] = {0};
struct audio_drc *high_bass_drc_open(u32 sample_rate, u8 ch_num)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE && TCFG_AUDIO_OUT_DRC_ENABLE
    u8 tar = 0;
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
    parm.out_32bit = 1;
#else
    parm.out_32bit = 0;
#endif
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_HIGH_BASS_DRC;
    parm.wdrc = &high_bass_drc_parm[tar];
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#endif/*TCFG_DRC_ENABLE*/

    return NULL;
}

void high_bass_drc_close(struct audio_drc *drc)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE && TCFG_AUDIO_OUT_DRC_ENABLE
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#endif
}

struct audio_drc *high_bass_aux_drc_open(u32 sample_rate, u8 ch_num)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE && TCFG_AUDIO_OUT_DRC_ENABLE
    u8 tar = 1;
    struct audio_drc_param parm = {0};
    parm.channels = ch_num;
    parm.sr = sample_rate;
    parm.out_32bit = 1;
    parm.cb = drc_get_filter_info;
    parm.drc_name = AEID_AUX_HIGH_BASS_DRC;
    parm.wdrc = &high_bass_drc_parm[tar];
    struct audio_drc *drc = audio_dec_drc_open(&parm);
    clock_add(EQ_DRC_CLK);
    return drc;
#endif/*TCFG_DRC_ENABLE*/

    return NULL;
}

void high_bass_aux_drc_close(struct audio_drc *drc)
{
#if defined(TCFG_DRC_ENABLE) && TCFG_DRC_ENABLE && TCFG_AUDIO_OUT_DRC_ENABLE
    if (drc) {
        audio_dec_drc_close(drc);
        clock_remove(EQ_DRC_CLK);
    }
#endif
}

/*----------------------------------------------------------------------------*/
/**@brief High and low bass limiter coefficient callback
   @param *drc: handle
   @param *info: coefficient structure address
   @return
   @note high and low drc of music
*/
/*----------------------------------------------------------------------------*/
int high_bass_drc_set_filter_info(int th)
{
    if (th < -60) {
        th = -60;
    }
    if (th > 0) {
        th = 0;
    }

    struct threshold_group group[] = {{0, 0}, {50, 50}, {90, 90}};
    group[1].in_threshold = 90 + th;
    group[1].out_threshold = 90 + th;
    group[2].in_threshold = 90.3f;
    group[2].out_threshold = 90 + th;
    struct audio_drc *hdl = get_cur_drc_hdl_by_name(AEID_HIGH_BASS_DRC);
    if (hdl) {
        memcpy(high_bass_drc_parm[0].parm.threshold, group, sizeof(group));
        cur_drc_set_update(AEID_HIGH_BASS_DRC, 0, &high_bass_drc_parm[0]);
    }
    return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief High and low bass limiter coefficient callback
   @param *drc: handle
   @param *info: coefficient structure address
   @return
   @note AUX's high and low drc
*/
/*----------------------------------------------------------------------------*/
int aux_high_bass_drc_set_filter_info(int th)
{
#if defined(LINEIN_MODE_SOLE_EQ_EN) && LINEIN_MODE_SOLE_EQ_EN
    if (th < -60) {
        th = -60;
    }
    if (th > 0) {
        th = 0;
    }

    struct threshold_group group[] = {{0, 0}, {50, 50}, {90, 90}};
    group[1].in_threshold = 90 + th;
    group[1].out_threshold = 90 + th;
    group[2].in_threshold = 90.3f;
    group[2].out_threshold = 90 + th;
    struct audio_drc *hdl = get_cur_drc_hdl_by_name(AEID_AUX_HIGH_BASS_DRC);
    if (hdl) {
        memcpy(high_bass_drc_parm[1].parm.threshold, group, sizeof(group));
        cur_drc_set_update(AEID_AUX_HIGH_BASS_DRC, 0, &high_bass_drc_parm[1]);
    }
#endif
    return 0;
}

struct audio_eq *music_ext_eq_open(u32 sample_rate, u8 ch_num)
{
#if defined(MUSIC_EXT_EQ_AFTER_DRC) && MUSIC_EXT_EQ_AFTER_DRC
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};

    parm.no_wait = 1;
    parm.channels = ch_num;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_MUSIC_EXTEQ;
    u8 tar = 0;
    parm.max_nsection = muisc_ext_eq[tar].seg_num;
    parm.nsection = muisc_ext_eq[tar].seg_num;
    parm.seg = muisc_ext_eq[tar].seg;
    parm.global_gain = muisc_ext_eq[tar].global_gain;
    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
#endif

    return NULL;
}

void music_ext_eq_close(struct audio_eq *eq)
{
#if defined(MUSIC_EXT_EQ_AFTER_DRC) && MUSIC_EXT_EQ_AFTER_DRC
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
#endif
}
struct audio_eq *aux_ext_eq_open(u32 sample_rate, u8 ch_num)
{
#if defined(MUSIC_EXT_EQ_AFTER_DRC) && MUSIC_EXT_EQ_AFTER_DRC
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    struct audio_eq_param parm = {0};
    parm.no_wait = 1;
    parm.channels = ch_num;
    parm.cb = eq_get_filter_info;
    parm.sr = sample_rate;
    parm.eq_name = AEID_AUX_EXTEQ;
    u8 tar = 1;
    parm.max_nsection = muisc_ext_eq[tar].seg_num;
    parm.nsection = muisc_ext_eq[tar].seg_num;
    parm.seg = muisc_ext_eq[tar].seg;
    parm.global_gain = muisc_ext_eq[tar].global_gain;
    struct audio_eq *eq = audio_dec_eq_open(&parm);
    clock_add(EQ_CLK);
    return eq;
#endif //TCFG_EQ_ENABLE
#endif

    return NULL;
}

void aux_ext_eq_close(struct audio_eq *eq)
{
#if defined(MUSIC_EXT_EQ_AFTER_DRC) && MUSIC_EXT_EQ_AFTER_DRC
#if defined(TCFG_EQ_ENABLE) && TCFG_EQ_ENABLE
    if (eq) {
        audio_dec_eq_close(eq);
        clock_remove(EQ_CLK);
    }
#endif/*TCFG_EQ_ENABLE*/
#endif
}
#endif
