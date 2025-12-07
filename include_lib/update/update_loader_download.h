#ifndef _UPDATE_LOADER_DOWNLOAD_H_
#define _UPDATE_LOADER_DOWNLOAD_H_

#include "typedef.h"

extern const int config_update_mode;
extern const int support_dual_bank_update_en;
#define UPDATE_MODULE_IS_SUPPORT(x) 		(config_update_mode & x)
#define UPDATE_SUPPORT_DEV_IS_NULL()		(config_update_mode == UPDATE_DEV_NULL)
#define UPDATE_DUAL_BANK_IS_SUPPORT()		(1 == support_dual_bank_update_en)

struct __tws_ota_para {
    u32 fm_size;
    u16 fm_crc16;
    u16 max_pkt_len;
};

typedef struct _ret_code {
    int stu;
    u8 err_code;
} update_ret_code_t;

typedef struct _update_op_api_tws {
    //for tws ota start
    int (*tws_ota_start)(void *priv);
    int (*tws_ota_data_send)(u8 *buf, u16 len);
    int (*tws_ota_err)(u8);
    u16(*enter_verfiy_hdl)(void *priv);
    u16(*exit_verify_hdl)(u8 *, u8 *);
    u16(*update_boot_info_hdl)(void *priv);
    int (*tws_ota_result_hdl)(u8);
    int (*tws_ota_data_send_pend)(void);
    //for user chip update
    int (*tws_ota_user_chip_update_send)(u8 cmd, u8 *buf, u16 len);
} update_op_tws_api_t;  //Interface for tws synchronization upgrade

typedef struct _update_op_api_t {
    void (*ch_init)(void (*resume_hdl)(void *priv), int (*sleep_hdl)(void *priv));
    u16(*f_open)(void);
    u16(*f_read)(void *fp, u8 *buff, u16 len);
    int (*f_seek)(void *fp, u8 type, u32 offset);
    u16(*f_stop)(u8 err);
    int (*notify_update_content_size)(void *priv, u32 size);
    void (*ch_exit)(void *priv);
} update_op_api_t;

extern const update_op_api_t lmp_ch_update_op;
extern const update_op_api_t strg_ch_update_op;
extern const update_op_api_t rcsp_update_op;

#define UPDATE_SEAGNMENT_EN		1

enum {
    UPDATE_LOADER_OK  = 1,
    UPDATE_LOADER_ERR,
};

//update result code bitmap
#define UPDATE_RESULT_FLAG_BITMAP 		BIT(7)

//update result code;
enum {
    UPDATE_RESULT_ERR_NONE = 0,
    UPDATE_RESULT_FILE_SIZE_ERR = 0x1, 	//wrong file size
    UPDATE_RESULT_LOADER_SIZE_ERR = 0x2, //Loader size error
    UPDATE_RESULT_LOADER_VERIFY_ERR,    //update loader verification failed
    UPDATE_RESULT_REMOTE_FILE_HEAD_ERR, //Error reading upgrade file header

    UPDATE_RESULT_LOCAL_FILE_HEAD_ERR = 0x5, //Error reading flash file header
    UPDATE_RESULT_NOT_FIND_TARGET_FILE_ERR, //Target file not found
    UPDATE_RESULT_FILE_OPERATION_ERR,       //File operation failed
    UPDATE_RESULT_FLASH_DATA_VERIFY_ERR,    //Flash data verification failed

    UPDATE_RESULT_UBOOT_NOT_MATCH = 0x09,  //Uboot does not match
    UPDATE_RESULT_PRODUCT_INFO_NOT_MATCH = 0x0a, //Chip model mismatch
    UPDATE_RESULT_EX_DSP_UPDATE_ERR,		//External ic upgrade error;
    UPDATE_RESULT_CFG_UPDATE_ERR,			//Configuration upgrade error

