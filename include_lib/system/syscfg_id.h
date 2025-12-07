
#ifndef __JL_CFG_DEC_H__
#define __JL_CFG_DEC_H__

#include "typedef.h"

struct btif_item {
    u16 id;
    u16 data_len;
};


struct syscfg_operataions {
    int (*init)(void);
    int (*check_id)(u16 item_id);
    int (*read)(u16 item_id, u8 *buf, u16 len);
    int (*write)(u16 item_id, u8 *buf, u16 len);
    int (*dma_write)(u16 item_id, u8 *buf, u16 len);
    int (*read_string)(u16 item_id, u8 *buf, u16 len, u8 ver);
    u8 *(*ptr_read)(u16 item_id, u16 *len);
};

#define REGISTER_SYSCFG_OPS(cfg, pri) \
	const struct syscfg_operataions cfg SEC_USED(.syscfg.pri.ops)

//==================================================================================//
//                        System configuration items (VM, BTIF, cfg_bin) read and write interface //
//Interface description: //
// 	1.Input parameters //
// 		1)item_id: configuration item ID number, uniformly assigned by this file; //
// 		2)buf: used to store read/write data content; //
// 		3)len: the length of buf (byte), the length of buf must be greater than or equal to the read/write data length; //
// 	2. Return parameters: //
// 		1) Correct execution: The return value is equal to the actual length of the data read (greater than 0); //
// 		2) Execution error: The return value is less than or equal to 0, and less than 0 indicates the relevant error code; //
// 	3. Precautions when using the read-write interface: //
// 		1) The write interface cannot be called in an interrupt; //
// 		2) When calling this read-write interface, you should habitually judge the return value to check whether the read/write action is executed correctly; //
//==================================================================================//
int syscfg_read(u16 item_id, void *buf, u16 len);

int syscfg_read_btmac_blemac_from_bin(u16 item_id, void *buf, u16 len);

int syscfg_write(u16 item_id, void *buf, u16 len);

//This interface will write the vm area in dma mode by default. Please note that the buf address needs to be aligned according to 4bytes.
int syscfg_dma_write(u16 item_id, void *buf, u16 len);

//Read a certain piece of data among multiple pieces of data for the same configuration item. ver reads indicates which piece of data, ver starts from 0;
//Typical application: Read one of the multiple Bluetooth names in the configuration item CFG_BT_NAME;
int syscfg_read_string(u16 item_id, void *buf, u16 len, u8 ver);

//Read the configuration item, return: ptr: configuration item address pointer (can be directly accessed by CPU); len is the length of the configuration item
//Note: Only the configuration items in the cfg_tools.bin file are supported.
u8 *syscfg_ptr_read(u16 item_id, u16 *len);


//===================================================================================================//
//                                 Configuration item ID allocation instructions //
//	1. The configuration item ID number is allocated according to the storage area; //
//	2. There are three storage areas: 1) VM area; 2) sys_cfg.bin; 3) BTIF area //
//	3. Configuration item ID numbers are assigned as follows: //
//		0)[0]: Configuration item ID number 0 is the ID number reserved for the configuration item tool; //
//		1)[ 1 ~ 49]: 49 items in total, reserved for user customization, only stored in the VM area; //
//		2)[50 ~ 99]: 50 items in total, sdk related configuration items, only stored in the VM area; //
//		3)[100 ~ 127]: 28 items in total, sdk related configuration items, which can be stored in the VM area, sys_cfg.bin (as the default value) and BTIF area; //
//		4)[512 ~ 700]: 188 items in total, sdk related configuration items, only stored in sys_cfg.bin; //
//===================================================================================================//

//==================================================================================//
//                             User-defined configuration items [1 ~ 49] //
//==================================================================================//
#define 	CFG_USER_DEFINE_BEGIN		1
#define 	CFG_USER_DEFINE_END			49

//==================================================================================//
//                             Only save VM configuration items [50 ~ 99] //
//==================================================================================//
#define 	CFG_STORE_VM_ONLY_BEGIN		50
#define     AT_CHAR_DEV_NAME            51
#define 	CFG_STORE_VM_ONLY_END		99

//==================================================================================//
//         Configuration items that can be stored in VM, sys_cfg.bin (default value) and BTIF area [100 ~ 127] //
//		   (VM support extends to 511) //
//==================================================================================//
#define 	CFG_STORE_VM_BIN_BTIF_BEGIN	100
#define 	CFG_STORE_VM_BIN_BTIF_END	(VM_ITEM_MAX_NUM - 1) //Configure 128/256 in app cfg file

//===================================================================================================//
//ID number allocation plan:
// 1) ID related to APP CASE (0 ~ 50);
// 3) The lib library reserves ID (Bluetooth, trim value) (range: 61 ~ 127); //67 items
// 4) Extending the ID number with app_case requires larger ram resources (128 ~ 511);
//===================================================================================================//

