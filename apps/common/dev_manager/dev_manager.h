#ifndef __DEV_MANAGER_H__
#define __DEV_MANAGER_H__

#include "system/includes.h"
#include "typedef.h"
#include "system/fs/fs.h"

enum {
    DEV_MANAGER_ADD_OK = 0x0,
    DEV_MANAGER_ADD_IN_LIST_AREADY,
    DEV_MANAGER_ADD_ERR_PARM,
    DEV_MANAGER_ADD_ERR_NOMEM,
    DEV_MANAGER_ADD_ERR_NOT_FOUND,
    DEV_MANAGER_ADD_ERR_MOUNT_FAIL,
};


struct __dev;

struct __scan_callback {
    void (*enter)(struct __dev *dev);
    void (*exit)(struct __dev *dev);
    int (*scan_break)(void);
};

//Dev manager adds device node
int dev_manager_add(char *logo);
//Dev manager deletes device node
int dev_manager_del(char *logo);
//Dev manager gets the total number of devices
u32 dev_manager_get_total(u8 valid);
//Dev manager checks whether the device is in the device list through the device node
struct __dev *dev_manager_check(struct __dev *dev);
//Dev manager checks whether the device is in the device list through the logical drive letter
struct __dev *dev_manager_check_by_logo(char *logo);
//Dev manager finds the first device
struct __dev *dev_manager_find_first(u8 valid);
//Dev manager finds the last device
struct __dev *dev_manager_find_last(u8 valid);
//Dev manager finds the previous device of the parameter device
struct __dev *dev_manager_find_prev(struct __dev *dev, u8 valid);
//Dev manager finds the device after the parameter device
struct __dev *dev_manager_find_next(struct __dev *dev, u8 valid);
//Dev manager finds last active device
struct __dev *dev_manager_find_active(u8 valid);
//Dev manager searches for the device corresponding to the specified logical drive letter
struct __dev *dev_manager_find_spec(char *logo, u8 valid);
//Dev manager searches for a device with a specified serial number
struct __dev *dev_manager_find_by_index(u32 index, u8 valid);
//Dev manager scan handle release
void dev_manager_scan_disk_release(struct vfscan *fsn);
//Dev manager scans disk
struct vfscan *dev_manager_scan_disk(struct __dev *dev, const char *path, const char *parm, u8 cycle_mode, struct __scan_callback *callback);
//Dev manager sets the specified device node device to be valid
void dev_manager_set_valid(struct __dev *dev, u8 flag);
//Dev manager sets the specified device node device as the last active device
void dev_manager_set_active(struct __dev *dev);
//Dev manager sets the device with the specified logical drive letter to be valid
void dev_manager_set_valid_by_logo(char *logo, u8 flag);
//Dev manager sets the device with the specified logical drive letter as the last active device
void dev_manager_set_active_by_logo(char *logo);
//Dev manager obtains the logical drive letter of the specified device node
char *dev_manager_get_logo(struct __dev *dev);
//Get the logical drive letter of the physical device node (remove the rec suffix)
char *dev_manager_get_phy_logo(struct __dev *dev);
//Get the logical drive letter of the recording folder device node (append rec suffix)
char *dev_manager_get_rec_logo(struct __dev *dev);
//Dev manager obtains the file system root directory of the specified device node
char *dev_manager_get_root_path(struct __dev *dev);
//Dev manager obtains the file system root directory of the device with the specified logical drive letter
char *dev_manager_get_root_path_by_logo(char *logo);
//Dev manager obtains device mount information through device nodes
struct imount *dev_manager_get_mount_hdl(struct __dev *dev);
//Dev manager checks whether the device is online through the device node
int dev_manager_online_check(struct __dev *dev, u8 valid);
//Dev manager checks whether the device is online through the logical drive letter
int dev_manager_online_check_by_logo(char *logo, u8 valid);
//Determine whether the device is in the device list by using the logical drive letter
struct __dev *dev_manager_list_check_by_logo(char *logo);
//Check the linked list for unmounted devices and remount them
void dev_manager_list_check_mount(void);
//Device mount
int dev_manager_mount(char *logo);
//Device uninstall
int dev_manager_unmount(char *logo);

//Dev manager initialization
void dev_manager_init(void);

void dev_manager_var_init();

#endif//Dev manager h

