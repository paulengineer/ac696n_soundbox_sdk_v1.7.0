#ifndef _BT_H
#define _BT_H


/*Configure the number of previously dropped data packets during a call*/
#define ESCO_DUMP_PACKET_ADJUST	      1	/*Configuration enable*/
#define ESCO_DUMP_PACKET_DEFAULT	  0
#define ESCO_DUMP_PACKET_CALL		  120 /*0~0x ff*/

#if(TCFG_UI_ENABLE && TCFG_SPI_LCD_ENABLE)//You can choose not to jump back to Bluetooth mode when the dot matrix screen disconnects the Bluetooth connection
#define BACKGROUND_GOBACK             0   //Whether the background link jumps back to Bluetooth 1: Jumps back
#else
#define BACKGROUND_GOBACK   		  1
#endif

#define TIMEOUT_CONN_TIME             60 //Time s for reconnection after timeout disconnection
#define POWERON_AUTO_CONN_TIME        12  //Time to connect after booting up

#define PHONE_CALL_FORCE_POWEROFF     0   //Force shutdown during call

#define SBC_FILTER_TIME_MS			  1000	//Background audio filtering time ms
#define SBC_ZERO_TIME_MS			  500		//How long does it take for the mute to be considered logged out?
#define NO_SBC_TIME_MS				  200		//No audio time ms

#define SNIFF_CNT_TIME                5/////<Enter sniff mode after idle for 5 s
#define SNIFF_MAX_INTERVALSLOT        800
#define SNIFF_MIN_INTERVALSLOT        100
#define SNIFF_ATTEMPT_SLOT            4
#define SNIFF_TIMEOUT_SLOT            1



struct app_bt_opr {
    u8 init_ok : 1;		// 1 Initialization completed
    u8 call_flag : 1;	// 1 Switch back to Bluetooth mode due to Bluetooth call command
    u8 exit_flag : 1;	// 1 Can exit the Bluetooth logo
    u8 exiting : 1;	// 1 Exiting Bluetooth mode
    u8 wait_exit : 1;	// 1 Wait to exit Bluetooth mode
    u8 a2dp_decoder_type: 3;	// When returning from the background, record the decoding format used
    u8 close_bt_hw_in_background : 2 ;	// 1. Turn off the entire Bluetooth when in background mode, re-enter Bluetooth and then initialize it.
    u8 cmd_flag : 6 ;	// 1 Switch back to Bluetooth mode due to Bluetooth command
    u8 init_start ;	//The Bluetooth protocol stack initialization has started, but it may not have been completed before initialization. You need to judge the completion mark of initok.
    u8 ignore_discon_tone;	// 1-Exit Bluetooth mode and do not respond to discon prompts
    u8 sbc_packet_valid_cnt;	// Valid sbc packet count
    u8 sbc_packet_valid_cnt_max;// Maximum valid sbc packet count
    u8 sbc_packet_lose_cnt;	// Number of packets lost by Sbc
    u8 sbc_packet_step;	// 0 normal; 1 exiting; 2 background
    u32 tws_local_back_role : 4;
    u32 tws_local_to_bt_mode : 1;
    u32 a2dp_start_flag : 1;
    u32 bt_back_flag : 4;
    u32 replay_tone_flag : 1;
    u8 esco_dump_packet;
    u8 last_connecting_addr[6];

    u32 sbc_packet_filter_to;	// filter timeout
    u32 no_sbc_packet_to;	// Silent timeout
    u32 init_ok_time;	// Initialization completion time
    u32 auto_exit_limit_time;	// Automatic exit time limit
    u8 bt_direct_init;
    u8 bt_close_bredr;
    u8 hid_mode;
    u8 force_poweroff;
    u8 call_back_flag;  //BIT(0):hfp_status BIT(1):esco_status

    int timer;
    int tmr_cnt;
    int back_mode_systime;
    int max_tone_timer_hdl;
    int exit_sniff_timer ;
};

extern struct app_bt_opr app_bt_hdl;


extern void app_bt_task();
extern u8 get_bt_init_status();
extern u16 bt_key_event_get(struct key_event *key);
extern void bt_function_select_init();
extern void bredr_handle_register();
extern void sys_auto_shut_down_disable(void);
extern void soft_poweroff_mode(u8 mode) ;
extern void sys_enter_soft_poweroff(void *priv);
extern int earphone_a2dp_codec_get_low_latency_mode();
extern void earphone_a2dp_codec_set_low_latency_mode(int enable);
extern u8 bt_sco_state(void);
extern int bt_get_low_latency_mode();
extern void bt_set_low_latency_mode(int enable);
extern int bt_must_work(void);
extern u8 get_bt_back_flag();
extern void set_bt_back_flag(u8 flag);
extern void clr_tws_local_back_role(void);
extern void bt_init_ok_search_index(void);
extern void sys_auto_shut_down_enable(void);
extern void sys_auto_shut_down_disable(void);
extern void phone_num_play_timer(void *priv);
extern u8 phone_ring_play_start(void);
extern int earphone_a2dp_codec_get_low_latency_mode();
extern void earphone_a2dp_codec_set_low_latency_mode(int enable);
extern void tws_local_back_to_bt_mode(u8 mode, u8 value);
extern u8 bt_get_exit_flag();
extern void wait_exit_btstack_flag(void *priv);
extern void bt_direct_close(void);
extern void bt_direct_init();
extern int bt_background_event_handler_filter(struct sys_event *event);
extern int bt_background_event_handler(struct sys_event *event);
extern void sys_auto_sniff_controle(u8 enable, u8 *addr);
extern void bt_drop_a2dp_frame_stop();
extern u8 bt_get_task_state();


