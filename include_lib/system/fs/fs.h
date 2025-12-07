#ifndef __FS_H__
#define __FS_H__



#include "generic/typedef.h"
#include "generic/list.h"
#include "generic/ioctl.h"
#include "generic/atomic.h"
#include "system/task.h"
#include "system/malloc.h"
#include "system/sys_time.h"
#include "stdarg.h"
#include "fs_file_name.h"

#define SEEK_SET	0	/* Seek from beginning of file.  */
#define SEEK_CUR	1	/* Seek from current position.  */
#define SEEK_END	2	/* Seek from end of file.  */

#include "sdfile.h"

#define F_ATTR_RO       0x01
#define F_ATTR_ARC      0x02
#define F_ATTR_DIR      0x04
#define F_ATTR_VOL      0x08

#if (VFS_ENABLE == 1)

#ifndef FSELECT_MODE
#define FSELECT_MODE
#define    FSEL_FIRST_FILE     			 0
#define    FSEL_LAST_FILE      			 1
#define    FSEL_NEXT_FILE      			 2
#define    FSEL_PREV_FILE      			 3
#define    FSEL_CURR_FILE      			 4
#define    FSEL_BY_NUMBER      			 5
#define    FSEL_BY_SCLUST      			 6
#define    FSEL_AUTO_FILE      			 7
#define    FSEL_NEXT_FOLDER_FILE       	 8
#define    FSEL_PREV_FOLDER_FILE         9
#define    FSEL_BY_PATH                 10
#endif

#ifndef FCYCLE_MODE
#define FCYCLE_MODE
#define    FCYCLE_LIST			0
#define    FCYCLE_ALL			1
#define    FCYCLE_ONE			2
#define    FCYCLE_FOLDER		3
#define    FCYCLE_RANDOM		4
#define    FCYCLE_MAX			5
#endif

enum {
    FS_IOCTL_GET_FILE_NUM,
    FS_IOCTL_FILE_CHECK,
    FS_IOCTL_GET_ERR_CODE,   //Not supported yet
    FS_IOCTL_FREE_CACHE,
    FS_IOCTL_SET_NAME_FILTER,  //Set up file filtering
    FS_IOCTL_GET_FOLDER_INFO,  //Get the folder serial number and the number of files in the folder
    FS_IOCTL_SET_LFN_BUF,	// 512
    FS_IOCTL_SET_LDN_BUF,	// 512

    FS_IOCTL_SET_EXT_TYPE,  //Set suffix type
    FS_IOCTL_OPEN_DIR,    //Open directory
    FS_IOCTL_ENTER_DIR,   //Enter directory
    FS_IOCTL_EXIT_DIR,    //quit
    FS_IOCTL_GET_DIR_INFO,  //Get directory information

    FS_IOCTL_GETFILE_BYNAME_INDIR, //Get lyrics from song title

    FS_IOCTL_GET_DISP_INFO, //Used to obtain long file names

    FS_IOCTL_MK_DIR, //Create folder
    FS_IOCTL_GET_ENCFOLDER_INFO, //Get recording file information

    FS_IOCTL_GET_OUTFLASH_ADDR, //Obtain the actual physical address of the external flash (temporarily used in watch cases, special fat systems)
    FS_IOCTL_FLUSH_WBUF,

    FS_IOCTL_SAVE_FAT_TABLE,
};


struct vfs_devinfo;
struct vfscan;
struct vfs_operations;



struct vfs_devinfo {
    void *fd;
    u32 sector_size;
    void *private_data;
};

#define VFS_PART_DIR_MAX 16


struct vfs_partition {
    struct vfs_partition *next;
    u32 offset;
    u32 clust_size;
    u32 total_size;
    u8 fs_attr;
    char dir[VFS_PART_DIR_MAX];
    void *private_data;
};

struct fiter {
    u32 index;
};

struct ffolder {
    u16 fileStart;
    u16 fileTotal;
};



struct imount {
    int fd;
    const char *path;
    struct vfs_operations *ops;
    struct vfs_devinfo dev;
    struct vfs_partition part;
    struct list_head entry;
    atomic_t ref;
    OS_MUTEX mutex;
    u8 avaliable;
    u8 part_num;
};

