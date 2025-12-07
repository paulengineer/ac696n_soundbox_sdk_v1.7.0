#ifndef __FS_FILE_NAME_H__
#define __FS_FILE_NAME_H__

#include "generic/typedef.h"

#define D_LFN_MAX_SIZE 		512

#define LFN_MAX_SIZE 	D_LFN_MAX_SIZE   	//Cannot exceed 512 //Must be 4byte aligned

typedef struct _LONG_FILE_NAME {
    u16     lfn_cnt;
    char    lfn[LFN_MAX_SIZE];             //Long file name buffer
} LONG_FILE_NAME; //Organized long file names

typedef struct _FS_DIR_INFO {
    u32 sclust;					//dir sclust
    u16 dir_type;            	// 0-folder,1-file
    u16 fn_type;            	// 0-sfn,1-lfn
    LONG_FILE_NAME lfn_buf;     //long file name
} FS_DIR_INFO;

typedef struct _FS_DISP_INFO {
    char tpath[128];
    LONG_FILE_NAME file_name;
    LONG_FILE_NAME dir_name;
    u8 update_flag;
} FS_DISP_INFO;

typedef struct _FLASH_FAT_ADDRINFO {
    u32 saddr; //The actual physical address of the starting point of the current continuous cluster block file
    u32 end_addr; //The end position of the current continuous cluster block
    u32 file_len; //File length, such as JL.res file
} FLASH_FAT_ADDRINFO;
#endif  /* __FS_FILE_NAME_H__ */

