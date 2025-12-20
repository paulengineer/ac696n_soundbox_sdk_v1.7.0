#ifndef _SDFILE_H_
#define _SDFILE_H_

#include "typedef.h"


//=======================================================//
//                    Default macro configuration definition //
//=======================================================//
#ifndef SDFILE_STORAGE
#define SDFILE_STORAGE 			0
#endif /* #ifndef SDFILE_STORAGE */

#define NOR_SDFILE_ENABLE  1
/********* sdfile file header **********/
#define SDFILE_NAME_LEN 			16

typedef struct sdfile_file_head {
    u16 head_crc;
    u16 data_crc;
    u32 addr;
    u32 len;
    u8 attr;
    u8 res;
    u16 index;
    char name[SDFILE_NAME_LEN];
} SDFILE_FILE_HEAD;

#if 0
////////////////////////////Detailed description of sdfile_file_head member//////////////////////////////////////////
typedef struct SDFILEJL_FILE_HEAD {
    u16 u16Crc;     //Structure's own check code
    u16 u16DataCrc; //File data check code
    u32 u32Address; //Data storage address
    u32 u32Length;  //data length
    u8 u8Attribute; //attribute
    u8 u8Res;       //retain data
    u16 u16Index;   //File numbers, arranged from large to small. When the number is 0, it means there is no file behind it.
    char szFileName[16];//File name
} JL_SDFILE_HEAD;

////////////////////////////flash_head member details //////////////////////////////////////////
typedef struct SDFILEJL_FLASH_HEAD_V2 {
    u16 u16Crc;             //Structure's own check code
    u16 u16SizeForBurner;   //The size of space reserved for the burner
    char vid[4];    		//Storage VID information, length is 4 bytes
    u32 u32FlashSize;       //FLASH size, calculated by isd_download
    u8 u8FsVersion;         //flash type: BR18(0)/BR22(1)
    u8 u8BlockAlingnModulus;//Alignment coefficient, aligned value = alignment coefficient *256
    u8 u8Res;          		//reserved
    u8 u8SpecialOptFlag;    //Used to mark whether two flash formats need to be generated. Currently, only 1 bit is used.
    char pid[16];    		//Storage PID information, length is 16 bytes
} SDFILEJL_FLASH_HEAD_V2;

#endif

struct sdfile_dir {
    u16 file_num;
    struct sdfile_file_head head;
};

enum sdfile_err_table {
    SDFILE_DIR_NOT_EXIST = -0xFF,
    SDFILE_FILE_NOT_EXIST,
    SDFILE_MALLOC_ERR,
    SDFILE_VM_NOT_FIND,
    SDFILE_DATA_CRC_ERR,
    SDFILE_WRITE_AREA_NEED_ERASE_ERR,
    SDFILE_SUSS = 0,
    SDFILE_END,
};

#if (VFS_ENABLE == 1)

#if SDFILE_STORAGE
#define SDFILE_MAX_DEEPTH 		2
struct sdfile_folder {
    u32 saddr;
    u32 addr;
    u32 len;
};
struct sdfile_scn {
    u8 subpath;
    u8 cycle_mode;
    u8 attr;
    u8 deepth;
    u16 dirCounter;
    u16 fileCounter;
    u16	fileNumber;			// Current file serial number
    u16	totalFileNumber;
    u16	last_file_number;
    u16 fileTotalInDir;     // The number of valid files under the root of the current directory
    u16 fileTotalOutDir;	// The total number of files before the current directory. In directory rotation mode, it is needed to calculate the file serial number.
    u32 sclust_id;
    const char *ftypes;
    struct sdfile_file_head head;
    struct sdfile_folder folder[SDFILE_MAX_DEEPTH];
};
#endif

typedef struct sdfile_file_t {
    u32 fptr;
    struct sdfile_file_head head;
#if SDFILE_STORAGE
    struct sdfile_scn *pscn;
#endif
} SDFILE;

#else

typedef struct sdfile_file_t {
    u32 fptr;
    struct sdfile_file_head head;
} SDFILE, FILE;

struct vfs_attr {
    u8 attr;		//property
    u32 fsize;		//file size
    u32 sclust;		//address
};

SDFILE *sdfile_open(const char *path, const char *mode);
int sdfile_read(SDFILE *fp, void *buf, u32 len);
int sdfile_write(SDFILE *fp, void *buf, u32 len);
int sdfile_seek(SDFILE *fp, u32 offset, u32 fromwhere);
int sdfile_close(SDFILE *fp);
int sdfile_pos(SDFILE *fp);
int sdfile_len(SDFILE *fp);
int sdfile_get_name(SDFILE *fp, u8 *name, int len);
int sdfile_get_attrs(SDFILE *fp, struct vfs_attr *attr);

#define fopen 	sdfile_open
#define fread 	sdfile_read
#define fseek 	sdfile_seek
#define fclose 	sdfile_close
#define fwrite 	sdfile_write
#define flen 	sdfile_len
#define fpos 	sdfile_pos
#define fget_name 	sdfile_get_name
#define fget_attrs 	sdfile_get_attrs

#endif  /* VFS_ENABLE */

int sdfile_delete_data(SDFILE *fp);
#define fdel_data   sdfile_delete_data

#ifndef SDFILE_MOUNT_PATH
#define SDFILE_MOUNT_PATH     	"mnt/sdfile"
#endif /* #ifndef SDFILE_MOUNT_PATH */

#if (USE_SDFILE_NEW)

#ifndef SDFILE_APP_ROOT_PATH
#define SDFILE_APP_ROOT_PATH       	SDFILE_MOUNT_PATH"/app/"  //App partition
#endif /* #ifndef SDFILE_APP_ROOT_PATH */

#ifndef SDFILE_RES_ROOT_PATH
#define SDFILE_RES_ROOT_PATH       	SDFILE_MOUNT_PATH"/res/"  //Resource file partition
#endif /* #ifndef SDFILE_RES_ROOT_PATH */

#else
#ifndef SDFILE_RES_ROOT_PATH
#define SDFILE_RES_ROOT_PATH       	SDFILE_MOUNT_PATH"/C/"
#endif /* #ifndef SDFILE_RES_ROOT_PATH */

#endif /* #if (USE_SDFILE_NEW) */

//Get the physical size of flash, unit: Byte
u32 sdfile_get_disk_capacity(void);
//flash addr  -> cpu addr
u32 sdfile_flash_addr2cpu_addr(u32 offset);
//cpu addr  -> flash addr
u32 sdfile_cpu_addr2flash_addr(u32 offset);

u32 decode_data_by_user_key_in_sdfile(u16 key, u8 *buff, u16 size, u32 dec_addr, u8 dec_len);

u32 init_norsdfile_hdl(void);
int set_res_startaddr(int offset);

#endif /* _SDFILE_H_ */

