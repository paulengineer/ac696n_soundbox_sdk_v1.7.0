#ifndef __USER_CFG_H__
#define __USER_CFG_H__

#include "typedef.h"
#include "app_config.h"

#define LOCAL_NAME_LEN	32	/*Bd name len max*/

//bt bin structure
typedef struct __BT_CONFIG {
    u8 edr_name[LOCAL_NAME_LEN];       //Classic Bluetooth name
    u8 mac_addr[6];                    //Bluetooth mac address
    u8 rf_power;                       //Transmit power
    u8 dac_analog_gain;                //call dac analog gain
    u8 mic_analog_gain;                //Call mic gain
    u16 tws_device_indicate;         /*Set the box search ID, which is used during inquiry. The connection is allowed only when the corresponding ID is searched.*/
    u8 tws_local_addr[6];
    u8 ble_name[LOCAL_NAME_LEN];       //Ble bluetooth name
    u8 ble_mac_addr[6];                //Ble bluetooth mac address
    u8 ble_rf_power;                   //Ble transmit power
} _GNU_PACKED_  BT_CONFIG;

//audio bin structure
typedef struct __AUDIO_CONFIG {
    u8 sw;
    u8 max_sys_vol;         //Maximum system volume
    u8 default_vol;         //Default volume at startup
    u8 tone_vol;            //Presentation sound volume
} _GNU_PACKED_ AUDIO_CONFIG;

//status bin structure
typedef struct __STATUS {
    u8 charge_start;    //Start charging
    u8 charge_full;     //Charging completed
    u8 power_on;        //Power on
    u8 power_off;       //Shut down
    u8 lowpower;        //low battery
    u8 max_vol;         //maximum volume
    u8 phone_in;        //incoming call
    u8 phone_out;       //Outgoing call
    u8 phone_activ;     //In call
    u8 bt_init_ok;      //Bluetooth initialization completed
    u8 bt_connect_ok;   //Bluetooth connection successful
    u8 bt_disconnect;   //Bluetooth disconnected
    u8 tws_connect_ok;   	//Tws connection successful
    u8 tws_disconnect;   	//Tws bluetooth disconnected
} _GNU_PACKED_ STATUS;

typedef struct __STATUS_CONFIG {
    u8 sw;
    STATUS led;    //led status
    STATUS tone;   //tone status
} _GNU_PACKED_ STATUS_CONFIG;

//charge bin structure
typedef struct __CHARGE_CONFIG {
    u8 sw;                  //switch
    u8 poweron_en;          //Support power-on charging
    u8 full_v;              //full voltage
    u8 full_c;              //full of current
    u8 charge_c;            //Charging current
} _GNU_PACKED_  CHARGE_CONFIG;

//Key
typedef struct __KEY_OP {
    u8 short_msg;     //Short press message
    u8 long_msg;      //Long press message
    u8 hold_msg;      //hold message
    u8 up_msg;        //key-up message
    u8 double_msg;    //Double click on the message
    u8 triple_msg;    //Three click message
} _GNU_PACKED_ KEY_OP;

//mic type
typedef struct __MIC_TYPE_CONFIG {
    u8 type;     //0: No capacitor saving mode 1: Capacitor saving mode
    //1:16K 2:7.5K 3:5.1K 4:6.8K 5:4.7K 6:3.5K 7:2.9K 8:3K 9:2.5K 10:2.1K 11:1.9K 12:2K 13:1.8K 14:1.6K 15:1.5K 16:1K 31:0.6K
    u8 pull_up;
    //00:2.3v 01:2.5v 10:2.7v 11:3.0v
    u8 ldo_lev;
} _GNU_PACKED_ MIC_TYPE_CONFIG;



//Automatic shutdown time configuration
typedef struct __AUTO_OFF_TIME_CONFIG {
    u8 auto_off_time;
} _GNU_PACKED_ AUTO_OFF_TIME_CONFIG;

//Low voltage prompt configuration
typedef struct __AUTO_LOWPOWER_V_CONFIG {
    u16 warning_tone_v;
    u16 poweroff_tone_v;
} _GNU_PACKED_ AUTO_LOWPOWER_V_CONFIG;

//Lrc configuration
typedef struct __LRC_CONFIG {
    u16 lrc_ws_inc;
    u16 lrc_ws_init;
    u16 btosc_ws_inc;
    u16 btosc_ws_init;
    u8 lrc_change_mode;
} _GNU_PACKED_ LRC_CONFIG;

void cfg_file_parse(u8 idx);
const u8 *bt_get_mac_addr();
void bt_get_tws_local_addr(u8 *addr);

STATUS *get_led_config(void);
STATUS *get_tone_config(void);
void get_random_number(u8 *ptr, u8 len);
extern void bt_get_vm_mac_addr(u8 *addr);
extern u8 get_max_sys_vol(void);
extern const char *bt_get_local_name();
extern u16 bt_get_tws_device_indicate(u8 *tws_device_indicate);
const char *bt_get_local_name();
extern void bt_update_mac_addr(u8 *addr);
extern void bt_set_local_name(char *name, u8 len);
extern void bt_reset_and_get_mac_addr(u8 *addr);
extern void bt_set_pair_code_en(u8 en);

#endif