struct vfs_attr {
    u8 attr;
    u32 fsize;
    u32 sclust;
    struct sys_time crt_time;
    struct sys_time wrt_time;
};

typedef struct {
    struct imount *mt;
    struct vfs_devinfo *dev;
    struct vfs_partition *part;
    void *private_data;
} FILE;


struct vfscan {
    u8 scan_file;
    u8 subpath; //Subdirectory, set whether to scan only one layer
    u8 scan_dir;
    u8 attr;
    u8 cycle_mode;
    char sort;
    char ftype[20 * 3 + 1];
    u16 file_number;
    u16 file_counter;

    u16  dir_totalnumber;          // Total number of folders
    u16  musicdir_counter;          // The serial number of the folder where the file is played
    u16  fileTotalInDir;           //Number of files in the folder

    void *priv;
    struct vfs_devinfo *dev;
    struct vfs_partition *part;
    char  filt_dir[12];
};


struct vfs_operations {
    const char *fs_type;
    int (*mount)(struct imount *, int);
    int (*unmount)(struct imount *);
    int (*format)(struct vfs_devinfo *, struct vfs_partition *);
    int (*fset_vol)(struct vfs_partition *, const char *name);
    int (*fget_free_space)(struct vfs_devinfo *, struct vfs_partition *, u32 *space);
    int (*fopen)(FILE *, const char *path, const char *mode);
    int (*fread)(FILE *, void *buf, u32 len);
    int (*fread_fast)(FILE *, void *buf, u32 len);
    int (*fwrite)(FILE *, void *buf, u32 len);
    int (*fseek)(FILE *, int offset, int);
    int (*fseek_fast)(FILE *, int offset, int);
    int (*flen)(FILE *);
    int (*fpos)(FILE *);
    int (*fcopy)(FILE *, FILE *);
    int (*fget_name)(FILE *, u8 *name, int len);
    int (*fget_path)(FILE *, struct vfscan *, u8 *name, int len, u8 is_relative_path);
    int (*frename)(FILE *, const char *path);
    int (*fclose)(FILE *);
    int (*fdelete)(FILE *);
    int (*fscan)(struct vfscan *, const char *path, u8 max_deepth);
    int (*fscan_interrupt)(struct vfscan *, const char *path, u8 max_deepth, int (*callback)(void));
    void (*fscan_release)(struct vfscan *);
    int (*fsel)(struct vfscan *, int sel_mode, FILE *, int);
    int (*fget_attr)(FILE *, int *attr);
    int (*fset_attr)(FILE *, int attr);
    int (*fget_attrs)(FILE *, struct vfs_attr *);
    int (*fmove)(FILE *file, const char *path_dst, FILE *, int clr_attr);
    int (*ioctl)(void *, int cmd, int arg);
};

#define REGISTER_VFS_OPERATIONS(ops) \
	const struct vfs_operations ops SEC(.vfs_operations)


static inline struct vfs_partition *vfs_partition_next(struct vfs_partition *p)
{
    struct vfs_partition *n = (struct vfs_partition *)zalloc(sizeof(*n));

    if (n) {
        p->next = n;
    }
    return n;
}


static inline void vfs_partition_free(struct vfs_partition *p)
{
    struct vfs_partition *n = p->next;

    while (n) {
        p = n->next;
        free(n);
        n = p;
    }
}




struct imount *mount(const char *dev_name, const char *path, const char *fs_type,
                     int cache_num, void *dev_arg);   //mount

int unmount(const char *path);

int f_format(const char *path, const char *fs_type, u32 clust_size); //Format interface

int f_free_cache(const char *path);

/*----------------------------------------------------------------------------*/
/** @brief:
@param: fopen extension function
@note: fopen automatically opens and creates folders and files.
    Description:
    1. Device path + file, where the file input format is: "music/test/1/2/3/pk*.wav" "JL_REC/AC69****.wav" "JL_REC/AC690000.wav"
    2. The file name is marked with an *. The number of *indicates the number of variable numbers. The maximum size is 8+3. For example, the name of the variable number becomes XXX0001, XXXX002. If there is no *, only one file will be created and overwritten.
@date: 2020-07-22
*/
/*----------------------------------------------------------------------------*/

FILE *fopen(const char *path, const char *mode);

