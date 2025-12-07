#ifndef _LYRICS_H_
#define _LYRICS_H_

#include "typedef.h"
#include "system/fs/fs.h"

#define LRC_SIZEOF_ALIN(var, al)	((((var)+(al)-1)/(al))*(al))

//type declaration area
typedef struct _TIME_LABEL { /*Time tag information [mm:ss.ms]*/
    u16 dbtime_s;	 //time of label,unit:s
    u8  btime_100ms; //time of label,unit:ms
    u8  btext_len;	 //the length of lrc content, the actual number of bytes occupied
    u32 wline_pos; 	 //for record next (byte addr)  after the (real label of time)
} TIME_LABEL;

typedef struct __LRC_FILE_IO {
    u32(*seek)(FILE *file, int offset, int orig);
    u32(*read)(FILE *file, void *buf, u32 len);
} LRC_FILE_IO;

typedef struct _LABEL_INFO { /*Information after label processing*/
    u16 dbtime_base;    //first of time
    u16 dbtime_limit;   //end of time
    u8 base_100ms;      //first of time
    u8 limit_100ms;     //first of time
    u16 dblabel_cnt;    //(real label of time) count
    TIME_LABEL *g_plabel_buf;   //Time tag storage buf during parsing process
    u8 *plabel_buf_tmp;
    u16 plabel_buf_len; //During the parsing process, the time tag stores the buf length
} LABEL_INFO;



typedef struct _SORTING_INFO { /*File parsing information*/
    u16 dbnow_fp_addr;//current addr of file pointer
    u8  bdata_len;    //the length of lrc content
    u8  bis_next_file;//jump to next file
} SORTING_INFO;


typedef struct __LRC_FILE {
    void *hdl;
    LRC_FILE_IO *_io;
} LRC_FILE;



typedef struct _LRC_INFO { ///</*lrc display information*/
    u8    coding_type;         ///<Lyrics unicode encoding format
    ///<Show related
    u8    bis_lrc_update;      ///<lrc displays lyrics update flag
    u8    broll_speed_control; ///<lrc displays scroll speed control flag
    u8    blcd_roll_speed;     ///<LCD displays the scrolling speed of lyrics content
    u8    content_len;         ///<Current lyrics content length
    u8    lrc_data_len;        ///<Actual lyrics display content length

    //CFG
    u16   blrc_buf_len;        ///<lrc displays content buf length, configuration
    u8   *blrc_buf;            ///<lrc displays content buf address

    ///<file related, cfg
    u8   *lrc_read_buf;         ///<lrc reads data buffer
    LRC_FILE file;				///lrc file operation control
    /* void *lrc_file_hdl; ///<lrc file handle */
    u32   cur_faddr;			///Current file file location
    u16   once_read_len;        ///<The length of one read needs to be configured
    u16   real_len;             ///<The actual data length read at one time
    u16   data_len_count;       ///<analyzed data offset in cache
    u16   label_id;             ///<Time tag read id (0~)
    u16   lrc_label_len;        ///<Length of tag data after parsing


    bool  bfirst_lable;         ///<first time tag tag
    bool  blast_lable;          ///<last timestamp mark
    u8    lrc_text_id;          ///text id
    u8    read_next_lrc_flag;   ///Whether to pre-read the next lyrics lrc
    u8 	  save_flash;
    SORTING_INFO   *sorting;    ///<Lyric file parsing information
    LABEL_INFO     *lab_info;   ///<Information after tag processing

    void (*roll_speed_ctrl_cb)(u8 lrc_len, u32 time_gap, u8 *roll_speed);///Page turning speed control
    void (*clr_lrc_disp_cb)(void);

} LRC_INFO;



typedef struct __LRC_CFG {
    u16 once_read_len;///Read length configuration once
    u16 once_disp_len;///Show cache length configuration at once
    u16 label_temp_buf_len;///Time tag cache total length configuration
    u8  lrc_text_id;         ///text id
    u8  read_next_lrc_flag;    ///Whether to pre-read the next lyrics lrc
    u8	enable_save_lable_to_flash;//Enable saving time tags to flash, mainly to solve the problem of not supporting long lyrics files
    void (*roll_speed_ctrl_cb)(u8 lrc_len, u32 time_gap, u8 *roll_speed);///Speed ​​control configuration
    void (*clr_lrc_disp_cb)(void);///Clear screen callback
} LRC_CFG;


extern void lrc_destroy(void);
extern int lrc_param_init(LRC_CFG *cfg, u8 *lrc_info_buf);
extern bool lrc_analysis(void *lrc_handle, const LRC_FILE_IO *file_io);
extern bool lrc_get(u16 dbtime_s, u8 btime_100ms);
extern bool lrc_show(int text_id, u16 dbtime_s, u8 btime_100ms);

enum {
    LRC_GBK = 0, //Internal code
    LRC_UTF16_S, //Unicode little endian
    LRC_UTF16_B, //Unicode Big Endian
    LRC_UTF8,
};


#endif

