

#ifndef _3TH_PROTOCOL_COMMON_H
#define _3TH_PROTOCOL_COMMON_H

#include <string.h>
#include <stdint.h>
#include "typedef.h"
#include "tone_player.h"
#include "audio_base.h"
#include "system/event.h"

#ifndef TONE_RES_ROOT_PATH
#if TCFG_NOR_FS && (TCFG_VIRFAT_FLASH_ENABLE == 0)
#define NOR_FLASH_RES_ROOT_PATH	 "storage/res_nor/C/"
#define TONE_RES_ROOT_PATH		 NOR_FLASH_RES_ROOT_PATH    //Built-in flash prompt root path
#else
#define TONE_RES_ROOT_PATH		 SDFILE_RES_ROOT_PATH   	//Built-in flash prompt root path
#endif//Tcfg nor fs
#endif

#define APP_PROTOCOL_TWS_SYNC_ID        0xFFFF321A
#define APP_PROTOCOL_TWS_SEND_ID        0xFFFF321B

enum {
    APP_PROTOCOL_TONE_CONNECTED_ALL_FINISH = 0,//All connections completed [Connected, you can press the AI ​​button to talk to me] ok
    APP_PROTOCOL_TONE_PROTOCOL_CONNECTED,//APP is connected, classic Bluetooth is not connected [Please complete Bluetooth pairing on your phone] con
    APP_PROTOCOL_TONE_CONNECTED_NEED_OPEN_APP,//Classic Bluetooth is connected, but the app is not connected [Already paired, please open the app to connect] btcon
    APP_PROTOCOL_TONE_DISCONNECTED,//Classic Bluetooth has been disconnected [Bluetooth has been disconnected, please complete Bluetooth pairing on your phone] dis
    APP_PROTOCOL_TONE_DISCONNECTED_ALL,//Classic Bluetooth and [Bluetooth is not connected, please use your mobile phone’s Bluetooth to connect to me] alldis
    APP_RROTOCOL_TONE_OPEN_APP,//Classic Bluetooth is connected, but the APP is not connected [Please open the APP] app
    APP_RROTOCOL_TONE_SPEECH_APP_START,//Launch voice assistant on mobile app
    APP_RROTOCOL_TONE_SPEECH_KEY_START,//Press button to activate voice assistant
    APP_RROTOCOL_TONE_MAX,//Maximum number of beeps
};

//The message sent to the opposite ear is in the format: opcode len data
enum {
    APP_PROTOCOL_TWS_FOR_LIB = 0,

    GMA_TWS_CMD_SYNC_LIC,
    DMA_TWS_CMD_SYNC_LIC,
    DMA_TWS_LIB_INFO_SYNC,
    DMA_TWS_ALL_INFO_SYNC,
    DMA_TWS_OTA_CMD_SYNC,
    DMA_TWS_OTA_INFO_SYNC,
    DMA_TWS_TONE_INFO_SYNC,
    DMA_TWS_SLAVE_SEND_RSSI,
    DMA_TWS_CMD_SYNC_DMA_CONN_STATE,
};

//The command for ear-to-ear synchronization, the format is cmd value
enum {
    APP_PROTOCOL_SYNC_TONE = 0,
    APP_PROTOCOL_SYNC_DMA_TONE,
};

//Events sent to system event handling
enum {
    AI_EVENT_SPEECH_START = 0,
    AI_EVENT_SPEECH_STOP,
    AI_EVENT_APP_CONNECT,
    AI_EVENT_APP_DISCONNECT,
};

struct app_protocol_private_handle_t {
    void (*tws_rx_from_siblling)(u16 opcode, u8 *data, u16 len); //Processing interface for receiving ear data
    void (*tws_sync_func)(int cmd, int value); //Interface for ear-to-ear synchronization execution
    int (*sys_event_handler)(struct sys_event *event); //System events
};

//Tone registration and playback
void app_protocol_tone_register(const char **tone_table);
const char *app_protocol_get_tone(int index);
void app_protocol_tone_play(int index, int tws_sync);
void app_speech_tone_play_end_callback(void *priv, int flag); //Callback function when the prompt tone is finished playing


extern int ai_mic_is_busy(void); //Mic is being used
extern int ai_mic_rec_start(void); //Start the mic and encoding modules
extern int ai_mic_rec_close(void); //Stop mic and encoding modules
extern bool bt_is_sniff_close(void);

//Speech recognition interface
int mic_rec_pram_init(/* const char **name,  */u32 enc_type, u8 opus_type, u16(*speech_send)(u8 *buf, u16 len), u16 frame_num, u16 cbuf_size);
int __app_protocol_speech_start(void);
void __app_protocol_speech_stop(void);
int app_protocol_start_speech_by_app(u8 tone_en); //App starts
int app_protocol_stop_speech_by_app(); //App stopped
int app_protocol_start_speech_by_key(struct sys_event *event); //Button start
int app_protocol_stop_speech_by_key(void); //Key to stop


//Protocol to obtain and set some device information interfaces
int app_protocol_set_volume(u8 vol);
u8 app_protocal_get_bat_by_type(u8 type);
u32 read_cfg_file(void *buf, u16 len, char *path);
const u8 *app_protocal_get_license_ptr(void); //Get the head pointer of the triplet information
int app_protocol_license2flash(const u8 *data, u16 len); //Save triplet information into flash

//Event handling function pointer list registration and interface
void app_protocol_handle_register(struct app_protocol_private_handle_t *hd);
struct app_protocol_private_handle_t *app_protocol_get_handle();
void app_protocol_tws_sync_private_deal(int cmd, int value); //Private protocol handler function for ear synchronization events
void app_protocol_tws_rx_data_private_deal(u16 opcode, u8 *data, u16 len); //Private protocol handles data functions from the opposite ear
int app_protocol_sys_event_private_deal(struct sys_event *event); //Private protocol processing system event function

void app_protocol_post_bt_event(u8 event, void *priv); //Sent to system event processing
int app_protocol_post_app_core_callback(int callback, void *priv); //Put it into the app core for processing
int app_protocol_tws_send_to_sibling(u16 opcode, u8 *data, u16 len); //Send command data to the opposite ear
int app_protocol_tws_sync_send(int cmd, int value); //Execute commands synchronously to the ears

int app_protocol_key_event_handler(struct sys_event *event); //Key event handler function
int app_protocol_sys_event_handler(struct sys_event *event); //System event handler function

#endif

