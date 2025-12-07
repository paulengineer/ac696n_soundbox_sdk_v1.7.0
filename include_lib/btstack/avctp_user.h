#ifndef __AVCTP_USER_H__
#define __AVCTP_USER_H__


#include "typedef.h"
#include "btstack_typedef.h"



///***Note: The enumeration of this file is closely related to library compilation, and is mainly provided for users to call. Users cannot add values ​​in between themselves. */
////----user (command) codes----////
typedef enum {
    /*
    Use user_send_cmd_prepare(USER_CMD_TYPE cmd,u16 param_len,u8 *param) to send commands
    //Returning 0 means the number of supported parameters is correct, returning 1 means not supporting it, and 2 means the parameters are wrong.
    Three parameters are required. For command parameters without parameter description, pass 0 for param_len and NULL for param.
    Example A. USER_CTRL_HFP_CALL_SET_VOLUME command requires 1 parameter:
    u8 vol = 8;
    user_send_cmd_prepare(USER_CTRL_HFP_CALL_SET_VOLUME,1, &vol);

    Example B. USER_CTRL_DIAL_NUMBER parameters must be stored in an array first. param_len is the length of the number. param can pass the parameter array pointer.
    user_val->income_phone_num has saved the number
    user_send_cmd_prepare(USER_CTRL_DIAL_NUMBER,user_val->phone_num_len,user_val->income_phone_num);

    */

    //link operation section
    //Backconnect uses the address of the VM. Generally, this interface is not used for key operations.
    USER_CTRL_START_CONNECTION,
    //Connect by address. If you know the address and want to connect, use this interface.
    USER_CTRL_START_CONNEC_VIA_ADDR,
    //Manually connect back by specifying the address, which is the address of the last disconnected device
    USER_CTRL_START_CONNEC_VIA_ADDR_MANUALLY,
    //Use the address to connect to spp. If you know the address and want to connect, use this interface.
    USER_CTRL_START_CONNEC_SPP_VIA_ADDR,

    //Disconnect, disconnect all current Bluetooth connections
    USER_CTRL_DISCONNECTION_HCI,

    //Unlink
    USER_CTRL_CONNECTION_CANCEL,

    //Read the remote name
    USER_CTRL_READ_REMOTE_NAME,
    //Connect or disconnect sco or esco. Selecting this command will automatically determine whether to disconnect or connect sco.
    USER_CTRL_PAUSE_MUSIC,
    //Connect or disconnect sco or esco. Selecting this command will automatically determine whether to disconnect or connect sco.
    USER_CTRL_SCO_LINK,
    //Connect sco or esco
    USER_CTRL_CONN_SCO,
    //Disconnect sco or esco
    USER_CTRL_DISCONN_SCO,
    //Disconnect sdp. This interface is not used for general key operations.
    USER_CTRL_DISCONN_SDP_MASTER,

    //Turn off Bluetooth to discover
    USER_CTRL_WRITE_SCAN_DISABLE,
    //Turn on Bluetooth to discover
    USER_CTRL_WRITE_SCAN_ENABLE,
//   USER_CTRL_WRITE_SCAN_ENABLE_KEY ,
    //Turn off Bluetooth to connect
    USER_CTRL_WRITE_CONN_DISABLE,
    //Turn on Bluetooth to connect
    USER_CTRL_WRITE_CONN_ENABLE,
    //  USER_CTRL_WRITE_CONN_ENABLE_KEY ,
    //To control Bluetooth search, you need to search for accessory devices to do the function. The continuous explanation is supplementing and improving the function.
    USER_CTRL_SEARCH_DEVICE,
    //Cancel search
    USER_CTRL_INQUIRY_CANCEL,
    //Unpair
    USER_CTRL_PAGE_CANCEL,
    ///Enter sniff mode. This interface is not used for general key operations.
    USER_CTRL_SNIFF_IN,
    USER_CTRL_SNIFF_EXIT,
    USER_CTRL_ALL_SNIFF_EXIT,

    //hfp link part
    //Control the volume of the phone call. Note that the progress bar of some mobile phones may change but the volume does not change. You need to set the prototype DAC volume for synchronization.
    /*Operations related to phone volume operations ultimately execute the callback function call_vol_change*/
    USER_CTRL_HFP_CMD_BEGIN,
    USER_CTRL_HFP_CALL_VOLUME_UP,       /*Increase the volume by 1, and the phone can display it simultaneously*/
    USER_CTRL_HFP_CALL_VOLUME_DOWN,      /*Decrease the volume by 1, and the phone can display it simultaneously*/
    USER_CTRL_HFP_CALL_SET_VOLUME,   /*Set a fixed value, the mobile phone can display it synchronously, and you need to transmit a volume value*/
    USER_CTRL_HFP_CALL_GET_VOLUME,  /*Get the volume, returned from call vol change by default*/

    //Incoming call answer call
    USER_CTRL_HFP_CALL_ANSWER,
    //hang up the phone
    USER_CTRL_HFP_CALL_HANGUP,
    //Call back last outgoing call
    USER_CTRL_HFP_CALL_LAST_NO,
    //Get current call phone number
    USER_CTRL_HFP_CALL_CURRENT,
    //Follow the prompts to input controls during a call
    /*Example
    char num = '1';
    user_send_cmd_prepare(USER_CTRL_HFP_DTMF_TONES,1,(u8 *)&num);
    */
    //Select DTMF tones as the signal when sending a call. There is a parameter. The parameter supports {0-9, *, #, A, B, C, D}.
    USER_CTRL_HFP_DTMF_TONES,
    //Dial by phone number
    /*The *USER_CTRL_DIAL_NUMBER command has parameters. The parameters must be saved in an array first.
    param_len is the length of the number, param can pass the parameter array pointer*/
    USER_CTRL_DIAL_NUMBER,
    //Send power /**Only useful when connected to HFP*/
    USER_CTRL_SEND_BATTERY,
    //*Control Siri status*//*You can register a callback function to get the return value*/
    USER_CTRL_HFP_GET_SIRI_STATUS,
    //*turn on siri*/
    USER_CTRL_HFP_GET_SIRI_OPEN,
    //*Close Siri. Generally, it seems to close automatically after speaking. If you want to terminate it early, you can call it*/
    USER_CTRL_HFP_GET_SIRI_CLOSE,
    /*Obtaining the date and time of a mobile phone is possible with Apple, but not with Android phones.*/
    USER_CTRL_HFP_GET_PHONE_DATE_TIME,
    USER_CTRL_HFP_CMD_SEND_BIA,
    /*Get commands from mobile phone manufacturers */
    USER_CTRL_HFP_CMD_GET_MANUFACTURER,
    /*Update current battery level to mobile phone*/
    USER_CTRL_HFP_CMD_UPDATE_BATTARY,
    //Three-way call operation
    //reply
    USER_CTRL_HFP_THREE_WAY_ANSWER1,     //Hang up and listen to another one (either not answering or on hold)
    USER_CTRL_HFP_THREE_WAY_ANSWER2,     //Keep the current call to answer, or use it to switch between two calls
    USER_CTRL_HFP_THREE_WAY_ANSWER1X,
    USER_CTRL_HFP_THREE_WAY_ANSWER2X,
    USER_CTRL_HFP_THREE_WAY_ANSWER3,
    //refuse to listen
    USER_CTRL_HFP_THREE_WAY_REJECT,           //Reject background calls
    USER_CTRL_HFP_DISCONNECT,                   //Disconnect hfp
    USER_CTRL_HFP_CMD_END,

    //music control section
    USER_CTRL_AVCTP_CMD_BEGIN,
    //music playback
    USER_CTRL_AVCTP_OPID_PLAY,
    //Music paused
    USER_CTRL_AVCTP_OPID_PAUSE,
    //music stops
    USER_CTRL_AVCTP_OPID_STOP,
    //Music next
    USER_CTRL_AVCTP_OPID_NEXT,
    //Previous music
    USER_CTRL_AVCTP_OPID_PREV,
    //music fast forward
    USER_CTRL_AVCTP_OPID_FORWARD,
    //music rewind
    USER_CTRL_AVCTP_OPID_REWIND,
    //music loop mode
    USER_CTRL_AVCTP_OPID_REPEAT_MODE,
    USER_CTRL_AVCTP_OPID_SHUFFLE_MODE,
    //Get the total time and current time of playing a song
    USER_CTRL_AVCTP_OPID_GET_PLAY_TIME,

    //Synchronized volume interface
    USER_CTRL_AVCTP_OPID_SEND_VOL,
//    //Avctp is disconnected, which is the music control link and is generally not used.
    USER_CTRL_AVCTP_DISCONNECT,
//    //Avctp connection is a music control link and is generally not used.
    USER_CTRL_AVCTP_CONN,

    USER_CTRL_AVCTP_CMD_END,

    //Advanced audio section
    USER_CTRL_A2DP_CMD_BEGIN,
    //If there are judgment conditions, connect the advanced audio during the reconnection process to prevent the mobile phone from automatically initiating the connection. Generally, this interface is not used for key operations.
    USER_CTRL_AUTO_CONN_A2DP,
    //Connect Advanced Audio and return the address of the last disconnected device
    USER_CTRL_CONN_A2DP,
    //Disconnect Advanced Audio. Only the Advanced Audio link is disconnected. If there is a call, it will be retained.
    USER_CTRL_DISCONN_A2DP,
    //maybe BQB test will use
    USER_CTRL_A2DP_CMD_START					,
    USER_CTRL_A2DP_CMD_CLOSE				,
    USER_CTRL_A2DP_CMD_SUSPEND					,
    USER_CTRL_A2DP_CMD_GET_CONFIGURATION		,
    USER_CTRL_A2DP_CMD_ABORT					,
    USER_CTRL_A2DP_CMD_END,
    //Bluetooth off
    USER_CTRL_POWER_OFF,
    //Bluetooth on
    USER_CTRL_POWER_ON,
    ///*hid operation definition*/
    USER_CTRL_HID_CMD_BEGIN,
    //Button connection
    USER_CTRL_HID_CONN,
//    //Only one button is sent, used by Android phones
    USER_CTRL_HID_ANDROID,
    //Only one button is sent, applicable to Apple and some Android phones
    USER_CTRL_HID_IOS,
//    //Send two photo buttons
    USER_CTRL_HID_BOTH,
    //Hid disconnected
    USER_CTRL_HID_DISCONNECT,
    //Home Key,apply to IOS and Android
    USER_CTRL_HID_HOME				,
    //Return Key,only support Android
    USER_CTRL_HID_RETURN			,
    //LeftArrow Key
    USER_CTRL_HID_LEFTARROW			,
    //RightArrow Key
    USER_CTRL_HID_RIGHTARROW		,
    //Volume Up
    USER_CTRL_HID_VOL_UP			,
    //Volume Down
    USER_CTRL_HID_VOL_DOWN			,

    USER_CTRL_HID_SEND_DATA			,

    USER_CTRL_HID_CMD_END,

    /*Box operation command*/
    USER_CTRL_TWS_CMD_BEGIN,
    USER_CTRL_SYNC_TRAIN,
    USER_CTRL_SYNC_TRAIN_SCAN,
    USER_CTRL_MONITOR,
    USER_CTRL_TWS_CONNEC_VIA_ADDR,
    USER_CTRL_TWS_COTROL_CDM,
    //Clear box connection information
    USER_CTRL_TWS_CLEAR_INFO,
    //Disconnect the pair box
    USER_CTRL_TWS_DISCONNECTION_HCI,
    //Initiate pair box connection
    USER_CTRL_TWS_START_CONNECTION,
    USER_CTRL_TWS_SYNC_CDM,
    USER_CTRL_TWS_SYNC_SBC_CDM,
    USER_CTRL_TWS_RESTART_SBC_CDM,
    USER_CTRL_SYNC_TRAIN_CANCEL,
    USER_CTRL_SYNC_TRAIN_SCAN_CANCEL,
    USER_CTRL_TWS_SYNC_CDM_FUN,
    USER_CTRL_TWS_LINEIN_START,
    USER_CTRL_TWS_LINEIN_CLOSE,
    USER_CTRL_TWS_CMD_END,

    ///Bluetooth serial port sends command
    USER_CTRL_SPP_CMD_BEGIN,
    /*The *USER_CTRL_SPP_SEND_DATA command has parameters, and the parameters will be saved first.
    param_len is the data length, param sends the data pointer
    Returns 0, indicating successful preparation, and will return after PENDing is sent.
    3 surface Indicates that the last packet of data has not been sent, */
    USER_CTRL_SPP_SEND_DATA, //len <= 512
    USER_CTRL_SPP_TRY_SEND_DATA,//
    USER_CTRL_SPP_UPDATA_DATA,
    //serial port profile disconnect command
    USER_CTRL_SPP_DISCONNECT,
    USER_CTRL_SPP_CMD_END,


///Pbg send command
    USER_CTRL_PBG_CMD_BEGIN,
    USER_CTRL_PBG_SEND_DATA,//len <= 512
    USER_CTRL_PBG_TRY_SEND_DATA,//
    USER_CTRL_PBG_CMD_END,

///adt send command
    USER_CTRL_ADT_CMD_BEGIN,
    USER_CTRL_ADT_CONNECT,
    USER_CTRL_ADT_KEY_MIC_OPEN,
    USER_CTRL_ADT_SEND_DATA,//len <= 512
    USER_CTRL_ADT_TRY_SEND_DATA,//
    USER_CTRL_ADT_CMD_END,

    ///Bluetooth phonebook function sends commands
    USER_CTRL_PBAP_CMD_BEGIN,
    //The phone book function reads the first n items of call records
    USER_CTRL_PBAP_READ_PART,
    //Phone book function reads all records
    USER_CTRL_PBAP_READ_ALL,
    //Phone book function interrupts reading records
    USER_CTRL_PBAP_STOP_READING,

    USER_CTRL_PBAP_CMD_END,


    //Other Bluetooth operations
//    //Delete the latest device memory
//    USER_CTRL_DEL_LAST_REMOTE_INFO ,
//    //Erase all device memories
    USER_CTRL_DEL_ALL_REMOTE_INFO,
    USER_CTRL_TEST_KEY,
    USER_CTRL_SEND_USER_INFO,

    USER_CTRL_KEYPRESS,
    USER_CTRL_PAIR,
    USER_CTRL_AFH_CHANNEL,
    USER_CTRL_HALF_SEC_LOOP_CREATE,
    USER_CTRL_HALF_SEC_LOOP_DEL,

    USER_CTRL_CMD_SYNC_VOL_INC,
    USER_CTRL_CMD_SYNC_VOL_DEC,
    USER_CTRL_CMD_CHANGE_PROFILE_MODE,
    USER_CTRL_CMD_RESERVE_INDEX4,
    USER_CTRL_CMD_RESUME_STACK,
    USER_CTRL_AVCTP_OPID_GET_MUSIC_INFO,
    USER_CTRL_LAST
} USER_CMD_TYPE;


