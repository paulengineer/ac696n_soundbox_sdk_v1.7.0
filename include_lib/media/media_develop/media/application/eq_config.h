#ifndef _EQ_CONFIG_H_
#define _EQ_CONFIG_H_

#include "application/audio_eq.h"
#include "application/audio_drc.h"
#include "spinlock.h"
#include "math.h"

/*-----------------------------------------------------------*/
/*eq online cmd*/
enum {
    EQ_ONLINE_CMD_SECTION       = 1,
    EQ_ONLINE_CMD_GLOBAL_GAIN,
    EQ_ONLINE_CMD_LIMITER,
    EQ_ONLINE_CMD_INQUIRE,
    EQ_ONLINE_CMD_GETVER,
    EQ_ONLINE_CMD_GET_SOFT_SECTION,//Special for Br22
    EQ_ONLINE_CMD_GET_SECTION_NUM = 0x7,//Tool query the number of eq segments required by the minicomputer
    EQ_ONLINE_CMD_GLOBAL_GAIN_SUPPORT_FLOAT = 0x8,


    EQ_ONLINE_CMD_PASSWORD = 0x9,
    EQ_ONLINE_CMD_VERIFY_PASSWORD = 0xA,
    EQ_ONLINE_CMD_FILE_SIZE = 0xB,
    EQ_ONLINE_CMD_FILE = 0xC,
    EQ_EQ_ONLINE_CMD_GET_SECTION_NUM = 0xD,//This new command has the same function as 0x7
    EQ_EQ_ONLINE_CMD_CHANGE_MODE = 0xE,//switch mode

    EQ_ONLINE_CMD_MODE_COUNT = 0x100,//Number of modes a 1
    EQ_ONLINE_CMD_MODE_NAME = 0x101,//The name of the pattern a eq
    EQ_ONLINE_CMD_MODE_GROUP_COUNT = 0x102,//Number of groups in mode, 4 bytes 1
    EQ_ONLINE_CMD_MODE_GROUP_RANGE = 0x103,//The id content of the group in mode 0x11
    EQ_ONLINE_CMD_EQ_GROUP_COUNT = 0x104,//The number of ids in the eq group 1
    EQ_ONLINE_CMD_EQ_GROUP_RANGE = 0x105,//ID content of eq group 0x11
    EQ_ONLINE_CMD_MODE_SEQ_NUMBER = 0x106,//mode number magic num


    EQ_ONLINE_CMD_PARAMETER_SEG = 0x11,
    EQ_ONLINE_CMD_PARAMETER_TOTAL_GAIN,
    EQ_ONLINE_CMD_PARAMETER_LIMITER,
    EQ_ONLINE_CMD_PARAMETER_DRC,
    EQ_ONLINE_CMD_PARAMETER_CHANNEL,//Channel switching

    EQ_ONLINE_CMD_WRITE_FILE_SIZE = 0x20,  //Prepare to write file
    EQ_ONLINE_CMD_WRITE_FILE_CHANNEL = 0x21,

    EQ_ONLINE_CMD_SONG_EQ_SEG = 0x2001,
    EQ_ONLINE_CMD_CALL_EQ_SEG = 0x2002,
    EQ_ONLINE_CMD_AEC_EQ_SEG = 0x2003,

    EQ_ONLINE_CMD_SONG_EQ_V1_SEG = 0x2011,// float gain, float q
    EQ_ONLINE_CMD_CALL_EQ_V1_SEG = 0x2012,
    EQ_ONLINE_CMD_AEC_EQ_V1_SEG = 0x2013,


    EQ_ONLINE_CMD_SONG_DRC = 0x2101,
//add xx here

    EQ_ONLINE_CMD_MAX,//the last one
};



/*eq online packet*/
typedef struct {
    int cmd;     			///<EQ_ONLINE_CMD
    int data[45];       	///<data
} EQ_ONLINE_PACKET;


/*EQ_ONLINE_CMD_PARAMETER_SEG*/
typedef struct eq_seg_info EQ_ONLINE_PARAMETER_SEG;

/*-----------------------------------------------------------*/
typedef struct eq_seg_info EQ_CFG_SEG;

typedef struct {
    float global_gain;    //total gain
    int seg_num;          //Number of segments stored in Eq effect file
    int enable_section;   //
} CFG_PARM;