    UPDATE_RESULT_FLASH_ERASE_ERR = 0x0d,	//Flash erase failed (may be write protected)
    UPDATE_RESULT_REMOTE_FILE_NOT_MATCH,    //Upgrade files do not match
    UPDATE_RESULT_ANC_CFG_UPDATE_ERR,           //Anc configuration upgrade error
    UPDATE_RESULT_ANC_COEF_UPDATE_ERR,          //Anc configuration upgrade error
    UPDATE_RESULT_OTA_TWS_NO_RSP,           //No reply to ear synchronization upgrade transmission data
    UPDATE_RESULT_RESOURCE_LIMIT,			//Insufficient resources
    UPDATE_RESULT_OTA_TWS_START_ERR,        //Ear startup upgrade failed
    UPDATE_RESULT_OTA_TWS_CRC_ERROR,            //Ear verification failed
    UPDATE_RESULT_OTA_APP_EXIT,             //The app force quits during the upgrade process
    UPDATE_RESULT_TWS_NO_CONNECT,           //The opposite ear is not connected
};

#include "system/task.h"
typedef struct _update_type_info_t {
    int type;
    u8  task_en;
    void (*cb)(void *priv, int type, u8 cmd);
    void *cb_priv;
    update_op_api_t *p_op_api;
    void (*common_state_cbk)(int type, u32 status, u32 code);
    OS_SEM update_sem;
} update_type_info_t;

typedef struct _update_mode_info_t {
    s32 type;
    void (*state_cbk)(int type, u32 status, void *priv);
    const update_op_api_t *p_op_api;
    u8 task_en;
} update_mode_info_t;

typedef struct _succ_report_t {
    u32 loader_saddr;
    u32 priv_param;
    u32(*update_param_write_hdl)(u32 priv, u8 *buf, u16 len);
} succ_report_t;

#define UPDATE_DEV_NULL			0
#define UPDATE_BT_LMP_EN		BIT(0)
#define UPDATE_STORAGE_DEV_EN	BIT(1)
#define UPDATE_UART_EN			BIT(2)
#define UPDATE_APP_EN	     	BIT(3)   //Including app upgrade and other upgrade methods, such as serial port upgrade (non-test box method)
#define UPDATE_BLE_TEST_EN		BIT(4)

void bt_lmp_update_loader_download_init(void);
void ble_test_update_loader_download_init(void);
void storage_update_loader_download_init(
    int  type,
    char *update_path,
    void (*cb)(void *priv, int type, u8 cmd),
    void *cb_priv,
    u8 task_en
);

typedef struct _user_chip_update_t {
    u8 *file_name;
    int (*update_init)(void *priv, update_op_api_t *file_ops);
    int (*update_get_len)(void);
    int (*update_loop)(void *priv);
} user_chip_update_t;

typedef struct _user_chip_info_t {
    union {
        struct {
            u32 file_addr;
        };
        struct {
            u32 addr;
        };
    };
    u32 len;
    u16 crc;
    u32 dev_addr;
} user_chip_update_info_t;

typedef struct _update_size_t {
    u8 type;
} update_type_t;

enum UPDATE_SIZE_TYPE {
    UPDATE_LEN_TYPE_CONTENT = 0,
    UPDATE_LEN_TYPE_LOADER,
    UPDATE_LEN_TYPE_EX_IC,
};

void register_user_chip_update_handle(const user_chip_update_t *user_update_ins);
void rcsp_update_loader_download_init(int update_type, void (*result_cbk)(void *priv, u8 type, u8 cmd));

void app_update_loader_downloader_init(
    int update_type,
    void (*result_cbk)(void *priv, u8 type, u8 cmd),
    void *cbk_priv,
    update_op_api_t *p_op_api);
void update_tws_api_register(const update_op_tws_api_t *op);

int app_active_update_task_init(update_mode_info_t *info);
int update_file_verify(u32 ufw_addr, u16(*ufw_read)(void *buf, u32 addr, u32 len));

enum {
    CONFIG_UPDATE_FEATRUES_CONTENT_COMPARE_EN = 0,
};

#endif /*Update loader download h*/

