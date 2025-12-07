
#include "app_config.h"
#include "system/includes.h"
#include "update_loader_download.h"

#ifdef CONFIG_256K_FLASH
const int config_update_mode = UPDATE_UART_EN;
#else
#ifdef CONFIG_SOUNDBOX_FLASH_256K
const int config_update_mode = UPDATE_UART_EN;
#else
#ifdef  CONFIG_AC608N
const int config_update_mode = UPDATE_STORAGE_DEV_EN | UPDATE_UART_EN;
#else
#ifdef   CONFIG_BOARD_AC6083A
const int config_update_mode = UPDATE_STORAGE_DEV_EN | UPDATE_UART_EN;
#else
const int config_update_mode = UPDATE_BT_LMP_EN | UPDATE_STORAGE_DEV_EN | UPDATE_UART_EN | UPDATE_APP_EN;
#endif
#endif
#endif
#endif

//Whether to adopt double backup upgrade scheme: 0 single backup; 1 double backup
#if CONFIG_DOUBLE_BANK_ENABLE
const int support_dual_bank_update_en = 1;
#else
const int support_dual_bank_update_en = 0;
#endif

//Whether to support external flash upgrade, you need to open tcfg nor fs enable in board.h
const int support_norflash_update_en  = 0;

//Support reading ufw file from external flash to enable upgrade
const int support_norflash_ufw_update_en = 0;

#if OTA_TWS_SAME_TIME_NEW       //Use the new sync upgrade process
const int support_ota_tws_same_time_new =  1;
#else
const int support_ota_tws_same_time_new =  0;
#endif

/* u32 config_update_features = BIT(CONFIG_UPDATE_FEATRUES_CONTENT_COMPARE_EN); */

//Whether to support retaining vm data after upgrade
#if (((defined CONFIG_CPU_BR25) || (defined CONFIG_CPU_BR23)) && SMART_BOX_EN)
const int support_vm_data_keep = 1;
#else
const int support_vm_data_keep = 0;
#endif

const char log_tag_const_v_UPDATE AT(.LOG_TAG_CONST) = LIB_DEBUG &  FALSE;
const char log_tag_const_i_UPDATE AT(.LOG_TAG_CONST) = LIB_DEBUG &  TRUE;
const char log_tag_const_d_UPDATE AT(.LOG_TAG_CONST) = LIB_DEBUG &  FALSE;
const char log_tag_const_w_UPDATE AT(.LOG_TAG_CONST) = LIB_DEBUG &  TRUE;
const char log_tag_const_e_UPDATE AT(.LOG_TAG_CONST) = LIB_DEBUG &  TRUE;