#ifdef CONFIG_CPU_BR23
#define SECTION_MAX 32
#else
#define SECTION_MAX 10
#endif
typedef struct {
    CFG_PARM par;
    EQ_CFG_SEG seg[SECTION_MAX];   //Eq coefficient storage address
} EQ_CFG_PARAMETER;


typedef struct {
    struct drc_ch drc;    //Drc coefficient address
} DRC_CFG_PARAMETER;


typedef struct {
    /* unsigned short crc; */
    unsigned short id;    //Eq effect file storage identifier
    unsigned short len;   //Current identifier structure length
} EQ_FILE_HEAD;

typedef struct {
    EQ_FILE_HEAD head;
    EQ_CFG_PARAMETER parm;
}  EQ_CFG_PARM;           //In the effect file, the eq storage structure

typedef struct {
    EQ_FILE_HEAD head;
    DRC_CFG_PARAMETER parm;
}  DRC_CFG_PARM;          //In the effect file, the drc storage structure

typedef struct {
    EQ_CFG_PARM song_eq_parm;
    DRC_CFG_PARM drc_parm;
    u8 cur_mode;
} EQ_FILE_PARM;           //eq drc effect coefficient, unified management

typedef struct {
    u16 tmr;
    u8 *fade_stu;
    u32 *sr;
    EQ_CFG_SEG *seg;
} EQ_FADE_CFG;            //Coefficient eq coefficient adjustment, supports fade-in and fade-out to prevent excessive gain jump and causing clicking sound

typedef struct _eq_tool_cfg {
    u8 mode_index;       //Mode number
    u8 *mode_name;       //Schema name
    u32 mode_seq;        //Pattern seq, used to identify offline file function types
    u8 section;          //Number of segments of eq in each mode
    u8 fun_num;          //How many functions are there in the mode?
    u16 fun_type[2];     //What functions are available in the mode
} eq_tool_cfg;           //Features supported by debugging tools

struct vm_save {
    u8 *file;
    u16 file_size;
    u16 offset;
    u8 vm;
};
typedef struct {
    u32 eq_type : 3;      //Coefficient debugging mode: online mode, effect file (offline) mode, default coefficient table mode
    u32 *mode_updata;     //Default coefficient table toggle update flag
    u32 *drc_updata;      //Drc coefficient update flag
    u32 *online_updata;   //Online debugging coefficient update flag
    u32 *design_mask;     //Online debugging, which section of eq needs to be updated with flags
    u32 *seg_num;         //Current mode (song playing, broadband call, narrowband uplink and downlink mode label), number of eq segments owned
    EQ_FILE_PARM *cfg_parm;//eq drc effect coefficient, unified management
    u32 *cur_sr;          //Current mode (song playing, call broadband, narrowband uplink and downlink mode label), recorded sampling rate
    spinlock_t lock;      //spin lock
    u8 mode_id;           //Current mode (single playing, wideband call, narrowband uplink and downlink mode label), used internally during online debugging

    u8 mode_num;          //Total number of modes (singing, calling broadband, narrowband uplink and downlink mode numbers)
    u8 online_en: 1;      //Whether to support online debugging
    u8 fade_en: 1;        //Whether to support fade in and fade out
    u8 stero: 1;          //Whether the left and right channel effects support splitting
    u8 drc: 1;            //Whether to support drc debugging
    u8 tws: 1;            //Does it support tws debugging?
    u8 app: 1;            //Whether to support app debugging
    u8 limit_zero: 1;     //Whether to limit coefficients to 0
    u8 eq_file_ver_err: 1;//Record whether the effect file version matches
    u8 eq_file_section_err : 1;//Record whether the number of eq segments in the effect file matches
    u8 type_num;          //The total number of default eq coefficient tables
    u8 section_max;       //EqMaximum number of segments
    u8 eq_mode;           //Record which eq coefficient table is currently used
    u8 parse_seq;         //Record app debugging seq
    uint8_t password_ok;  //Is the online debugging record password correct?
    int *eq_coeff_tab;    //eq online multi-mode coefficient table,[MODE_NUM_MAX][SECTION_MAX *5];

    void *tws_ci;         //Tws transceiver handle
    int tws_tmr;          //Coefficient sending and receiving timer
    u16 *tws_pack;        //The address of the data packet sent and received
    u8 pack_id;           //Send and receive data packet identification

    EQ_FADE_CFG *fade_cfg;//Coefficient fade handle
    int *eq_type_tab;     //eq default coefficient table, seg information storage address before calculation [EQ_MODE_MAX];
    float *type_gain_tab; //song_eq_mode eq The corresponding total gain of the default coefficient table
    u8 *eq_mode_use_idx;  //Extract partial number of segments within 10 segments
    eq_tool_cfg *eq_tool_tab;//Function configuration structure supported by online debugging tools

    void *phone_eq_tab;//Call downlink eq coefficient table
    u8 phone_eq_tab_size;//Number of segments in the call downlink eq coefficient table
    void *ul_eq_tab;//Call uplink eq coefficient table
    u8 ul_eq_tab_size;//Number of segments in the call uplink eq coefficient table


    void *priv;
    int (*send_cmd)(void *priv, u32 id, u8 *packet, int size);//Online debugging, command response
    struct vm_save vs;
} EQ_CFG;

