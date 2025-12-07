/*********************************************************************************************
    *Filename: btstack_config.c

    *Description: Optimized Code & RAM (compilation optimization configuration)

    *Author: Bingquan

    *Email: caibingquan@zh-jieli.com

    *Last modified : 2019-03-16 11:49

    *Copyright:(c)JIELI 2011-2019 @ , All Rights Reserved.
*********************************************************************************************/
#include "app_config.h"
#include "system/includes.h"
#include "btcontroller_config.h"
#include "bt_common.h"

/**
 * @brief Bluetooth Stack Module
 */

#ifdef CONFIG_SOUNDBOX_FLASH_256K
const int CONFIG_BTSTACK_BIG_FLASH_ENABLE     = 0;
#else
const int CONFIG_BTSTACK_BIG_FLASH_ENABLE     = 1;
#endif


#if TCFG_BT_SUPPORT_AAC
const int CONFIG_BTSTACK_SUPPORT_AAC    = 1;
#else
const int CONFIG_BTSTACK_SUPPORT_AAC    = 0;
#endif

//Whether the protocol stack automatically exits sniff after receiving the command
const int config_btstask_auto_exit_sniff = 1;



#if SMART_BOX_EN
const int config_rcsp_stack_enable = 1;
#else
const int config_rcsp_stack_enable = 0;
#endif

#if TRANS_MULTI_BLE_EN
//le configuration, which can optimize code and RAM
const int config_le_hci_connection_num = 2;//Number of simultaneous connections supported
const int config_le_sm_support_enable = 0; //Whether to support encrypted pairing
const int config_le_gatt_server_num = 1;   //Number of supported server roles
const int config_le_gatt_client_num = 1;   //Number of supported client roles

#else

//le configuration, which can optimize code and RAM
const int config_le_hci_connection_num = 1;//Number of simultaneous connections supported
const int config_le_sm_support_enable = 0; //Whether to support encrypted pairing
const int config_le_gatt_server_num = 1;   //Number of supported server roles
const int config_le_gatt_client_num = 1;   //Number of supported client roles
#endif


#if TCFG_USER_TWS_ENABLE
const int config_btstask_use_malloc =  0;
#else
const int config_btstask_use_malloc =  0;
#endif