////Feedback to customers about usage status ////
typedef enum {
    /*The following are some instant feedback statuses that cannot be obtained repeatedly.*/
    BT_STATUS_POWER_ON   = 1,   /*Power on*/
    BT_STATUS_POWER_OFF  = 2,
    BT_STATUS_INIT_OK,          /*Initialization completed*/
    BT_STATUS_EXIT_OK,          /*Bluetooth exit completed*/
    BT_STATUS_START_CONNECTED,        /*Start connecting*/
    BT_STATUS_FIRST_CONNECTED,        /*Connection successful*/
    BT_STATUS_SECOND_CONNECTED,        /*Connection successful*/
    BT_STATUS_ENCRY_COMPLETE,        /*Encryption completed*/
    BT_STATUS_FIRST_DISCONNECT,       /*Disconnect*/
    BT_STATUS_SECOND_DISCONNECT,        /*Disconnect*/
    BT_STATUS_PHONE_INCOME,     /*incoming call*/
    BT_STATUS_PHONE_NUMBER,     /*Incoming phone number*/
    BT_STATUS_PHONE_MANUFACTURER,     /*Get the phone manufacturer*/

    BT_STATUS_PHONE_OUT,        /*Make a call*/
    BT_STATUS_PHONE_ACTIVE,     /*Answer the call*/
    BT_STATUS_PHONE_HANGUP,     /*hang up the phone*/
    BT_STATUS_BEGIN_AUTO_CON,   /*Initiate a return connection*/
    BT_STATUS_MUSIC_SOUND_COME, /*Add auto mute to the library to determine when music playback starts*/
    BT_STATUS_MUSIC_SOUND_GO,   /*Add auto mute to the library to determine when music playback is paused*/
    BT_STATUS_RESUME,           /*Valid in the background, manually switch back to Bluetooth*/
    BT_STATUS_RESUME_BTSTACK,   /*Valid in the background, switch back to Bluetooth when incoming calls are in the background*/
    BT_STATUS_SUSPEND,          /*Bluetooth hangs, exit Bluetooth*/
    BT_STATUS_LAST_CALL_TYPE_CHANGE,    /*The type of the last call made, only distinguishing between incoming and outgoing states*/

    BT_STATUS_CALL_VOL_CHANGE,     /*Setting the volume during a call will cause this status change*/
    BT_STATUS_SCO_STATUS_CHANGE,    /*This status change occurs when esco/sco is connected or disconnected*/
    BT_STATUS_CONNECT_WITHOUT_LINKKEY,   /*Determining whether it is the first connection or the connection after pairing mainly depends on whether simple pairing or pin code is required.*/
    BT_STATUS_PHONE_BATTERY_CHANGE,     /*The phone's battery level changes. This status has only 6 levels, 0 5*/
    BT_STATUS_RECONNECT_LINKKEY_LOST,     /*When reconnecting, I found that the linkkey was lost, that is, the phone was unpaired.*/
    BT_STATUS_RECONN_OR_CONN,       /*Is the connection successful or is it connected?*/
    BT_STATUS_BT_TEST_BOX_CMD,              /*Bluetooth received test box message. 1-upgrade, 2-fast test*/
    BT_STATUS_BT_TWS_CONNECT_CMD,
    BT_STATUS_SNIFF_STATE_UPDATE,              /*SNIFF STATE UPDATE*/
    BT_STATUS_TONE_BY_FILE_NAME, /*Play the prompt sound directly using the file name*/

    BT_STATUS_PHONE_DATE_AND_TIME,   /*Obtain the time and date of the mobile phone. Please note that there may be compatibility issues.*/
    BT_STATUS_INBAND_RINGTONE,
    BT_STATUS_VOICE_RECOGNITION,
    BT_STATUS_AVRCP_INCOME_OPID,     /*Receive the avrcp command sent from the remote device*/
    BT_STATUS_HFP_SERVICE_LEVEL_CONNECTION_OK,
    BT_STATUS_CONN_A2DP_CH,
    BT_STATUS_CONN_HFP_CH,
    BT_STATUS_INQUIRY_TIMEOUT,
    /*The following is a continuous status, which is get stereo bt connect status.*/

    /*The following are 6 continuous statuses, which are obtained by get bt connect status()*/
    BT_STATUS_INITING,          /*Initializing*/
    BT_STATUS_WAITINT_CONN,     /*Waiting for connection*/
    BT_STATUS_AUTO_CONNECTINT,  /*Connecting back*/
    BT_STATUS_CONNECTING,       /*Connected, no calls or music active*/
    BT_STATUS_TAKEING_PHONE,    /*On the phone*/
    BT_STATUS_PLAYING_MUSIC,    /*playing music*/
    BT_STATUS_A2DP_MEDIA_START,
    BT_STATUS_A2DP_MEDIA_STOP,


    BT_STATUS_BROADCAST_STATE,/*Braoadcaset*/

    BT_STATUS_TRIM_OVER,        /*Test box trim completed*/
} STATUS_FOR_USER;

