

#ifndef _3TH_PROTOCOL_EVENT_H
#define _3TH_PROTOCOL_EVENT_H

//This file only defines the messages and status of the third-party app protocol that are needed both inside and outside the library.
#include<string.h>
#include <stdint.h>
#include "typedef.h"

#define DEMO_HANDLER_ID   0x300     /*As an example of use, it can also be used as the ID of the agreement that the customer adds himself.*/
#define GMA_HANDLER_ID    0x400     /*Alibaba Tmall protocol interface id*/
#define MMA_HANDLER_ID    0x500     /*Xiaomi mma protocol interface id*/
#define DMA_HANDLER_ID    0x600     /*Baidu dma protocol interface id*/
#define TME_HANDLER_ID    0x700     /*Tencent Kugou tme protocol interface id*/
#define AMA_HANDLER_ID    0x800     /*Amazon’s AMA protocol interface ID*/
//app protocol public messages
enum {
    APP_PROTOCOL_COMMON_NOTICE      = 0,
    APP_PROTOCOL_CONNECTING,       /*Reserved, not used yet*/
    APP_PROTOCOL_CONNECTED_BLE,    /*App connects successfully through ble status update*/
    APP_PROTOCOL_CONNECTED_SPP,    /*App successfully connected via spp status update*/
    APP_PROTOCOL_DISCONNECT,       /*App disconnection status update*/
    APP_PROTOCOL_AUTH_PASS,        /*Connection authentication via identity update*/
    APP_PROTOCOL_SPEECH_ENCODER_TYPE,
    APP_PROTOCOL_SPEECH_START,     /*Voice recognition function activation status*/
    APP_PROTOCOL_SPEECH_STOP,      /*Voice recognition function stopped state*/
    APP_PROTOCOL_SET_VOLUME,       /*App configuration volume*/
    APP_PROTOCOL_GET_VOLUME,       /*App reads volume*/
    APP_PROTOCOL_GET_AUX_STATUS,   /*Reserved, not used yet*/
    APP_PROTOCOL_LIB_TWS_DATA_SYNC,  /*Need to update the tws data to the other end*/
    APP_PROTOCOL_COMMON_NOTICE_END  = 0x14F,
};
//Ota news
enum {
    APP_PROTOCOL_OTA_COMMON_NOTICE  = APP_PROTOCOL_COMMON_NOTICE_END + 1,
    APP_PROTOCOL_OTA_CHECK,
    APP_PROTOCOL_OTA_GET_APP_VERSION,
    APP_PROTOCOL_OTA_CHECK_CRC,
    APP_PROTOCOL_OTA_BEGIN,
    APP_PROTOCOL_OTA_TRANS_DATA,
    APP_PROTOCOL_OTA_PERCENT,
    APP_PROTOCOL_OTA_END,
    APP_PROTOCOL_OTA_SUCCESS,
    APP_PROTOCOL_OTA_FAIL,
    APP_PROTOCOL_OTA_CANCLE,
    APP_PROTOCOL_OTA_REBOOT,
    APP_PROTOCOL_OTA_COMMON_NOTICE_END      = 0x1FF,
};
//Gma private message
enum {
    APP_PROTOCOL_GMA_NOTICE_BEGIN           = GMA_HANDLER_ID,
    APP_PROTOCOL_GMA_FMTX_SETFRE,       /*The prototype supports fm function app configuration fm parameters*/
    APP_PROTOCOL_GMA_FMTX_GETFRE,       /*App gets the current fm configuration parameters*/
    APP_PROTOCOL_GMA_NOTICE_END             = GMA_HANDLER_ID + 0xFF,
};
//Mma private message
enum {
    APP_PROTOCOL_MMA_NOTICE                 = MMA_HANDLER_ID,
    APP_PROTOCOL_MMA_SAVE_INFO,           //The library does not directly access the vm interface, and some information is saved externally.
    APP_PROTOCOL_MMA_READ_INFO,
    APP_PROTOCOL_MMA_SAVE_ADV_COUNTER,
    APP_PROTOCOL_MMA_READ_ADV_COUNTER,
    APP_PROTOCOL_MMA_NOTICE_END             = MMA_HANDLER_ID + 0xFF,
};