void bt_drop_a2dp_frame_start(void);
u8 get_esco_packet_dump(void);
void user_get_bt_music_info(u8 type, u32 time, u8 *info, u16 len);
void phonebook_packet_handler(u8 type, const u8 *name, const u8 *number, const u8 *date);
void bt_set_led_status(u8 status);
void bt_wait_phone_connect_control(u8 enable);
int bt_wait_connect_and_phone_connect_switch(void *p);
void bt_close_page_scan(void *p);
void bt_send_keypress(u8 key);
void spp_data_handler(u8 packet_type, u16 ch, u8 *packet, u16 size);
int phone_get_device_vol(void);
void bt_set_music_device_volume(int volume);
void bt_reverb_status_change(struct bt_event *bt);
int bt_get_battery_value();


u8 bt_status_event_filter(struct bt_event *bt);
void  bt_status_init_ok(struct bt_event *bt);
void bt_status_init_ok_background(struct bt_event *bt);
void bt_status_connect(struct bt_event *bt);
void bt_status_disconnect(struct bt_event *bt);
void bt_status_phone_income(struct bt_event *bt);
void bt_status_phone_out(struct bt_event *bt);
void bt_status_phone_active(struct bt_event *bt);
void bt_status_phone_hangup(struct bt_event *bt);
void bt_status_phone_number(struct bt_event *bt);
void bt_status_inband_ringtone(struct bt_event *bt);
void bt_status_a2dp_media_start(struct bt_event *bt);
void bt_status_a2dp_media_stop(struct bt_event *bt);
void bt_status_sco_change(struct bt_event *bt);
void bt_status_call_vol_change(struct bt_event *bt);
void bt_status_sniff_state_update(struct bt_event *bt);
void bt_status_last_call_type_change(struct bt_event *bt);
void bt_status_conn_a2dp_ch(struct bt_event *bt);
void bt_status_conn_hfp_ch(struct bt_event *bt);
void bt_status_phone_menufactuer(struct bt_event *bt);
void bt_status_voice_recognition(struct bt_event *bt);
void bt_status_avrcp_income_opid(struct bt_event *bt);
void bt_status_disconnect_background(struct bt_event *bt);
void bt_status_connect_background(struct bt_event *bt);


u8 bt_hci_event_filter(struct bt_event *bt);
void bt_hci_event_inquiry(struct bt_event *bt);
void bt_hci_event_connection(struct bt_event *bt);
void bt_hci_event_disconnect(struct bt_event *bt);
void bt_hci_event_linkkey_missing(struct bt_event *bt);
void bt_hci_event_page_timeout(struct bt_event *bt);
void bt_hci_event_connection_timeout(struct bt_event *bt);
void bt_hci_event_connection_exist(struct bt_event *bt);



void bt_fast_test_api(void);
void bt_dut_api(u8 value);
void bt_fix_fre_api(u8 fre);
void ble_fix_fre_api();
void bt_send_pair(u8 en);
void bt_read_remote_name(u8 status, u8 *addr, u8 *name);
u8 bt_key_event_filter_after(int key_event);
void key_tws_lr_diff_deal(struct sys_event *event, u8 opt);
void user_change_profile_mode(u8 flag);

u8 bt_key_event_filter_before();
void bt_key_music_pp();
void bt_key_music_prev();
void bt_key_music_next();
void bt_key_vol_up();
void bt_key_vol_down();
void bt_key_call_last_on();
void bt_key_call_hand_up();
void bt_key_call_answer();
void bt_key_call_siri();
void bt_key_hid_control();
void bt_key_third_click(struct sys_event *event);
void bt_key_low_lantecy();
u8 bt_key_reverb_open();

u8 bt_app_switch_exit_check();
void bt_task_init();
void bt_task_start();
void bt_task_close();
void bt_direct_init();
void bt_direct_close_check(void *priv);
void bt_direct_close(void);
void bt_close_bredr();
void bt_init_bredr();

u8 bt_search_status();
u8 bt_ui_key_event_filter(int msg);
extern void bt_start_a2dp_slience_detect(int ingore_packet_num) ;

#endif