typedef enum {
    BT_CALL_BATTERY_CHG = 0, //Battery charge changes
    BT_CALL_SIGNAL_CHG,      //Network signal changes
    BT_CALL_INCOMING,   //Incoming call
    BT_CALL_OUTGOING,   //outgoing call
    BT_CALL_ACTIVE,     //Answer the call
    BT_CALL_HANGUP,      //Hang up
    BT_CALL_ALERT,       //remote reach
    BT_CALL_VOL_CHANGED,
} BT_CALL_IND_STA;

typedef enum {
    BT_MUSIC_STATUS_IDLE = 0,
    BT_MUSIC_STATUS_STARTING,
    BT_MUSIC_STATUS_SUSPENDING,
} BT_MUSIC_STATE;  //music status

#define SYS_BT_EVENT_TYPE_CON_STATUS (('C' << 24) | ('O' << 16) | ('N' << 8) | '\0')
#define SYS_BT_EVENT_TYPE_HCI_STATUS (('H' << 24) | ('C' << 16) | ('I' << 8) | '\0')



#define    REMOTE_DEFAULT    0x00
#define    REMOTE_SINK       0x01
#define    REMOTE_SOURCE     0x02


#define    SPP_CH       0x01
#define    HFP_CH       0x02
#define    A2DP_CH      0x04    //Media
#define    AVCTP_CH     0x08
#define    HID_CH       0x10
#define    AVDTP_CH     0x20
#define    PBAP_CH      0x40
#define    HFP_AG_CH    0x80
#define    A2DP_SRC_CH  0x2000
struct sniff_ctrl_config_t {
    u16 sniff_max_interval;
    u16 sniff_mix_interval;
    u16 sniff_attemp;
    u16	sniff_timeout;
    u8	sniff_addr[6];
};
extern u32 user_send_cmd_prepare(USER_CMD_TYPE cmd, u16 param_len, u8 *param);
extern u32 user_emitter_cmd_prepare(USER_CMD_TYPE cmd, u16 param_len, u8 *param);
u8 get_emitter_connect_status(void);
u16 get_emitter_curr_channel_state();
u8 get_emitter_a2dp_status(void);


