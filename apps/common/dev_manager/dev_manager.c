#include "dev_manager.h"
#include "dev_reg.h"
#include "app_config.h"
#if TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0
#include "dev_multiplex_api.h"
#endif
#include "spi/nor_fs.h"
#include "dev_update.h"

// *indent off*

#if (TCFG_DEV_MANAGER_ENABLE)

#define DEV_MANAGER_TASK_NAME							"dev_mg"
#define DEV_MANAGER_SCAN_DISK_MAX_DEEPTH				9

///Device management master control handle
struct __dev_manager {
	struct list_head 	list;
	OS_MUTEX			mutex;
	OS_SEM			    sem;
	u32 				counter;
};
static struct __dev_manager dev_mg;
#define __this	(&dev_mg)


///Device node structure
struct __dev {
	struct list_head 	entry;
	struct __dev_reg 	*parm;//Equipment parameters
	struct imount 		*fmnt;
	volatile u8			valid:	1;//Valid device tag, valid here refers to whether there are playable files
	volatile u32		active_stamp;///Active device timestamp, record the last active device through the timestamp
};


static u32 __dev_manager_get_time_stamp(void)
{
	u32 counter = __this->counter;
	__this->counter ++;
	return counter;
}

int __dev_manager_add(char *logo, u8 need_mount)
{
	if (logo == NULL) {
		return DEV_MANAGER_ADD_ERR_PARM;
	}
	int i;
	printf("%s add start\n", logo);
	struct __dev_reg *p = NULL;
	struct __dev_reg *n;

	for(n=(struct __dev_reg *)dev_reg; n->logo != NULL; n++){
		if (!strcmp(n->logo, logo)) {
			p = n;
			break;
		}
	}

	if (p) {
		///Mount file system
		if (dev_manager_list_check_by_logo(logo)) {
			printf("dev online aready, err!!!\n");
			return DEV_MANAGER_ADD_IN_LIST_AREADY;
		}
		struct __dev *dev = (struct __dev *)zalloc(sizeof(struct __dev));
		if(dev == NULL){
			return DEV_MANAGER_ADD_ERR_NOMEM;
		}
		os_mutex_pend(&__this->mutex, 0);
		if(need_mount){
			dev->fmnt = mount(p->name, p->storage_path, p->fs_type, 3, NULL);
		}
		dev->parm = p;
		dev->valid = (dev->fmnt ? 1 : 0);
		dev->active_stamp = __dev_manager_get_time_stamp();//Timer get ms();
		list_add_tail(&dev->entry, &__this->list);
		os_mutex_post(&__this->mutex);
		printf("%s, %s add ok, dev->fmnt = %x,  %d\n", __FUNCTION__, logo, (int)dev->fmnt, dev->active_stamp);
		if(dev->fmnt == NULL){
			return DEV_MANAGER_ADD_ERR_MOUNT_FAIL;
		}
		return DEV_MANAGER_ADD_OK;
	}
	printf("dev_manager_add can not find logo %s\n",logo);
	return DEV_MANAGER_ADD_ERR_NOT_FOUND;
}

static int __dev_manager_del(char *logo)
{
	if (logo == NULL) {
		return -1;
	}
	struct __dev *dev, *n;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry_safe(dev, n, &__this->list, entry) {
		if (!strcmp(dev->parm->logo, logo)) {
			///Unmount file system
			if(dev->fmnt){
				unmount(dev->parm->storage_path);
			}
			list_del(&dev->entry);
			free(dev);
			printf("%s, %s del ok\n", __FUNCTION__, logo);
			break;
		}
	}
	os_mutex_post(&__this->mutex);
	return 0;
}

