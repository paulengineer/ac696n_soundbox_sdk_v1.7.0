

#ifndef _3TH_PROTOCOL_API_H
#define _3TH_PROTOCOL_API_H

#include<string.h>
#include <stdint.h>
#include "typedef.h"
#include "os/os_api.h"
#include "third_party/app_protocol_event.h"
#include "app_protocol_common.h"

#define APP_PROTOCOL_TASK_NAME    "app_proto"

//These macros are defined only for compilation and optimization of code size. Choose which one you need, the flash is big enough and you can open them all.
//Do not repeat definitions in board-level header files.
#define APP_PROTOCOL_DEMO_CODE      0
#define APP_PROTOCOL_GMA_CODE       0
#define APP_PROTOCOL_AMA_CODE       0
#define APP_PROTOCOL_DMA_CODE       1
#define APP_PROTOCOL_TME_CODE       0
#define APP_PROTOCOL_MMA_CODE       0

#define APP_PROTOCOL_SPEECH_EN      1 //Voice assistant function, if this function is not available, turn it off
#define APP_PROTOCOL_READ_CFG_EN    1 //Read configuration information from custom.dat. If this function does not exist, turn it off.

#define DEMO_HANDLER_ID   0x300     /*As an example of use, it can also be used as the ID of the agreement that the customer adds himself.*/
#define GMA_HANDLER_ID    0x400     /*Alibaba Tmall protocol interface id*/
#define MMA_HANDLER_ID    0x500     /*Xiaomi mma protocol interface id*/
#define DMA_HANDLER_ID    0x600     /*Baidu dma protocol interface id*/
#define TME_HANDLER_ID    0x700     /*Tencent Kugou tme protocol interface id*/
#define AMA_HANDLER_ID    0x800     /*Amazon ama protocol interface id*/

//app os task message
enum {
    //Q_USER          =0x400000
    APP_PROTOCOL_RX_DATA_EVENT = (Q_USER + 100),
    APP_PROTOCOL_TX_DATA_EVENT,
    APP_PROTOCOL_TASK_EXIT,
};

//Parameter configuration class interface (in the common area of the file outside the library)
//Configure the parameter interface before init
void app_protocol_set_product_id(u32 handler_id, u32 pid);
void app_protocol_set_vendor_id(u32 handler_id, u32 vid);
void app_protocol_set_local_version(u32 handler_id, u32 version);
void app_protocol_set_info_group(u32 handler_id, void *addr);   //Such as configuring the triplet
void app_protocol_tws_role_check_register(u8(*handler)(void)); /*Register the function interface to obtain tws status*/
void app_protocol_set_tws_sibling_mac(u8 *mac);


//public class function interface
/*This interface mainly creates a thread and registers some public interfaces required by the protocol, such as resume, message_handler and other functions. After establishing the thread, initialize*/
void app_protocol_init(int handler_id);
/*The main thing is to delete the thread operation, and then release the resources of the app protocol stack after deletion.*/
void app_protocol_exit(int handler_id);
/*Start speech recognition function*/
int app_protocol_start_speech_cmd();
/*Manually stop the speech recognition function*/
int app_protocol_stop_speech_cmd();
void app_protocol_update_battery(u8 main, u8 left, u8 right, u8 box);
void app_protocol_ble_adv_switch(int sw);
void app_protocol_ibeacon_switch(int sw);
void app_protocol_disconnect(void *addr);
void app_protocol_get_tws_data_for_lib(u8 *data, u32 len);
/*Send the corresponding encoded data of mic*/
int app_protocol_send_voice_data(uint8_t *voice_buf, uint16_t voice_len);
/*Get the link connection completion status*/
int app_protocol_check_connect_success();
bool is_tws_master_role();

u32 app_protocol_get_cur_handle_id();

int app_protocol_get_version_by_id(int id);

int app_protocol_reply_frame_check_result(int result);
void app_protocal_update_tws_state_to_lib(int state);

#endif