/*
u16 get_curr_channel_state(); is distinguished from channel judgment
Actively obtain the connection status of the current link, which can be used to determine which links are connected.
*/
extern u16 get_curr_channel_state();
/*
u8 get_call_status(); and BT_CALL_IND_STA enumeration value judgment
Used to get the status of the current Bluetooth phone
*/
extern u8 get_call_status();
extern void user_cmd_ctrl_init(void *var);

/******The currently connected device is the jl test box*************/
extern bool get_remote_test_flag();
extern void set_remote_test_flag(u8 own_remote_test);
extern void bt_fast_test_handle_register(void (*handle)(void));
extern void bt_dut_test_handle_register(void (*handle)(u8));
extern void inquiry_result_handle_register(void (*handle)(char *name, u8 name_len, u8 *addr, u32 dev_class, char rssi));

/*Personalized parameter settings*/
/*User debugging setting address, 6 bytes*/
extern void __set_bt_mac_addr(u8 *addr);

/*User debugging setting name, up to 32 characters*/
extern void __set_host_name(const char *name, u8 len);
/*User debug settings pin code*/
extern void __set_pin_code(const char *code);
/*This interface is used to set the number of devices that need to be searched for during power-on reconnection.*/
extern void __set_auto_conn_device_num(u8 num);