typedef struct _eq_parm {
    u8 mode_num;           //Total number of modes (singing, calling broadband, narrowband uplink and downlink mode numbers)
    u8 online_en: 1;       //Whether to support online debugging
    u8 fade_en: 1;         //Whether to support fade in and fade out
    u8 file_en: 1;         //Whether to support effect file parsing
    u8 stero: 1;           //Whether to use different eq for left and right channels
    u8 drc: 1;             //Is there a drc
    u8 tws: 1;             //Whether tws
    u8 app: 1;             //Whether to debug the mobile app online
    u8 limit_zero: 1;      //Whether to limit coefficients to 0
    u8 type_num: 4;        //The total number of default eq coefficient tables
    u8 section_max;        //EqMaximum number of segments
    void *eq_type_tab;     //eq default coefficient table, seg information storage address before calculation [EQ_MODE_MAX];
    float *type_gain_tab;  //song_eq_mode eq The corresponding total gain of the default coefficient table
    u8 *eq_mode_use_idx;   //Extract partial number of segments within 10 segments
    eq_tool_cfg *eq_tool_tab;//Function configuration structure supported by online debugging tools

    void *phone_eq_tab;    //Call downlink eq coefficient table
    u8 phone_eq_tab_size;  //Number of segments in the call downlink eq coefficient table
    void *ul_eq_tab;       //Call uplink eq coefficient table
    u8 ul_eq_tab_size;     //Number of segments in the call uplink eq coefficient table

} eq_adjust_parm;


/*Mode number*/
typedef enum {
    call_eq_mode  		=  0,
    call_narrow_eq_mode =  1,
    aec_eq_mode        =  2,
    aec_narrow_eq_mode =  3,
    song_eq_mode  		=  4,
    fr_eq_mode    		=  5,
    rl_eq_mode         =  6,
    rr_eq_mode         =  7,
    mic_eq_mode        =  8,
} MUSIC_MODE;
/*----------------------------------------------------------------------------*/
/**@brief eq coefficient table storage order
   @param *eq_cfg: configuration handle
   @param mode: Playing songs, calling broadband, narrowband uplink and downlink mode labels
   @return
   @note call_eq_mode|call_narrow_eq_mode|aec_eq_mode|aec_narrow_eq_mode|song_eq_mode|fr_eq_mode|rl_eq_mode|rr_eq_mode
*/
/*----------------------------------------------------------------------------*/
int *get_eq_coeff_tab(EQ_CFG *eq_cfg, MUSIC_MODE mode);
/*----------------------------------------------------------------------------*/
/**@brief Get configuration handle
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void *get_eq_cfg_hdl();
/*----------------------------------------------------------------------------*/
/**@brief seg value, limited to 0
   @param
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void eq_seg_limit_zero(EQ_CFG_SEG *seg, u8 seg_num);
/*----------------------------------------------------------------------------*/
/**@brief eq calculates the coefficient based on the seg value and puts it in tar_tab
   @param *eq_cfg: configuration handle
   @param sr: sampling rate
   @param mode: Playing songs, calling broadband, narrowband uplink and downlink mode labels
   @param *seg: coefficient before calculation
   @param *tar_tab: The calculated coefficient storage address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void eq_coeff_set(EQ_CFG *eq_cfg, u32 sr, MUSIC_MODE mode, EQ_CFG_SEG *seg, int *tar_tab);

/*----------------------------------------------------------------------------*/
/**@brief Open eq coefficient configuration analysis, online debugging configuration, etc.
   @param *parm: coefficient analysis, online debugging function configuration data structure
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void *eq_cfg_open(eq_adjust_parm *parm);
/*----------------------------------------------------------------------------*/
/**@brief Mobile app online callback, data analysis callback
   @param *packet
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int eq_app_online_parse(u8 *packet, u8 size, u8 *ext_data, u16 ext_size);
/*----------------------------------------------------------------------------*/
/**@brief Set eq total gain
   @param *eq_cfg:*eq_cfg: configuration handle
   @param mode: Playing songs, calling broadband, narrowband uplink and downlink mode labels
   @param global_gain: total gain
   @return
   @note call_eq_mode|call_narrow_eq_mode|aec_eq_mode|aec_narrow_eq_mode|song_eq_mode|fr_eq_mode|rl_eq_mode|rr_eq_mode
*/
/*----------------------------------------------------------------------------*/
void set_global_gain(EQ_CFG *eq_cfg, MUSIC_MODE mode, float global_gain);
/*----------------------------------------------------------------------------*/
/**@brief Get the total gain of eq
   @param *eq_cfg:*eq_cfg: configuration handle
   @param mode: Playing songs, calling broadband, narrowband uplink and downlink mode labels
   @return
   @note call_eq_mode|call_narrow_eq_mode|aec_eq_mode|aec_narrow_eq_mode|song_eq_mode|fr_eq_mode|rl_eq_mode|rr_eq_mode
*/
/*----------------------------------------------------------------------------*/
float get_glbal_gain(EQ_CFG *eq_cfg, MUSIC_MODE mode);

