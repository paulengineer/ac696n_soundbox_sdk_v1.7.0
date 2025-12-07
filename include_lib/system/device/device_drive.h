#ifndef __DEVICE_DRIVE_H__
#define __DEVICE_DRIVE_H__

#include "typedef.h"
#include "errno-base.h"
#include "ioctl.h"

#ifndef __UBOOT

#ifndef _MANGO_OS_
#define _MANGO_OS_
#endif

#endif

#ifdef _MANGO_OS_
#include "os/os_api.h"
#else


#ifndef __UBOOT

#ifndef _WIN_DEBUG_
#define _WIN_DEBUG_
#endif

#endif

#ifdef _WIN_DEBUG_
#include <pthread.h>
typedef pthread_mutex_t OS_MUTEX;
typedef u32 OS_ERR;
#define OS_ERR_NONE 0

#else
typedef u32 OS_MUTEX, OS_ERR;
#define OS_ERR_NONE 0

#endif
#endif


#ifdef __cplusplus
extern "C" {
#endif

struct dev_mutex {
    OS_MUTEX *write_mutex;
    OS_MUTEX *read_mutex;
};
typedef enum _dev_type {

    DEV_SDCRAD_0 = 0X10,
    DEV_SDCRAD_1,
    DEV_SDCRAD_2,

    DEV_UDISK_H0,
    DEV_UDISK_H1,
    DEV_UDISK_F0,

    DEV_NOR_FLASH,
    DEV_NAND_FLASH,

    DEV_STORAGE = 0x100,
    DEV_LOGIC_DISK = 0x101,
    DEV_USB_SLAVE,
    DEV_USB_HOST,
    DEV_HID = 0x200,
    DEV_NET,
    DEV_AUDIO,
    DEV_ISP,
} dev_type;

//    struct partition_table
//    {
//        int partition_addr;
//        int partition_size;
//    };
typedef struct DEV_IO {
    const char name[8];
    s32(*mount)(void *volatile parm);
    s32(*unmount)();
    s32(*read)(u8 *volatile buf, u32 addr, u32 len);
    s32(*write)(u8 *volatile buf, u32 addr, u32 len);
    s32(*ioctrl)(void *volatile parm, u32 cmd);
    s32(*power)(u32 mod);
    s32(*detect)(); //Equipment status detection

    struct dev_mutex *mutex;
    dev_type device_type;

    void *private_data;//Device private attributes are used to provide additional interfaces or store some device characteristics.
} dev_io_t;



//Device status:
typedef enum dev_sta {
    DEV_OFFLINE  = 0, //0 The device switches from online to offline.
    DEV_ONLINE = 1, //1 The device switches from offline to online.
    DEV_HOLD = 2, //2 Other values ​​indicate that the device status has not changed.

    DEV_POWER_ON = 0x10,	//		0x10 – boot
    DEV_POWER_OFF,		//		0x11 -Shutdown
    DEV_POWER_STANDBY, //    0x12 -Standby
    DEV_POWER_WAKEUP,	//	0x13-wake up
} DEV_STA;
//Device error code:
typedef enum dev_err {
    DEV_ERR_NONE = 0,
    DEV_ERR_NOT_MOUNT,
    DEV_ERR_OVER_CAPACITY,

    DEV_ERR_UNKNOW_CLASS,

    DEV_ERR_NOT_READY,//The device is online but has not been initialized.
    DEV_ERR_LUN,

    DEV_ERR_TIMEOUT,
    DEV_ERR_CMD_TIMEOUT,
    DEV_ERR_READ_TIMEOUT,//0x08
    DEV_ERR_WRITE_TIMEOUT,

    DEV_ERR_OFFLINE,//0x0a

    DEV_ERR_CRC,
    DEV_ERR_CMD_CRC,
    DEV_ERR_READ_CRC,
    DEV_ERR_WRITE_CRC,

    DEV_ERR_CONTROL_STALL,
    DEV_ERR_RXSTALL,//0x10
    DEV_ERR_TXSTALL,
    DEV_ERR_CONTROL,

    DEV_ERR_NOT_STORAGE,
    DEV_ERR_INVALID_PATH,
    DEV_ERR_INVALID_DATA,
    DEV_ERR_OUTOFMEMORY,
    DEV_ERR_HANDLE_FREE,
    DEV_ERR_INVALID_HANDLE,//24
    DEV_ERR_INVALID_BUF,
    DEV_ERR_INUSE,
    DEV_ERR_NO_READ,
    DEV_ERR_NO_WRITE,
    DEV_ERR_NO_IOCTL,
    DEV_ERR_NO_POWER,
    DEV_ERR_NOT_EXIST,
    DEV_ERR_UNKNOW,
} DEV_ERR;


#define DEV_GENERAL_MAGIC	0xe0
//Commands that each device must support
#define DEV_GET_STATUS     		_IOR(DEV_GENERAL_MAGIC,0xe0,u32)	//Get device status, online, offline, power_on, power_off, standby,...
//-ENOTTY is returned when the device does not support the following commands.
#define DEV_GET_BLOCK_SIZE      _IOR(DEV_GENERAL_MAGIC,0xe1,u32)	//Get the block size of a storage device
#define DEV_GET_BLOCK_NUM   	_IOR(DEV_GENERAL_MAGIC,0xe2,u32)	//Get the total number of blocks in a storage device
#define DEV_GET_DEV_ID          _IOR(DEV_GENERAL_MAGIC,0xe3,u32)	//Get the ID of the device. SD/TF card returns "sdtf" (0x73647466)
#define DEV_SECTOR_ERASE        _IOW(DEV_GENERAL_MAGIC,0xe4,u32)    //Device page wipe
#define DEV_BLOCK_ERASE         _IOW(DEV_GENERAL_MAGIC,0xe5,u32)    //Device block erase
#define DEV_CHIP_ERASE          _IOW(DEV_GENERAL_MAGIC,0xe6,u32)    //Device wipe
#define DEV_GET_TYPE            _IOR(DEV_GENERAL_MAGIC,0xe7,u32)    //Returns the dev type of the device
#define DEV_CHECK_WPSTA         _IOR(DEV_GENERAL_MAGIC,0xe8,u32)    //Detect the write protection status of the device. When the parameter is 1, it returns the write inclusion status of the device. When it is 0, it releases the write protection. When it is 1, it adds write protection.

#define typecheck(type,x) \
    ({      type __dummy; \
        typeof(x) __dummy2; \
        (void)(&__dummy == &__dummy2); \
        1; \
    })
#ifndef time_after
#define time_after(a,b)  (typecheck(u32, a) && \
                          typecheck(u32, b) && \
                          ((s32)(b) - (s32)(a) < 0))
#endif

#ifndef time_before
#define time_before(a,b) time_after(b,a)
#endif


#ifdef __cplusplus

}
#endif


#endif