/*//Timeout setting for reconnection. ms unit. But the connection initiated by the mobile phone has no effect.*/
extern void __set_super_timeout_value(u16 time);
/*What protocols does the external setup support?*/
extern void bt_cfg_default_init(u8 support);

/*Set the cycle time for power display to send updates. If it is 0, it means turning off the power display function.*/
extern void __bt_set_update_battery_time(u8 time);
/*Set the number of Bluetooth supported connections for the user, mainly used to control the process of discoverable connectability and reconnection.*/
extern void __set_user_ctrl_conn_num(u8 num);
/*Provide interface external settings to retain hfp but not Bluetooth calls*/
extern void __set_disable_sco_flag(bool flag);

/*Provides simple pairing parameters for external setting of the interface*/
extern void __set_simple_pair_param(u8 io_cap, u8 oob_data, u8 mitm);

/*Some self-selected interfaces are used to implement personalized functional processes and callback function registration. Remember to check it out often.*/
extern void get_battery_value_register(int (*handle)(void));    /*Interface registration for obtaining power level when power is sent*/
extern void music_vol_change_handle_register(void (*handle)(int vol), int (*handle2)(void)); /*Volume synchronization of mobile phone update prototype music mode*/
extern void read_remote_name_handle_register(void (*handle)(u8 status, u8 *addr, u8 *name));  /*Get the callback function interface registration function after getting the name*/
extern void spp_data_deal_handle_register(void (*handler)(u8 packet_type, u16 channel, u8 *packet, u16 size)); /*Data processing interface supporting serial port function*/
extern void discon_complete_handle_register(void (*handle)(u8 *addr, int reason)); /*Function that will be called when disconnecting or connecting to give feedback information to the customer*/