/*----------------------------------------------------------------------------*/
/**@brief Ordinary audio eq, when there is no offline file, obtain the gain of a certain eq effect mode
   @param mode: which mode
   @param index:which paragraph
   @return gain
   @note external use
*/
/*----------------------------------------------------------------------------*/
s8 eq_mode_get_gain(EQ_MODE mode, u16 index);
/*----------------------------------------------------------------------------*/
/**@brief Normal audio eq, when there is no offline file, set the gain in user-defined eq effect mode
   @param index:which paragraph
   @param gain: gain
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int eq_mode_set_custom_param(u16 index, int gain);
/*----------------------------------------------------------------------------*/
/**@brief Normal audio eq, when there is no offline file, obtain the gain and frequency in the user-defined eq effect mode
   @param index:which paragraph
   @param freq: center cutoff frequency
   @param gain: gain
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int eq_mode_set_custom_info(u16 index, int freq, int gain);
/*----------------------------------------------------------------------------*/
/**@brief For ordinary audio eq, when there is no offline file, the eq effect mode setting of the default eq coefficient table is used (setting mode, update coefficient)
   @param mode:EQ_MODE_NORMAL, EQ_MODE_ROCK,EQ_MODE_POP,EQ_MODE_CLASSIC,EQ_MODE_JAZZ,EQ_MODE_COUNTRY, EQ_MODE_CUSTOM
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int eq_mode_set(EQ_MODE mode);
/*----------------------------------------------------------------------------*/
/**@brief Ordinary audio eq, when there is no offline file, get the eq effect mode
   @param
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
EQ_MODE eq_mode_get_cur(void);



/*----------------------------------------------------------------------------*/
/**@brief parses the coefficients of the eq effect file
   @param *eq_cfg:*eq_cfg: configuration handle
   @param *path:eq effect file path
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
s32 eq_file_get_cfg(EQ_CFG *eq_cfg, u8 *path);

/*----------------------------------------------------------------------------*/
/**@brief Online debugging callback
   @param *packet:data packet
   @param size: data packet length
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void eq_online_callback(uint8_t *packet, uint16_t size);//
/*----------------------------------------------------------------------------*/
/**@brief eq coefficient callback
   @param *eq:eq handle
   @param sr: sampling rate
   @param info: coefficient structure
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int eq_get_filter_info(void *_eq, int sr, struct audio_eq_filter_info *info);

/*----------------------------------------------------------------------------*/
/**@brief drc coefficient callback
   @param *drc:drc handle
   @param info: coefficient structure
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int drc_get_filter_info(void *_drc, struct audio_drc_filter_info *info);
/*----------------------------------------------------------------------------*/
/**@brief aec eq coefficient callback
   @param *eq:eq handle
   @param sr: sampling rate
   @param info: coefficient structure
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int aec_ul_eq_filter(void *_eq, int sr, struct audio_eq_filter_info *info);
/*----------------------------------------------------------------------------*/
/**@brief Callback function of call eq coefficient
   @param *eq:eq handle
   @param sr: sampling rate
   @param info: coefficient structure
   @return
   @note external use
*/
/*----------------------------------------------------------------------------*/
int eq_phone_get_filter_info(void *_eq, int sr, struct audio_eq_filter_info *info);
/*----------------------------------------------------------------------------*/
/**@brief drc coefficient update detection
   @param *drc:drc handle
   @return
   @note internal use
*/
/*----------------------------------------------------------------------------*/
void drc_app_run_check(struct audio_drc *drc);

