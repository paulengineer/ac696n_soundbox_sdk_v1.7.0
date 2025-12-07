#ifndef _CHGBOX_CTRL_H_
#define _CHGBOX_CTRL_H_
#include "event.h"

#define STATUS_OFFLINE  0
#define STATUS_ONLINE   1

enum {
    USB_DET,        //USB detection
    LID_DET,        //Lid detection
    LDO_DET,        //Boost successfully detected
    WIRELESS_DET,   //Wireless charging detection
    DET_MAX,
};

enum {
    KEY_POWER_CLICK,
    KEY_POWER_LONG,
    KEY_POWER_HOLD,
    KEY_POWER_UP,
    KEY_POWER_DOUBLE,
    KEY_POWER_THIRD,
};

//The charging case is in normal condition
enum {
    CHG_STATUS_COMM,      //Open cover communication
    CHG_STATUS_CHARGE,    //Charging with lid closed
    CHG_STATUS_LOWPOWER,  //Charging compartment voltage is low
};


//After detecting that the headset is not online several times, it is considered that the headset is unplugged.
#define TCFG_EAR_OFFLINE_MAX     4
//Number of shutdowns sent
#define TCFG_SEND_SHUT_DOWN_MAX  5
//Number of closelids sent --EAR_OFFLINE_MAX required
#define TCFG_SEND_CLOSE_LID_MAX  5


typedef struct _SYS_INFO {
    volatile u8 charge: 1;        //Is it in charging state?
        volatile u8 ear_l_full: 1;     //Is the left earphone fully charged?
        volatile u8 ear_r_full: 1;     //Is the right earphone fully charged?
        volatile u8 earfull: 1;     //Is it full
        volatile u8 localfull: 1;   //Is the unit fully charged?
        volatile u8 led_flag: 1;    //Led active status
        volatile u8 lowpower_flag: 1; //low battery flag
        volatile u8 power_on: 1;    //Power on/wake up

        volatile u8 pair_succ: 1;   //Pairing successful
        volatile u8 init_ok: 1;     //Is the charging IC initialized successfully?
        volatile u8 chg_addr_ok: 1;     //Obtain broadcast address successfully
        volatile u8 current_limit: 1; //Overcurrent
        volatile u8 temperature_limit: 1;//too hot or too cold
        volatile u8 wireless_wakeup: 1; //Mark wireless charging wake up
        volatile u8 reserev: 2; //reserved bit

        volatile u8 pair_status;    //in pairing state
        volatile u8 shut_cnt;       //Shutdown command counter
        volatile u8 lid_cnt;        //Lid closing command counter
        volatile u8 life_cnt;       //Timeout sleep
        volatile u8 force_charge;       //Forced charging (headphones need to be charged first when they are completely out of power)
        volatile u8 chgbox_status;     //Charging compartment status: open, closed, low battery, etc.
        volatile u8 status[DET_MAX];
    } SYS_INFO;

    typedef struct _EAR_INFO {
    volatile u8 online[2];    //Online offline count
    volatile u8 power[2];     //Power
    volatile u8 full_cnt[2];  //Battery full count
} EAR_INFO;


extern SYS_INFO sys_info;
extern EAR_INFO ear_info;

u8 chargebox_check_output_short(void);
void chargebox_set_output_short(void);
void app_charge_box_ctrl_init(void);
int charge_box_ctrl_event_handler(struct chargebox_event *chg_event);
int charge_box_key_event_handler(u16 event);

void  chgbox_init_app(void);
#endif