extern void update_bt_current_status(u8 *addr, u8 new_status, u8 conn_status);
extern u8 get_bt_connect_status(void);
extern u8 a2dp_get_status(void);

/*//Timeout setting for reconnection. ms unit. But the connection initiated by the mobile phone has no effect.*/
extern void __set_super_timeout_value(u16 time);
/*//Timeout settings for connecting back to the page. ms unit*/
extern void __set_page_timeout_value(u16 time);
/*The number of devices automatically searched after power-on*/
extern u8 get_current_poweron_memory_search_index(u8 *temp_mac_addr);
extern void clear_current_poweron_memory_search_index(u8 inc);

extern void __set_user_background_goback(u8 en);

extern bool user_sniff_check_req(u8 sniff_cnt_time);

extern int tws_updata_phone_wait_con_addr(u8 *addr);
extern int tws_updata_internal_addr(u8 *internal_addr_local, u8 *internal_addr_remote);


extern void bt_discon_complete_handle(u8 *addr, int reason);

extern bool is_1t2_connection(void);
extern u8 get_total_connect_dev(void);
extern u8 is_bt_conn_hfp_hangup(u8 *addr);

extern void infor_2_user_handle_register(int (*handle)(u8 *info, u16 len), u8 *buffer_ptr);
extern void bt_music_info_handle_register(void (*handler)(u8 type, u32 time, u8 *info, u16 len));
extern void set_bt_vm_interface(u32 vm_index, void *interface);
extern void bredr_stack_init(void);
extern u8 get_a2dp_decoder_status();
extern bool bt_api_conn_mode_check(u8 enable, u8 *addr);
extern u8 bt_api_enter_sniff_status_check(u16 time_cnt, u8 *addr);
extern void user_cmd_timer_init();
extern void remove_user_cmd_timer();
extern u8 get_auto_connect_state(u8 *addr);
extern u8 get_esco_coder_busy_flag();
extern u8 hci_standard_connect_check(void);
extern void set_stack_exiting(u8 exit);
extern int a2dp_media_packet_codec_type(u8 *data);
extern void lib_make_ble_address(u8 *ble_address, u8 *edr_address);
extern u8 connect_last_device_from_vm();
extern u8 hci_standard_connect_check(void);
extern void __bt_set_hid_independent_flag(bool flag);
extern bool get_esco_busy_flag();
extern int btstack_exit();
extern int sbc_energy_check(u8 *packet, u16 size);
extern int a2dp_source_init(void *buf, u16 len, int deal_flag);
extern int hfp_ag_buf_init(void *buf, int size, int deal_flag);
extern void __set_emitter_enable_flag(u8 flag);
extern void hci_cancel_inquiry();
extern u8 hci_standard_connect_check(void);
extern void __emitter_send_media_toggle(u8 *addr, u8 toggle);
extern u8 is_a2dp_source_dev_null();
extern u8 get_total_connect_dev(void);
extern u8 get_remote_dev_info_index();
extern u8 check_tws_le_aa(void);
extern u8 get_esco_coder_busy_flag();
extern void tws_api_set_connect_aa(int);
extern void tws_le_acc_generation_init(void);
extern void tws_api_clear_connect_aa();
extern void clear_sniff_cnt(void);
extern u8 delete_last_device_from_vm();