/*----------------------------------------------------------------------------*/
/**@brief For ordinary audio eq, when there is no offline file, obtain the center cutoff frequency of a certain eq effect mode
   @param mode:EQ_MODE_NORMAL, EQ_MODE_ROCK,EQ_MODE_POP,EQ_MODE_CLASSIC,EQ_MODE_JAZZ,EQ_MODE_COUNTRY, EQ_MODE_CUSTOM
   @param index:which paragraph
   @return center cutoff frequency
   @note external use
*/
/*----------------------------------------------------------------------------*/
int eq_mode_get_freq(u8 mode, u16 index);

/*----------------------------------------------------------------------------*/
/**@brief eq coefficient update detection
   @param *eq:eq handle
   @return
   @note internal use
*/
/*----------------------------------------------------------------------------*/
void eq_app_run_check(struct audio_eq *eq);

extern const int config_audio_eq_online_en;
extern const int config_audio_eq_file_en;
extern const int config_audio_eq_file_sw_en;
extern const int config_filter_coeff_fade_en;
extern const int config_filter_coeff_limit_zero;

#if 0
static const struct eq_seg_info your_audio_out_eq_tab[] = {
    {0, EQ_IIR_TYPE_BAND_PASS, 125,   0 << 20, (int)(0.7f * (1 << 24))},
    {1, EQ_IIR_TYPE_BAND_PASS, 12000, 0 << 20, (int)(0.3f *(1 << 24))},
};
float your_eq_coeff_tab[2][5];
/*------------------------------------------------------------------------------------------*/
/**@brief User-defined eq coefficient callback
   @param eq: handle
   @param sr: sampling rate
   @param info: coefficient address
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
int audio_eq_get_filter_info_demo(void *_eq, int sr, struct audio_eq_filter_info *info)
{
#if 0
    struct audio_eq *eq = (struct audio_eq *)_eq;
    local_irq_disable();
    u8 nsection = ARRAY_SIZE(your_audio_out_eq_tab);
    if (!eq->eq_seg_tab) {
        int size = sizeof(your_audio_out_eq_tab);
        eq->eq_seg_tab = zalloc(size);
        memcpy(eq->eq_seg_tab, your_audio_out_eq_tab, size);
    }
    if (!eq->eq_coeff_tab) {
        eq->eq_coeff_tab = zalloc(sizeof(int) *5 *nsection);
    }
    for (int i = 0; i < nsection; i++) {
        eq_seg_design(&eq->eq_seg_tab[i], sr, &eq->eq_coeff_tab[5 *i]);
    }

    local_irq_enable();
    info->L_coeff = info->R_coeff = (void *)eq->eq_coeff_tab;
    info->L_gain = info->R_gain = 0;
    info->nsection = nsection;
#else
    local_irq_disable();
    u8 nsection = ARRAY_SIZE(your_audio_out_eq_tab);
    for (int i = 0; i < nsection; i++) {
        eq_seg_design(&your_audio_out_eq_tab[i], sr, &your_eq_coeff_tab[i]);
    }
    local_irq_enable();
    info->L_coeff = info->R_coeff = (void *)your_eq_coeff_tab;//Coefficient pointer assignment
    info->L_gain = info->R_gain = 0;//Fill in the total gain, user can modify it (-20~20db)
    info->nsection = nsection;//Number of eq sections, fill in according to the coefficient table provided, the example is 2

#endif
    return 0;
}

struct drc_ch drc_fliter = {0};
#define your_threshold  (0)
/*------------------------------------------------------------------------------------------*/
/**@brief Custom limiter coefficient callback
   @param *drc: handle
   @param *info: coefficient structure address
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
int drc_get_filter_info_demo(void *drc, struct audio_drc_filter_info *info)
{
    int th = your_threshold;//-60 ~0db
    int threshold = round(pow(10.0, th / 20.0) * 32768); // 0db:32768, -60db:33

    drc_fliter.nband = 1;
    drc_fliter.type = 1;
    drc_fliter._p.limiter[0].attacktime = 5;
    drc_fliter._p.limiter[0].releasetime = 300;
    drc_fliter._p.limiter[0].threshold[0] = threshold;
    drc_fliter._p.limiter[0].threshold[1] = 32768;

    info->pch = info->R_pch = &drc_fliter;
    return 0;
}


//Modify the custom mode eq coefficient table and update the coefficients to eq method
// These two macros in the board header file are assigned 0
#define TCFG_EQ_ONLINE_ENABLE               0     //Support online EQ debugging,
#define TCFG_USE_EQ_FILE                    0    //Offline eq uses configuration file or default coefficient table 1: Use file 0 Use default coefficient table


// Implement the following connection functions in sdk
/*------------------------------------------------------------------------------------------*/
/**@brief Set each piece of eq information in user-defined mode
   @param
   @param
   @return
   @note
*/
/*------------------------------------------------------------------------------------------*/
int eq_mode_set_custom_info_user(struct eq_seg_info *seg)
{
    if (!config_audio_eq_file_en) {
        if (!seg) {
            return 0;
        }
        u16 index = seg->index;                       //Which paragraph eq
        EQ_CFG *eq_cfg = get_eq_cfg_hdl();
        if (index >= eq_cfg->section_max) {
            return 0;
        }
        int *tmp = (int *)eq_cfg->eq_type_tab;
        EQ_CFG_SEG *tab_custom = (EQ_CFG_SEG *)tmp[EQ_MODE_CUSTOM];

        index = eq_cfg->eq_mode_use_idx[index];
        memcpy(&tab_custom[index], seg, sizeof(struct eq_seg_info));//Update parameters to custom mode coefficient table

        /*log_debug("idx:%d, iir:%d, freq:%d, gain:%d, q:%d ", seg->index, seg->iir_type, seg->freq, seg->gain, seg->q); */
    }
    return 0;
}
/*------------------------------------------------------------------------------------------*/
/**@brief Get the information of a certain eq in a certain mode eq table
   @param
   @param
   @return returns eq information
   @note
*/
/*------------------------------------------------------------------------------------------*/
struct eq_seg_info *eq_mode_get_custom_info_user(EQ_MODE mode, u8 index)
{
    if (!config_audio_eq_file_en) {
        EQ_CFG *eq_cfg = get_eq_cfg_hdl();
        if (index >= eq_cfg->section_max) {
            return 0;
        }
        int *tmp = (int *)eq_cfg->eq_type_tab;
        EQ_CFG_SEG *seg = (EQ_CFG_SEG *)tmp[mode];

        index = eq_cfg->eq_mode_use_idx[index];
        /*log_debug("idx:%d, iir:%d, freq:%d, gain:%d, q:%d ", seg->index, seg->iir_type, seg->freq, seg->gain, seg->q); */
        return &seg[index];
    }
    return 0;
}
/*After setting the total gain, you need to set the update*/
void update_global_gain_demo(float global_gain)
{
    EQ_CFG *eq_cfg = get_eq_cfg_hdl();
    set_global_gain(eq_cfg, song_eq_mode, global_gain);//Set the total gain,
    eq_mode_set(EQ_MODE_CUSTOM);//Set custom mode, update coefficient and total gain
}

/*After setting the parameters, you need to set the update*/
void update_eq_seg_info_demo(struct eq_seg_info *seg)
{
    eq_mode_set_custom_info_user(seg);//Update parameters to the custom mode coefficient table
    eq_mode_set(EQ_MODE_CUSTOM);//Set custom mode, update coefficient and total gain
}
void update_custom_info_demo2(u16 index, int freq, int gain)
{
    eq_mode_set_custom_info(index, freq, gain);/*Change the center cutoff frequency and gain of a certain section of eq*/
    eq_mode_set(EQ_MODE_CUSTOM);//Set custom mode, update coefficient and total gain
}

#endif

#endif