//Dma private message
enum {
    APP_PROTOCOL_DMA_NOTICE                 = DMA_HANDLER_ID,
    APP_PROTOCOL_DMA_SAVE_RAND,          //The library does not directly access the vm interface, and some information is saved externally.
    APP_PROTOCOL_DMA_READ_RAND,
    APP_PROTOCOL_DMA_TWS_SNED_RAND,
    APP_PROTOCOL_DMA_TTS_TYPE,
    APP_PROTOCOL_DMA_SAVE_OTA_INFO,          //The library does not directly access the vm interface, and some information is saved externally.
    APP_PROTOCOL_DMA_READ_OTA_INFO,
    APP_PROTOCOL_DMA_NOTICE_END             = DMA_HANDLER_ID + 0xFF,
};
//App protocol obtains the type of battery power
#define APP_PROTOCOL_BAT_T_CHARGE_FLAG   0
#define APP_PROTOCOL_BAT_T_MAIN          1
#define APP_PROTOCOL_BAT_T_BOX           2
#define APP_PROTOCOL_BAT_T_TWS_LEFT      3
#define APP_PROTOCOL_BAT_T_TWS_RIGHT     4
#define APP_PROTOCOL_BAT_T_TWS_SIBLING   5
#define APP_PROTOCOL_BAT_T_LOW_POWER     6
#define APP_PROTOCOL_BAT_T_MAX           8

typedef struct _ota_frame_info_t {
    u16 max_pkt_len;
    u16 frame_crc;
    u32 frame_size;
} ota_frame_info;

//*****//
typedef enum {
    USER_NOTIFY_STATE_CONNECTED = 0,         /**< Establish a connection between the mobile APP and the device */
    USER_NOTIFY_STATE_DISCONNECTED,          /**< The connection between the mobile APP and the device is disconnected */
    USER_NOTIFY_STATE_MOBILE_CONNECTED,      /**< Establish a BT connection between the mobile phone and the device (A2DP, HFP, AVRCP) */
    USER_NOTIFY_STATE_MOBILE_DISCONNECTED,   /**< The BT connection (A2DP, HFP, AVRCP) between the mobile phone and the device is disconnected */
    USER_NOTIFY_STATE_SEND_PREPARE_DONE,     /**< The device enters a state where it can send data to the mobile phone */
    USER_NOTIFY_STATE_TWS_CONNECT,           /**< TWS devices are connected successfully at both ends */
    USER_NOTIFY_STATE_TWS_DISCONNECT,        /**< TWS devices are disconnected at both ends */
    USER_NOTIFY_STATE_BOX_OPEN,              /**< The box compartment is opened */
    USER_NOTIFY_STATE_BOX_CLOSE,             /**< Box warehouse closed */
    USER_NOTIFY_STATE_ROLE_SWITCH_START,     /**< TWS devices begin to enter the master-slave switching process */
    USER_NOTIFY_STATE_ROLE_SWITCH_FINISH,    /**< TWS device master-slave switching completed */
    USER_NOTIFY_STATE_ROLE_SWITCH_REQUEST,   /**< TWS device initiates master-slave switching request to APP */
    USER_NOTIFY_STATE_DOUBLE_CLICK,          /**<Double-click the button on the device */
    USER_NOTIFY_STATE_KEYWORD_DETECTED,      /**< Device voice wake-up */
    USER_NOTIFY_STATE_BATTERY_LEVEL_UPDATE,  /**< Notify headset battery update */
    USER_NOTIFY_STATE_ONE_CLICK,             /**< Jerry customization, device click button */
    USER_NOTIFY_STATE_STOP_OTA,             /**<Jerry customizes and actively stops OTA */
} USER_NOTIFY_STATE;
#endif