#define BD_CLASS_WEARABLE_HEADSET	0x240404/*ios10.2 display headset icon*/
#define BD_CLASS_HANDS_FREE			0x240408/*ios10.2 display bluetooth icon*/
#define BD_CLASS_MICROPHONE			0x240410
#define BD_CLASS_LOUDSPEAKER		0x240414
#define BD_CLASS_HEADPHONES			0x240418
#define BD_CLASS_CAR_AUDIO			0x240420
#define BD_CLASS_HIFI_AUDIO			0x240428
#define BD_CLASS_PHONEBOOK			0x340404
#define BD_CLASS_PAN_DEV            0X020118


#define BD_CLASS_MOUSE              0x002580
#define BD_CLASS_KEYBOARD           0x002540
#define BD_CLASS_KEYBOARD_MOUSE     0x0025C0

#define BD_CLASS_TRANSFER_HEALTH    0x10091C

extern void __change_hci_class_type(u32 class);
extern void __set_support_msbc_flag(bool flag);
extern void __set_support_aac_flag(bool flag);

/*Set whether the phone intercepts the flag when 1 drags 2*/
extern void __set_hfp_switch(u8 switch_en);
/*
 *Set whether the phone will restore the logo when dragging 1 to 2
 *When the call ends, if there is still a call on the mobile phone, it will automatically switch to the Bluetooth side.
 */