//*------------------------------------------------------------------------------------------*/
/**@brief device adds interface
   @param logo: logical drive letter, such as: sd0/sd1/udisk0, etc.
   @return 0: success, non-0 means failure
   @note
*/
/*----------------------------------------------------------------------------*/
int dev_manager_add(char *logo)
{
	if(logo == NULL){
		return -1;
	}
	int ret = 0;
#if TCFG_RECORD_FOLDER_DEV_ENABLE
	char rec_dev_logo[16] = {0};
	sprintf(rec_dev_logo, "%s%s", logo, "_rec");
	ret = __dev_manager_add(rec_dev_logo, 1);
	if(ret == DEV_MANAGER_ADD_OK){
		ret = __dev_manager_add(logo, 1);
		if(ret){
			__dev_manager_del(logo);
			__dev_manager_del(rec_dev_logo);
		}
	}else if(ret == DEV_MANAGER_ADD_ERR_NOT_FOUND){
		ret = __dev_manager_add(logo, 1);
	}
	else{
		ret = __dev_manager_add(logo, 0);
	}
#else
	ret = __dev_manager_add(logo, 1);
#endif//Tcfg record folder dev enable

	return ret;
}

//*------------------------------------------------------------------------------------------*/
/**@brief device deletion interface
   @param logo: logical drive letter, such as: sd0/sd1/udisk0, etc.
   @return 0: success, non-0 means failure
   @note
*/
/*----------------------------------------------------------------------------*/
int dev_manager_del(char *logo)
{
	if(logo == NULL){
		return -1;
	}
	__dev_manager_del(logo);
#if TCFG_RECORD_FOLDER_DEV_ENABLE
    char rec_dev_logo[16] = {0};
	sprintf(rec_dev_logo, "%s%s", logo, "_rec");
	__dev_manager_del(rec_dev_logo);
#endif//Tcfg record folder dev enable

	return 0;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Check whether the device is online through the device node
   @param dev: device node
   @return Returns the device node successfully, returns NULL on failure
   @note Check whether the device is in the device list through the device node
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_check(struct __dev *dev)
{
	if (dev == NULL) {
		return NULL;
	}
	struct __dev *p;
	list_for_each_entry(p, &__this->list, entry) {
		if(!(p->fmnt)){
			continue;
		}
		if (dev == p) {
			return p;
		}
	}
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Check whether the device is online through the drive letter
   @param logo: logical drive letter, such as: sd0/sd1/udisk0
   @return Returns the device node successfully, returns NULL on failure
   @note Check whether the device is in the device list through the device node
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_check_by_logo(char *logo)
{
	if (logo == NULL) {
		return NULL;
	}
	struct __dev *dev;
	list_for_each_entry(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if (!strcmp(dev->parm->logo, logo)) {
			return dev;
		}
	}
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the total number of devices
   @param valid:
   					1: Valid playable devices, 0; All devices, including playable devices and no playable devices
   @return total number of devices
   @note Determine interface parameters based on usage scenarios
*/
/*----------------------------------------------------------------------------*/
u32 dev_manager_get_total(u8 valid)
{
	u32 total_valid = 0;
	u32 total = 0;
	struct __dev *dev;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if (dev->valid) {
			total_valid++;
		}
		total ++;
	}
	os_mutex_post(&__this->mutex);
	return (valid ? total_valid : total);
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the first device in the device list
   @param valid:
   					1: Valid playable devices, 0; All devices, including playable devices and no playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note Determine interface parameters based on usage scenarios
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_first(u8 valid)
{
	struct __dev *dev = NULL;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if(valid){
			if (dev->valid) {
				os_mutex_post(&__this->mutex);
				return dev;
			}
		}else{
			os_mutex_post(&__this->mutex);
			return dev;
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the last device in the device list
   @param valid:
   					1: Search in valid playable devices
					0: Search in all devices, including playable devices and non-playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note Determine interface parameters based on usage scenarios
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_last(u8 valid)
{
	struct __dev *dev = NULL;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry_reverse(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if(valid){
			if (dev->valid) {
				os_mutex_post(&__this->mutex);
				return dev;
			}
		}else{
			os_mutex_post(&__this->mutex);
			return dev;
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the previous device node
   @param
   			dev: current device node
			valid:
   					1: Search in valid playable devices,
					0: Search in all devices, including playable devices and non-playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note Find the previous device in the linked list based on the currently set parameter device node.
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_prev(struct __dev *dev, u8 valid)
{
	if (dev == NULL) {
		return NULL;
	}
	struct __dev *p = NULL;
	os_mutex_pend(&__this->mutex, 0);
	if (dev_manager_check(dev) == NULL) {
		///The parameter passed in is invalid, return the active device
		os_mutex_post(&__this->mutex);
		return dev_manager_find_active(valid);
	}
	list_for_each_entry(p, &dev->entry, entry) {
        if((void*)p == (void*)(&__this->list)){
            continue;
        }
        if(!(p->fmnt)){
			continue;
		}
		if(valid){
			if (p->valid) {
				os_mutex_post(&__this->mutex);
				return p;
			}
		}else{
			os_mutex_post(&__this->mutex);
			return p;
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the next device node
   @param
   			dev: current device node
			valid:
   					1: Search in valid playable devices,
					0: Search in all devices, including playable devices and non-playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note Find the next device in the linked list based on the currently set parameter device node.
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_next(struct __dev *dev, u8 valid)
{
	if (dev == NULL) {
		return NULL;
	}
	struct __dev *p = NULL;
	os_mutex_pend(&__this->mutex, 0);
	if (dev_manager_check(dev) == NULL) {
		///The parameter passed in is invalid, return the active device
		os_mutex_post(&__this->mutex);
		return dev_manager_find_active(valid);
	}

	list_for_each_entry_reverse(p, &dev->entry, entry) {
        if((void*)p == (void*)(&__this->list)){
            continue;
        }
		if(!(p->fmnt)){
			continue;
		}
		if(valid){
			if (p->valid) {
				os_mutex_post(&__this->mutex);
				return p;
			}
		}else{
			os_mutex_post(&__this->mutex);
			return p;
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the current active device node
   @param
			valid:
   					1: Search in valid playable devices,
					0: Search in all devices, including playable devices and non-playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_active(u8 valid)
{
	struct __dev *dev = NULL;
	struct __dev *active = NULL;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if(valid){
			if (dev->valid) {
				if (active) {
					if (active->active_stamp < dev->active_stamp) {
						active = dev;
					}
				} else {
					active = dev;
				}
			}
		}else{
			if (active) {
				if (active->active_stamp < dev->active_stamp) {
					active = dev;
				}
			} else {
				active = dev;
			}

		}
	}
	os_mutex_post(&__this->mutex);
	return active;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the specified device node
   @param
   			logo: Specify the logical drive letter, such as: sd0/sd1/udisk0
			valid:
   					1: Search in valid playable devices,
					0: Search in all devices, including playable devices and non-playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_spec(char *logo, u8 valid)
{
	if (logo == NULL) {
		return NULL;
	}
	struct __dev *dev = NULL;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if (!strcmp(dev->parm->logo, logo)) {
			if(valid){
				if (dev->valid) {
					os_mutex_post(&__this->mutex);
					return dev;
				}
			}else{
				os_mutex_post(&__this->mutex);
				return dev;
			}
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the specified serial number device node
   @param
   			index: specifies the sequence number, which refers to the order in the device list
			valid:
   					1: Search in valid playable devices,
					0: Search in all devices, including playable devices and non-playable devices
   @return Returns the device node successfully, returns NULL if failed
   @note
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_find_by_index(u32 index, u8 valid)
{
	struct __dev *dev = NULL;
	u32 i = 0;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {
		if(!(dev->fmnt)){
			continue;
		}
		if(valid){
			if (dev->valid) {
				if (i == index) {
					os_mutex_post(&__this->mutex);
					return dev;
				}
				i++;
			}
		}else{
			if (i == index) {
				os_mutex_post(&__this->mutex);
				return dev;
			}
			i++;
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Device scan and release
   @param
   			fsn: scan handle
   @return None
   @note
*/
/*----------------------------------------------------------------------------*/
void dev_manager_scan_disk_release(struct vfscan *fsn)
{
	if (fsn) {
		fscan_release(fsn);
	}
}
//*------------------------------------------------------------------------------------------*/
/**@brief Device scan
   @param
   			dev: device node
   			path: Specify the scan directory
   			parm: scanning parameters, including file suffixes, etc.
   			cycle_mode: playback cycle mode
			callback: Scan interrupt callback
   @return Returns the scan control handle successfully, returns NULL on failure
   @note
*/
/*----------------------------------------------------------------------------*/
struct vfscan *dev_manager_scan_disk(struct __dev *dev, const char *path, const char *parm, u8 cycle_mode, struct __scan_callback *callback)
{
	if (dev_manager_check(dev) == NULL) {
		return NULL;
	}
#if TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0

#if (TCFG_DM_MULTIPLEX_WITH_SD_PORT == 0)     //0:sd0 1:sd1 //dm sd configuration participating in reuse
        if(!memcmp(dev->parm->logo ,"sd0",strlen("sd0"))){
#else
        if(!memcmp(dev->parm->logo ,"sd1",strlen("sd1"))){
#endif
            dev_usb_change_sd();
        }

    if(!memcmp(dev->parm->logo ,"udisk",strlen("udisk")))
        dev_sd_change_usb();

    if (dev_manager_online_check(dev, 1) == NULL) {
        printf("mult remount fail !!!\n");
        return NULL;
    }
#endif
	char *fsn_path = NULL;
	char *tmp_path = NULL;
	if (path) {
		if (*path == '/') {
			path++;
		}
		tmp_path = zalloc(strlen(dev->parm->root_path) + strlen(path) + 1);
		if (tmp_path == NULL) {
			return NULL;
		}
		sprintf(tmp_path, "%s%s", dev->parm->root_path, path);
		fsn_path = tmp_path;
	} else {
		fsn_path = dev->parm->root_path;
	}
	printf("fsn_path = %s, scan parm = %s\n", fsn_path, parm);
	struct vfscan *fsn;
	/* Clock add set(scan disk clk); */
	if(callback && callback->enter){
		callback->enter(dev);//Pre-scan processing, you can increase the system clock and other processing in the registered callback
	}
	fsn = fscan_interrupt(
			(const char *)fsn_path,
			parm,
			DEV_MANAGER_SCAN_DISK_MAX_DEEPTH,
			((callback) ? callback->scan_break : NULL));
	/* Clock remove set(scan disk clk); */
	if(callback && callback->exit){
		callback->exit(dev);//Post-scan processing can be restored to the state before enter in the registered callback.
	}
	if (fsn) {
		if (fsn->file_number == 0) {
			printf("dev nofile\n");
#if (TCFG_DEV_UPDATE_IF_NOFILE_ENABLE)
			///There is no file to find the upgrade file.
			dev_update_check(dev->parm->logo);
#endif/*TCFG_DEV_UPDATE_IF_NOFILE_ENABLE*/
			///If there is no file, release the fsn and reduce the processing of external processes.
			dev_manager_scan_disk_release(fsn);
			fsn = NULL;
		} else {
			fsn->cycle_mode = cycle_mode;
		}
	}

	if (tmp_path) {
		free(tmp_path);
	}
	return fsn;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Specifies whether the device is valid through the device node tag
   @param
   			dev: device node
			flag:
   					1: The device is valid,
					0: The device is invalid
   @return
   @note Invalid here refers to whether there are playable files
*/
/*----------------------------------------------------------------------------*/
void dev_manager_set_valid(struct __dev *dev, u8 flag)
{
	os_mutex_pend(&__this->mutex, 0);
	if (dev_manager_check(dev)) {
		dev->valid = flag;
	}
	os_mutex_post(&__this->mutex);
}
//*------------------------------------------------------------------------------------------*/
/**@brief Whether the device specified by the logical drive letter mark is valid
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
			flag:
   					1: The device is valid,
					0: The device is invalid
   @return
   @note Invalid here refers to whether there are playable files
*/
/*----------------------------------------------------------------------------*/
void dev_manager_set_valid_by_logo(char *logo, u8 flag)
{
	if (logo == NULL) {
		return ;
	}
	struct __dev *dev = NULL;
	os_mutex_pend(&__this->mutex, 0);
	dev = dev_manager_check_by_logo(logo);
	if (dev) {
		dev->valid = flag;
	}
	os_mutex_post(&__this->mutex);
}
//*------------------------------------------------------------------------------------------*/
/**@brief activates the device of the specified device node
   @param
   			dev: device node
   @return
   @note This interface can change the device to the latest active device
*/
/*----------------------------------------------------------------------------*/
void dev_manager_set_active(struct __dev *dev)
{
	os_mutex_pend(&__this->mutex, 0);
	if (dev_manager_check(dev)) {
		dev->active_stamp = __dev_manager_get_time_stamp();//Timer get ms();
	}
	os_mutex_post(&__this->mutex);
}
//*------------------------------------------------------------------------------------------*/
/**@brief Activate the device with the specified logical drive letter
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return
   @note This interface can change the device to the latest active device
*/
/*----------------------------------------------------------------------------*/
void dev_manager_set_active_by_logo(char *logo)
{
	if (logo == NULL) {
		return ;
	}
	struct __dev *dev = NULL;
	os_mutex_pend(&__this->mutex, 0);
	dev = dev_manager_check_by_logo(logo);
	if (dev) {
		dev->active_stamp = __dev_manager_get_time_stamp();//Timer get ms();
	}
	os_mutex_post(&__this->mutex);
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the logical drive letter of the device node
   @param
   			dev: device node
   @return Successfully returns the logical drive letter, such as: sd0/sd1/udisk0, failure returns NULL
   @note
*/
/*----------------------------------------------------------------------------*/
char *dev_manager_get_logo(struct __dev *dev)
{
	char *logo = NULL;
	os_mutex_pend(&__this->mutex, 0);
	if (dev_manager_check(dev) == NULL) {
		os_mutex_post(&__this->mutex);
		return NULL;
	}
	logo = dev->parm->logo;
	os_mutex_post(&__this->mutex);
	return logo;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the logical drive letter of the physical device node (remove the _rec suffix)
   @param
   			dev: device node
   @return Successfully returns the logical drive letter, such as: sd0/sd1/udisk0, failure returns NULL
   @note The physical logical drive letter refers to the non-recording folder device drive letter (recording folder device such as: sd0_rec)
*/
/*----------------------------------------------------------------------------*/
char *dev_manager_get_phy_logo(struct __dev *dev)
{
    char *logo = dev_manager_get_logo(dev);
    char phy_dev_logo[16] = {0};
    if (logo) {
        char *str = strstr(logo, "_rec");
        if (str) {
            strncpy(phy_dev_logo, logo, strlen(logo) - strlen(str));
			struct __dev *phy_dev = dev_manager_find_spec(phy_dev_logo, 0);
			return dev_manager_get_logo(phy_dev);
        }
	}
	return logo;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the logical drive letter of the recording folder device node (append _rec suffix)
   @param
   			dev: device node
   @return Successfully returns the logical drive letter, such as: sd0_rec/sd1_rec/udisk0_rec, failure returns NULL
   @note
*/
/*----------------------------------------------------------------------------*/
char *dev_manager_get_rec_logo(struct __dev *dev)
{
    char *logo = dev_manager_get_logo(dev);
    char rec_dev_logo[16] = {0};
    if (logo) {
        char *str = strstr(logo, "_rec");
		if (!str) {
			sprintf(rec_dev_logo, "%s%s", logo, "_rec");
			struct __dev *rec_dev = dev_manager_find_spec(rec_dev_logo, 0);
			return dev_manager_get_logo(rec_dev);
        }
	}
	return logo;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the device file system root directory through the device node
   @param
   			dev: device node
   @return Returns to the root directory successfully, returns NULL on failure
   @note
*/
/*----------------------------------------------------------------------------*/
char *dev_manager_get_root_path(struct __dev *dev)
{
	char *path = NULL;
	os_mutex_pend(&__this->mutex, 0);
	if (dev_manager_check(dev) == NULL) {
		os_mutex_post(&__this->mutex);
		return NULL;
	}
	path = dev->parm->root_path;
	os_mutex_post(&__this->mutex);
	return path;
}
//*------------------------------------------------------------------------------------------*/
/**@brief Get the device file system root directory through the logical drive letter
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return Returns to the root directory successfully, returns NULL on failure
   @note
*/
/*----------------------------------------------------------------------------*/
char *dev_manager_get_root_path_by_logo(char *logo)
{
	char *path = NULL;
	os_mutex_pend(&__this->mutex, 0);
	struct __dev *dev = dev_manager_check_by_logo(logo);
	if (dev == NULL) {
		os_mutex_post(&__this->mutex);
		return NULL;
	}
	path = dev->parm->root_path;
	os_mutex_post(&__this->mutex);
	return path;
}

//*------------------------------------------------------------------------------------------*/
/**@brief Obtain device mount information through device nodes
   @param
            dev: device node
   @return Returns the corresponding pointer successfully, returns NULL on failure
   @note
*/
/*----------------------------------------------------------------------------*/
struct imount *dev_manager_get_mount_hdl(struct __dev *dev)
{
    if (dev == NULL) {
        return NULL;
    }else{
        return dev->fmnt;
    }
}
//*------------------------------------------------------------------------------------------*/
/**@brief Determine whether the device is online based on the logical drive letter
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
			valid：
				1: Check for valid playable devices
				0: Check all devices
   @return 1: online 0: not online
   @note
*/
/*----------------------------------------------------------------------------*/
int dev_manager_online_check_by_logo(char *logo, u8 valid)
{
	struct __dev *dev = dev_manager_find_spec(logo, valid);
	return (dev ? 1 : 0);
}
//*------------------------------------------------------------------------------------------*/
/**@brief Determine whether the device is online through the device node
   @param
   			dev: device node
			valid：
				1: Check for valid playable devices
				0: Check all devices
   @return 1: online 0: not online
   @note
*/
/*----------------------------------------------------------------------------*/
int dev_manager_online_check(struct __dev *dev, u8 valid)
{
	if (dev_manager_check(dev) == NULL) {
		return 0;
	}else{
		if(valid){
			return (dev->valid ? 1 : 0);
		}else{
			return 1;
		}
	}
}

//*------------------------------------------------------------------------------------------*/
/**@brief Determine whether the device is in the device list through the logical drive letter
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return 1: In the device list, 0: Not in the device list
   @note This interface will check all devices in the device list, ignoring the status of mount, valid, etc.
*/
/*----------------------------------------------------------------------------*/
struct __dev *dev_manager_list_check_by_logo(char *logo)
{
	if (logo == NULL) {
		return 0;
	}
	struct __dev *dev;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {
		if (!strcmp(dev->parm->logo, logo)) {
			os_mutex_post(&__this->mutex);
			return dev;
		}
	}
	os_mutex_post(&__this->mutex);
	return NULL;
}

//*------------------------------------------------------------------------------------------*/
/**@brief Check the linked list for unmounted devices and remount them
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return 1: In the device list, 0: Not in the device list
   @note This interface will check all devices in the device list, ignoring the status of mount, valid, etc.
*/
/*----------------------------------------------------------------------------*/
void dev_manager_list_check_mount(void)
{
	struct __dev *dev;
	os_mutex_pend(&__this->mutex, 0);
	list_for_each_entry(dev, &__this->list, entry) {

        if(dev->fmnt){
            unmount(dev->parm->storage_path);
            dev->fmnt = NULL;
        }

		if(dev->fmnt == NULL){
			struct __dev_reg *p = dev->parm;
			dev->fmnt = mount(p->name, p->storage_path, p->fs_type, 3, NULL);
			dev->valid = (dev->fmnt ? 1 : 0);
		}
	}
	os_mutex_post(&__this->mutex);
}

//*------------------------------------------------------------------------------------------*/
/**@brief device mounting
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return 0: success, -1: failure
   @note If you need to actively mount the device, you can call the interface.
*/
/*----------------------------------------------------------------------------*/
static int __dev_manager_mount(char *logo)
{
	int ret = 0;
	os_mutex_pend(&__this->mutex, 0);
	struct __dev *dev = dev_manager_list_check_by_logo(logo);
	if (dev == NULL) {
		os_mutex_post(&__this->mutex);
		return -1;
	}
	if(dev->fmnt == NULL){
		struct __dev_reg *p = dev->parm;
		dev->fmnt = mount(p->name, p->storage_path, p->fs_type, 3, NULL);
		dev->valid = (dev->fmnt ? 1 : 0);
	}
	ret = (dev->valid ? 0 : -1);
	os_mutex_post(&__this->mutex);
	return ret;
}
//*------------------------------------------------------------------------------------------*/
/**@brief device uninstallation
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return 0: success, -1: failure
   @note If you need to actively unmount the device, you can call the interface.
*/
/*----------------------------------------------------------------------------*/
static int __dev_manager_unmount(char *logo)
{
	os_mutex_pend(&__this->mutex, 0);
	struct __dev *dev = dev_manager_check_by_logo(logo);
	if (dev == NULL) {
		os_mutex_post(&__this->mutex);
		return -1;
	}
	if(dev->fmnt){
		unmount(dev->parm->storage_path);
		dev->fmnt = NULL;
	}
	dev->valid = 0;
	os_mutex_post(&__this->mutex);
	return 0;
}

//*------------------------------------------------------------------------------------------*/
/**@brief device mounting
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return 0: success, -1: failure
   @note Use with caution
*/
/*----------------------------------------------------------------------------*/
int dev_manager_mount(char *logo)
{
	int ret = __dev_manager_mount(logo);
	if(ret == 0){
#if TCFG_RECORD_FOLDER_DEV_ENABLE
		char rec_dev_logo[16] = {0};
		sprintf(rec_dev_logo, "%s%s", logo, "_rec");
		ret = __dev_manager_mount(rec_dev_logo);
		if(ret){
			__dev_manager_unmount(logo);
		}
#endif
	}
	return ret;
}

//*------------------------------------------------------------------------------------------*/
/**@brief device uninstallation
   @param
   			logo: logical drive letter, such as: sd0/sd1/udisk0
   @return 0: success, -1: failure
   @note Use with caution
*/
/*----------------------------------------------------------------------------*/
int dev_manager_unmount(char *logo)
{
	int err = 0;
#if TCFG_RECORD_FOLDER_DEV_ENABLE
	char rec_dev_logo[16] = {0};
	sprintf(rec_dev_logo, "%s%s", logo, "_rec");
	__dev_manager_unmount(rec_dev_logo);
#endif
	err = __dev_manager_unmount(logo);
	return err;
}


//*------------------------------------------------------------------------------------------*/
/**@brief device detection thread processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void hidden_file(u8 flag);
static void dev_manager_task(void *p)
{
	int res = 0;
	int msg[8] = {0};
	///Filter hidden files with names beginning with and .
	hidden_file(1);
	///device initialization,
	devices_init();

#if SDFILE_STORAGE && TCFG_CODE_FLASH_ENABLE
	dev_manager_add(SDFILE_DEV);
#endif

#if TCFG_NOR_REC
	dev_manager_add("rec_nor");
#endif

#if TCFG_NOR_FAT
    dev_manager_add("fat_nor");
#endif

#if TCFG_NOR_FS
	dev_manager_add("res_nor");
#endif

#if TCFG_VIR_UDISK_ENABLE
	dev_manager_add("vir_udisk0");
#endif

#if TCFG_VIRFAT_FLASH_ENABLE
	dev_manager_add("virfat_flash");
    dev_manager_set_valid_by_logo("virfat_flash", 0);///Set device as invalid device
#endif

#if FLASH_INSIDE_REC_ENABLE
    set_rec_capacity(512*1024);//You need to set the capacity first, making sure it is smaller than the ini file setting size.
    _sdfile_rec_init();
	dev_manager_add("rec_sdfile");
#endif

	os_sem_post(&__this->sem);

	while (1) {
		res = os_task_pend("taskq", msg, ARRAY_SIZE(msg));
		switch (res) {
			case OS_TASKQ:
				switch (msg[0]) {
					case Q_EVENT:
						break;
					case Q_MSG:
						break;
					default:
						break;
				}
				break;
			default:
				break;
		}
	}
}

void dev_manager_var_init()
{
	memset(__this, 0, sizeof(struct __dev_manager));
	INIT_LIST_HEAD(&__this->list);
	os_mutex_create(&__this->mutex);
}

#endif/*TCFG_DEV_MANAGER_ENABLE*/
//*------------------------------------------------------------------------------------------*/
/**@brief Device Manager initialization
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void dev_manager_init(void)
{
#if (TCFG_DEV_MANAGER_ENABLE)
    dev_manager_var_init();

	os_sem_create(&__this->sem, 0);

	int err = task_create(dev_manager_task, NULL, DEV_MANAGER_TASK_NAME);
	if (err != OS_NO_ERR) {
		ASSERT(0, "task_create fail!!! %x\n", err);
	}
	os_sem_pend(&__this->sem, 0);
#else
	devices_init();
#endif
}

