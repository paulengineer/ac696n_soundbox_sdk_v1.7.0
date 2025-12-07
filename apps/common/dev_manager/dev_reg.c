#include "dev_reg.h"
#include "app_config.h"

//*------------------------------------------------------------------------------------------*/
/**@brief device configuration table
   @param For specific configuration items, please see the struct __dev_reg structure description.
   @return
   @note Note:
   			 For example, the logo logical drive letters sd0_rec/sd1_rec/udisk_rec are used to distinguish recording folders.
			 When defining a new device logical drive, be careful to avoid the "_rec" suffix as the device logical drive letter.
*/
/*----------------------------------------------------------------------------*/


const struct __dev_reg dev_reg[] = {
#if SDFILE_STORAGE && TCFG_CODE_FLASH_ENABLE
    //Built-in flash
    {
        /*Logo*/			SDFILE_DEV,
        /*Name*/			NULL,
        /*Storage path*/	SDFILE_MOUNT_PATH,
        /*Root path*/		SDFILE_RES_ROOT_PATH,
        /*Fs type*/			"sdfile",
    },
#endif
#if FLASH_INSIDE_REC_ENABLE
    //Built-in recording
    {
        /*Logo*/			"rec_sdfile",
        /*Name*/			NULL,
        /*Storage path*/	"mnt/rec_sdfile",
        /*Root path*/		"mnt/rec_sdfile/C/",
        /*Fs type*/			"rec_sdfile",
    },
#endif
#if (TCFG_SD0_ENABLE)
    //Sd0
    {
        /*Logo*/			"sd0",
        /*Name*/			"sd0",
        /*Storage path*/	"storage/sd0",
        /*Root path*/		"storage/sd0/C/",
        /*Fs type*/			"fat",
    },
#endif
#if (TCFG_SD1_ENABLE)
    //Sd1
    {
        /*Logo*/			"sd1",
        /*Name*/			"sd1",
        /*Storage path*/	"storage/sd1",
        /*Root path*/		"storage/sd1/C/",
        /*Fs type*/			"fat",
    },
#endif
#if (TCFG_UDISK_ENABLE)
    //U disk
    {
        /*Logo*/			"udisk0",
        /*Name*/			"udisk0",
        /*Storage path*/	"storage/udisk0",
        /*Root path*/		"storage/udisk0/C/",
        /*Fs type*/			"fat",
    },
#endif
#if (TCFG_SD0_ENABLE && TCFG_RECORD_FOLDER_DEV_ENABLE)
    //Sd0 recording folder partition
    {
        /*Logo*/			"sd0_rec",
        /*Name*/			"sd0",
        /*Storage path*/	"storage/sd0",
        /*Root path*/		"storage/sd0/C/"REC_FOLDER_NAME,
        /*Fs type*/			"fat",
    },
#endif
#if (TCFG_SD1_ENABLE && TCFG_RECORD_FOLDER_DEV_ENABLE)
    //Sd1 recording folder partition
    {
        /*Logo*/			"sd1_rec",
        /*Name*/			"sd1",
        /*Storage path*/	"storage/sd1",
        /*Root path*/		"storage/sd1/C/"REC_FOLDER_NAME,
        /*Fs type*/			"fat",
    },
#endif
#if (TCFG_UDISK_ENABLE && TCFG_RECORD_FOLDER_DEV_ENABLE)
    //U disk recording folder partition
    {
        /*Logo*/			"udisk0_rec",
        /*Name*/			"udisk0",
        /*Storage path*/	"storage/udisk0",
        /*Root path*/		"storage/udisk0/C/"REC_FOLDER_NAME,
        /*Fs type*/			"fat",
    },
#endif
#if TCFG_NOR_FAT
    //External fat partition
    {
        /*Logo*/			"fat_nor",
        /*Name*/			"fat_nor",
        /*Storage path*/	"storage/fat_nor",
        /*Root path*/		"storage/fat_nor/C/",
        /*Fs type*/			"fat",
    },
#endif
#if TCFG_NOR_FS
    //External flash resource partition
    {
        /*Logo*/			"res_nor",
        /*Name*/			"res_nor",
        /*Storage path*/	"storage/res_nor",
        /*Root path*/		"storage/res_nor/C/",
        /*Fs type*/			"nor_sdfile",
    },
#endif
#if TCFG_NOR_REC
    ///External recording partition
    {
        /*Logo*/			"rec_nor",
        /*Name*/			"rec_nor",
        /*Storage path*/	"storage/rec_nor",
        /*Root path*/		"storage/rec_nor/C/",
        /*Fs type*/			"rec_fs",
    },
#endif
    {
        /*Logo*/			"nor_ui",
        /*Name*/			"nor_ui",
        /*Storage path*/	"storage/nor_ui",
        /*Root path*/		"storage/nor_ui/C/",
        /*Fs type*/			"nor_sdfile",
    },
#if TCFG_VIR_UDISK_ENABLE
    // Virtual USB disk
    {
        /*Logo*/			"vir_udisk0",
        /*Name*/			"vir_udisk0",
        /*Storage path*/	"storage/vir_udisk0",
        /*Root path*/		"storage/vir_udisk0/C/",
        /*Fs type*/			"fat",
    },
#endif
#if TCFG_VIRFAT_FLASH_ENABLE
    //flash virtual fat
    {
        /*Logo*/			"virfat_flash",
        /*Name*/			"virfat_flash",
        /*Storage path*/	"storage/virfat_flash",
        /*Root path*/		"storage/virfat_flash/C/",
        /*Fs type*/			"sdfile_fat",
    },
#endif
    //<Please add new device parameters before reg end!!
    //<reg end
    {
        /*Logo*/			NULL,
        /*Name*/			NULL,
        /*Storage path*/	NULL,
        /*Root path*/		NULL,
        /*Fs type*/			NULL,
    },
};


