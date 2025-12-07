#ifndef _FM_RW_H_
#define _FM_RW_H_

#include "fm/fm_manage.h"


#define MEM_FM_LEN              ((MAX_CHANNEL+7)/8)

#define FM_VM_MASK  (0x1234+MAX_CHANNEL)//automatic mask 

#pragma pack(1)//Compile without platform alignment
typedef struct _FM_INFO_ {
    u16 mask;
    u16 curFreq;//X 874
    u16 curChanel;//1~206
    u16 total_chanel;
    u8 dat[MEM_FM_LEN];
} FM_INFO;
#pragma pack()


u16 get_total_mem_channel(void);//Get the effective number of memory units
u16 get_channel_via_fre(u16 fre);//Enter true frequency
u16 get_fre_via_channel(u16 channel);
void clear_all_fm_point(void);
void save_fm_point(u16 fre);//Enter true frequency
void delete_fm_point(u16 fre);//Enter virtual frequency
void fm_read_info(FM_INFO *info);
void fm_save_info(FM_INFO *info);
void fm_last_ch_save(u16 channel);
void fm_last_freq_save(u16 freq);//Enter true frequency
void fm_vm_check(void);


#endif