//==================================================================================//
//                             SDK library reserved configuration items [61 ~ 127] //
//==================================================================================//
#define 	CFG_REMOTE_DB_INFO		    61
#define 	CFG_REMOTE_DB_00			62
#define 	CFG_REMOTE_DB_01			63
#define 	CFG_REMOTE_DB_02			64
#define 	CFG_REMOTE_DB_03			65
#define 	CFG_REMOTE_DB_04			66
#define 	CFG_REMOTE_DB_05			67
#define 	CFG_REMOTE_DB_06			68
#define 	CFG_REMOTE_DB_07			69
#define 	CFG_REMOTE_DB_08			70
#define 	CFG_REMOTE_DB_09			71
#define 	CFG_REMOTE_DB_10			72
#define 	CFG_REMOTE_DB_11			73
#define 	CFG_REMOTE_DB_12			74
#define 	CFG_REMOTE_DB_13			75
#define 	CFG_REMOTE_DB_14			76
#define 	CFG_REMOTE_DB_15			77
#define 	CFG_REMOTE_DB_16			78
#define 	CFG_REMOTE_DB_17			79
#define 	CFG_REMOTE_DB_18			80
#define 	CFG_REMOTE_DB_19			81
#define 	CFG_DAC_TEST_VOLT		    82
#define 	CFG_BLE_MODE_INFO 		    83
#define     CFG_TWS_PAIR_AA             84
#define     CFG_TWS_CONNECT_AA          85
#define     CFG_MUSIC_VOL               86
#define     CFG_CHARGESTORE_TWS_CHANNEL 87
#define 	CFG_DAC_DTB					88
#define 	CFG_MC_BIAS					89
#define 	CFG_POR_FLAG				90
#define 	CFG_MIC_LDO_VSEL			91
#define 	CFG_DAC_TRIM_INFO		    92
#define     CFG_BT_TRIM_INFO			93
#define     CFG_ANC_INFO				94
#define 	CFG_TWS_LOCAL_ADDR			95
#define 	CFG_TWS_REMOTE_ADDR			96
#define     CFG_TWS_COMMON_ADDR         97
#define     CFG_TWS_CHANNEL             98
#define		VM_PMU_VOLTAGE              99
#define		CFG_SYS_VOL                 100

//=========== btif & cfg_tool.bin & vm ============//
#define		CFG_BT_NAME    				101
#define     CFG_BT_MAC_ADDR             102
#define 	CFG_BLE_NAME				103
#define     CFG_BLE_MAC_ADDR            104
#define     VM_BLE_LOCAL_INFO           109
#define     CFG_BT_FRE_OFFSET			110
#define 	VM_GMA_ALI_PARA				111
#define 	VM_DMA_RAND					112
#define 	VM_GMA_MAC					113
#define 	VM_TME_AUTH_COOKIE			114
#define     VM_UPDATE_FLAG              115

#define     VM_RTC_TRIM                 116

#define     VM_BLE_REMOTE_DB_INFO       117
#define     VM_BLE_REMOTE_DB_00         118
#define     VM_BLE_REMOTE_DB_01         119
#define     VM_BLE_REMOTE_DB_02         120
#define     VM_BLE_REMOTE_DB_03         121
#define     VM_BLE_REMOTE_DB_04         122
#define     VM_BLE_REMOTE_DB_05         123
#define     VM_BLE_REMOTE_DB_06         124
#define     VM_BLE_REMOTE_DB_07         125
#define     VM_BLE_REMOTE_DB_08         126
#define     VM_BLE_REMOTE_DB_09         127

#define     CFG_ONLINE_EQ_DRC_DATA_ID   254//Online debugging save parameter id
#define     CFG_ONLINE_SAVE_ID          255//ID of file size saved online


//==================================================================================//
//                   Only configuration items stored in sys_cfg.bin [512 ~ 700] //
//==================================================================================//
#define 	CFG_STORE_BIN_ONLY_BEGIN	512
//Hardware configuration items [513 ~ 600]
#define		CFG_UART_ID		    		513
#define		CFG_HWI2C_ID				514
#define		CFG_SWI2C_ID				515
#define		CFG_HWSPI_ID				516
#define		CFG_SWSPI_ID				517
#define		CFG_SD_ID					518
#define		CFG_USB_ID					519
#define		CFG_LCD_ID					520
#define		CFG_TOUCH_ID				521
#define		CFG_IOKEY_ID				522
#define		CFG_ADKEY_ID				523
#define		CFG_AUDIO_ID				524
#define		CFG_VIDEO_ID				525
#define		CFG_WIFI_ID					526
#define		CFG_NIC_ID					527
#define		CFG_LED_ID					528
#define		CFG_POWER_MANG_ID			529
#define		CFG_IRFLT_ID				530
#define		CFG_PLCNT_ID				531
#define		CFG_PWMLED_ID				532
#define		CFG_RDEC_ID					533
#define		CFG_CHARGE_STORE_ID			534
#define		CFG_CHARGE_ID				535
#define    	CFG_LOWPOWER_V_ID   	    536
#define    	CFG_MIC_TYPE_ID   			537
#define    	CFG_COMBINE_SYS_VOL_ID 		538
#define    	CFG_COMBINE_CALL_VOL_ID 	539
#define    	CFG_LP_TOUCH_KEY_ID   		540

//Bluetooth configuration items [601 ~ 650]
#define     CFG_BT_RF_POWER_ID			601
#define    	CFG_TWS_PAIR_CODE_ID   		602
#define    	CFG_AUTO_OFF_TIME_ID   	    603
#define    	CFG_AEC_ID   	            604
#define    	CFG_UI_TONE_STATUS_ID   	605
#define    	CFG_KEY_MSG_ID   			606
#define    	CFG_LRC_ID   				607
#define    	CFG_DMS_ID   	            609
#define    	CFG_ANC_ID   	            610
#define     CFG_BLE_RF_POWER_ID			615

//Other configuration items [651 ~ 700]
#define 	CFG_STORE_BIN_ONLY_END		700



#endif