int fread(FILE *file, void *buf, u32 len);

int fwrite(FILE *file, void *buf, u32 len);

int fseek(FILE *file, int offset, int orig);

int fseek_fast(FILE *file, int offset, int orig);// Quick seek

int fread_fast(FILE *file, void *buf, u32 len); //fast read

int flen(FILE *file);

int fpos(FILE *file);

int fcopy(const char *format, ...);

int fget_name(FILE *file, u8 *name, int len);

int frename(FILE *file, const char *path);

int fclose(FILE *file);

int fdelete(FILE *file);
int fdelete_by_name(const char *fname);

int fget_free_space(const char *path, u32 *space);

int fget_path(FILE *file, struct vfscan *fscan, u8 *name, int len, u8 is_relative_path);

/* arg:
 *-t file type
 *-r includes subdirectories
 *-d scan folder
 *-a file attribute r: read, /: non
 *-s sorting method, t: sort by time, n: sort by file number
 */
struct vfscan *fscan(const char *path, const char *arg, u8 max_deepth); //Scan the interface and configure the parameters as above.

struct vfscan *fscan_interrupt(const char *path, const char *arg, u8 max_deepth, int (*callback)(void)); //Can interrupt scanning

struct vfscan *fscan_enterdir(struct vfscan *fs, const char *path);//Enter the specified subdirectory and scan only the file information in this directory

struct vfscan *fscan_exitdir(struct vfscan *fs); //Return to previous level

void fscan_release(struct vfscan *fs);

FILE *fselect(struct vfscan *fs, int selt_mode, int arg); //Select specified file

int fdir_exist(const char *dir); //check if the directory exists

int fdir(FILE *file, const char *arg, char *name, int len, struct fiter *iter);//There is no such interface yet

int fget_attr(FILE *file, int *attr); //Get file attributes

int fset_attr(FILE *file, int attr); //Set file properties

int fget_attrs(FILE *file, struct vfs_attr *attr);//Obtain file-related information such as attributes, cluster number, size, etc.

struct vfs_partition *fget_partition(const char *path);//Get partition part

int fset_vol(const char *path, const char *name);//Set volume label

int fmove(FILE *file, const char *path_dst, FILE **newFile, int clr_attr);//Not supported yet

int fcheck(FILE *file);//Not supported yet

int fget_err_code(const char *path); //Not supported yet

int fset_name_filter(const char *path, void *name_filter);//Not supported yet

int fget_folder(struct vfscan *fs, struct ffolder *arg); //Get the folder serial number and the number of files in the folder

int fset_lfn_buf(struct vfscan *fs, void *arg);//Set long file name buf
int fset_ldn_buf(struct vfscan *fs, void *arg);//Set long folder name buf

int fset_ext_type(const char *path, void *ext_type);//Set suffix type
int fopen_dir_info(const char *path, FILE **pp_file, void *dir_dj); //Open directory
int fenter_dir_info(FILE *file, void *dir_dj); //Enter directory
int fexit_dir_info(FILE *file); //quit
int fget_dir_info(FILE *file, u32 start_num, u32 total_num, void *buf_info); ////Get directory information

int fget_fat_outflash_addr(FILE *file, char *name, void *buf_info);//Obtain the actual physical address of the external flash (temporarily used in watch cases, special fat systems)

int fget_file_byname_indir(FILE *file, FILE **newFile, void *ext_name); //Get lyrics from song title

int fget_disp_info(FILE *file, void *arg); //Used to obtain long file names

int fmk_dir(const char *path, char *folder, u8 mode); //Create directory

int fget_encfolder_info(const char *path, char *folder, char *ext, u32 *last_num, u32 *total_num); //Get recording file information

int fname_to_path(char *result, const char *path, const char *fname, int len); //Concatenate path and file name

int get_last_num(void); //Recording gets the last sequence number.

void set_bp_info(u32 clust, u32 fsize, u32 *flag); //To set breakpoint parameters before scanning, you need to put bp info and release buf accordingly.
void put_bp_info(void);

int fsave_fat_table(FILE *file, u16 btr, u8 *buf);
int f_flush_wbuf(const char *path);
#endif  /* VFS_ENABLE */

#endif  /* __FS_H__ */