extern void __set_hfp_restore(u8 restore_en);
/*Whether to automatically pause the current device when it is interrupted*/
extern void __set_auto_pause_flag(u8 flag);
/*Whether to automatically pause the current device when it is interrupted*/
extern void __set_auto_pause_flag(u8 flag);
/*Advanced audio settings flag whether to allow the latter to interrupt the former*/
extern void __set_music_break_in_flag(u8 flag);
/*Advanced Audio Interruption Detection Packet Threshold Settings*/
extern void __set_a2dp_sound_detect_counter(u8 sound_come, u8 sound_go);
/*pan’s control interface and transmitter interface,
  If addr is specified, the search will be based on the specified one. NULL will default to the one being used.
  Macro users defined below cmd can use
  param passes the value required for the parameter or the length of the data packet
  data passes the packet pointer of the data to be sent.
 */
#define USER_PAN_CMD_SEND_DATA  0xff
int user_pan_send_cmd(u8 *addr, u32 cmd, u32 param, u8 *data);

enum {
    BD_ESCO_IDLE = 0,		/*No device is currently in the call*/
    BD_ESCO_BUSY_CURRENT,	/*The device corresponding to the current address is on a call*/
    BD_ESCO_BUSY_OTHER,	 	/*The device in the call is not at the current address*/
};
extern u8 check_esco_state_via_addr(u8 *addr);
/*Determine whether to actively connect back*/
extern u8 get_auto_connect_state(u8 *addr);

typedef struct __hid_sdp_info {
    u16 vid_private;
    u16 pid_private;
    u16 ver_private;

    u8  sub_class;
    u8  country_code;
    bool virtual_cable;
    bool reconnect_initiate;
    bool sdp_disable;
    bool battery_power;
    bool remote_wake;
    bool normally_connectable;
    bool boot_device;
    u16 version;
    u16 parser_version;
    u16 profile_version;
    u16 supervision_timeout;
    u16 language;
    u16 bt_string_offset;
    u16 descriptor_len;
    u8 *descriptor;
    char *service_name;
    char *service_description;
    char *provide_name;
    void (*sdp_request_respone_callback)(u8 type);
    u8 *extra_buf;
    u8 extra_len;
} hid_sdp_info_t;


typedef struct {
    u16 chl_id;
    u16 data_len;
    u8  *data_ptr;
} hid_s_param_t;

extern u16 sdp_create_diy_device_ID_service(u8 *buffer, u16 buffer_size);
extern u16 sdp_create_diy_hid_service(u8 *buffer, u16 buffer_size, const u8 *hid_descriptor, u16 hid_descriptor_size);
u8 get_remote_vol_sync(void);
void set_start_search_spp_device(u8 spp);


u8 restore_remote_device_info_opt(bd_addr_t *mac_addr, u8 conn_device_num, u8 id);
u8 restore_remote_device_info_profile(bd_addr_t *mac_addr, u8 device_num, u8 id, u8 profile);
/*remote dev type*/
/*0:unknow,1-android,2:apple_inc,0x03-xiaomi*/
enum {
    REMOTE_DEV_UNKNOWN  = 0,
    REMOTE_DEV_ANDROID		,
    REMOTE_DEV_IOS			,
    REMOTE_DEV_XIAOMI   	,
};
u8 remote_dev_company_ioctrl(bd_addr_t dev_addr, u8 op_flag, u8 value);
u8 hci_standard_link_check(void);
extern void XM_status_update(u8 status);
#endif
