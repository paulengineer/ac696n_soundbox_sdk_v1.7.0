#include "app_config.h"
#include "system/includes.h"
#include "chgbox_box.h"
#include "user_cfg.h"
#include "device/vm.h"
#include "app_task.h"
#include "app_main.h"
#include "chargeIc_manage.h"
#include "chgbox_ctrl.h"
#include "device/chargebox.h"
#include "asm/power/p33.h"
#include "chgbox_det.h"

#if(TCFG_CHARGE_BOX_ENABLE)

#define LOG_TAG_CONST       APP_CHGBOX
#define LOG_TAG             "[APP_CBOX]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"


#define CHGBOX_THR_NAME   "chgbox_n"
OS_MUTEX power_mutex;

//Battery parameters, different batteries have different parameters
//Use different batteries to update this table, otherwise the data may be inaccurate
#define POWER_TOP_LVL   4200
#define POWER_BOOT_LVL  3100
#define POWER_LVL_MAX   11

const u16  voltage_table[2][POWER_LVL_MAX] = {
    {0,              10,   20,   30,   40,   50,   60,   70,   80,   90,   100},
    {POWER_BOOT_LVL, 3600, 3660, 3720, 3780, 3840, 3900, 3950, 4000, 4050, POWER_TOP_LVL},
};

/*------------------------------------------------------------------------------------*/
/**@brief Get the battery capacity of the charging bin
   @param None
   @return the power value from 0~100
   @note The power is converted into 0~100 according to the battery power meter.
*/
/*------------------------------------------------------------------------------------*/
u8 get_box_power_lvl()
{
    u16 max, min, power;
    u8 i;

    power = get_vbat_voltage();

    if (power <= POWER_BOOT_LVL) {
        return 0;
    }
    if (power >= POWER_TOP_LVL) {
        return 100;
    }

    for (i = 0; i < POWER_LVL_MAX; i++) {
        if (power < voltage_table[1][i]) {
            break;
        }
    }
    min = voltage_table[1][i - 1];
    max = voltage_table[1][i];
    return ((u8)(((power - min) * 10 / (max - min)) + voltage_table[0][i - 1]));
}

//Cannot enter low power consumption during communication
static volatile u8 is_comm_active = 0;
static u8 comm_idle_query(void)
{
    return (!is_comm_active);
}
REGISTER_LP_TARGET(comm_lp_target) = {
    .name = "chgbox_comm",
    .is_idle = comm_idle_query,
};

/*------------------------------------------------------------------------------------*/
/**@brief Enter the sending data processing
   @param None
   @return None
   @note Relevant interfaces must be set up before communication
*/
/*------------------------------------------------------------------------------------*/
void enter_hook(void)
{
    //Before entering to send data, first turn off the boost output
    os_mutex_pend(&power_mutex, 0);
    if (sys_info.charge) {
        chargeIc_pwr_ctrl(0);
    }
    chargebox_api_open_port(EAR_L);
    chargebox_api_open_port(EAR_R);
    is_comm_active = 1;
}

/*------------------------------------------------------------------------------------*/
/**@brief Resume processing after sending data
   @param None
   @return None
   @note Restore communication port according to status
*/
/*------------------------------------------------------------------------------------*/
void exit_hook(void)
{
    //After exiting sending data, do you need to turn on the boost output?
    if (sys_info.charge && (sys_info.temperature_limit == 0)) {
        chargebox_check_output_short();
        chargebox_api_shutdown_port(EAR_L);
        chargebox_api_shutdown_port(EAR_R);
        if (sys_info.current_limit == 0) {
            chargeIc_pwr_ctrl(1);
        }
    } else {
        chargebox_api_close_port(EAR_L);
        chargebox_api_close_port(EAR_R);
    }
    is_comm_active = 0;
    os_mutex_post(&power_mutex);
}

/*------------------------------------------------------------------------------------*/
/**@brief Send message to communication processing thread
   @param msg: Message to be sent
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
void app_chargebox_send_mag(int msg)
{
    //There is data to be sent, and the automatic shutdown timer is reset.
    sys_info.life_cnt = 0;
    os_taskq_post_msg(CHGBOX_THR_NAME, 1, msg);
}

/*------------------------------------------------------------------------------------*/
/**@brief Charging compartment event sending function
   @param event: event to be sent
   @return None
   @note
*/
/*------------------------------------------------------------------------------------*/
void app_chargebox_event_to_user(u8 event)
{
    struct sys_event e;
    e.type = SYS_DEVICE_EVENT;
    e.arg  = (void *)DEVICE_EVENT_FROM_CHARGEBOX;
    e.u.dev.event = event;
    sys_event_notify(&e);
}

/*------------------------------------------------------------------------------------*/
/**@brief Headphone online detection
   @param ret_l: left ear command response flag
             ret_r: Right ear command response flag
   @return None
   @note Detect concurrent corresponding entry and exit events
*/
/*------------------------------------------------------------------------------------*/
void app_chargebox_api_check_online(bool ret_l, bool ret_r)
{
    if (ret_l == TRUE) {
        if (ear_info.online[EAR_L] == 0) {
            //An incident occurred and the headphones entered the cabin
            app_chargebox_event_to_user(CHGBOX_EVENT_EAR_L_ONLINE);
        }
        ear_info.online[EAR_L] = TCFG_EAR_OFFLINE_MAX;
    } else {
        if (ear_info.online[EAR_L]) {
            ear_info.online[EAR_L]--;
            if (ear_info.online[EAR_L] == 0) {
                ear_info.power[EAR_L] = 0xff;
                //An incident occurred and the headphones left the cabin
                app_chargebox_event_to_user(CHGBOX_EVENT_EAR_L_OFFLINE);
            }
        }
    }
    if (ret_r == TRUE) {
        if (ear_info.online[EAR_R] == 0) {
            //An incident occurred and the headphones entered the cabin
            app_chargebox_event_to_user(CHGBOX_EVENT_EAR_R_ONLINE);
        }
        ear_info.online[EAR_R] = TCFG_EAR_OFFLINE_MAX;
    } else {
        if (ear_info.online[EAR_R]) {
            ear_info.online[EAR_R]--;
            if (ear_info.online[EAR_R] == 0) {
                ear_info.power[EAR_R] = 0xff;
                //An incident occurred and the headphones left the cabin
                app_chargebox_event_to_user(CHGBOX_EVENT_EAR_R_OFFLINE);
            }
        }
    }

    if ((ear_info.online[EAR_L] == 0) && (ear_info.online[EAR_R] == 0)) {
        chargebox_api_reset();
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief sends headphone shutdown command
   @param None
   @return TRUE: Send successfully FALSE: Send failed
   @note
*/
/*------------------------------------------------------------------------------------*/
u8 app_chargebox_api_send_shutdown(void)
{
    u8 ret0, ret1;
    enter_hook();
    ret0 = chargebox_send_shut_down(EAR_L);
    ret1 = chargebox_send_shut_down(EAR_R);
    exit_hook();
    if ((ret0 == TRUE) && (ret1 == TRUE)) {
        log_debug("send shutdown ok!\n");
        return TRUE;
    } else {
        log_error("shut down, L:%d,R:%d\n", ret0, ret1);
    }
    return FALSE;
}

/*------------------------------------------------------------------------------------*/
/**@brief Send lid closing command
   @param None
   @return None
   @note Send commands and detect online
*/
/*------------------------------------------------------------------------------------*/
u8 app_chargebox_api_send_close_cid(void)
{
    u8 online_cnt = 0;;
    u8 ret0, ret1;
    if (ear_info.online[EAR_L]) {
        online_cnt += 1;
    }
    if (ear_info.online[EAR_R]) {
        online_cnt += 1;
    }
    enter_hook();
    ret0 = chargebox_send_close_cid(EAR_L, online_cnt);
    ret1 = chargebox_send_close_cid(EAR_R, online_cnt);
    exit_hook();
    app_chargebox_api_check_online(ret0, ret1);
    if ((ret0 == TRUE) && (ret1 == TRUE)) {
        log_debug("send close CID ok\n");
        return TRUE;
    } else {
        log_error("LID close, L:%d,R:%d\n", ret0, ret1);
    }
    return FALSE;
}

//Store left, right and public addresses
static u8 adv_addr_tmp_buf[3][6];
/*------------------------------------------------------------------------------------*/
/**@brief Record left/right headphone address
   @param lr:1--left earphone 0--right earphone
             inbuf: buf pointer of input address
   @return None
   @note records the address to the corresponding buf
*/
/*------------------------------------------------------------------------------------*/
void get_lr_adr_cb(u8 lr, u8 *inbuf)
{
    if (lr) {
        memcpy(&adv_addr_tmp_buf[1][0], inbuf, 6);
    } else {
        memcpy(&adv_addr_tmp_buf[0][0], inbuf, 6);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Modify broadcast address callback
   @param
   @return None
   @note Modify the broadcast address and update the broadcast address to the corresponding buf
*/
/*------------------------------------------------------------------------------------*/
void exchange_addr_succ_cb(void)
{
    u8 i;
    for (i = 0; i < 6; i++) {
        adv_addr_tmp_buf[2][i] = adv_addr_tmp_buf[0][i] + adv_addr_tmp_buf[1][i];
    }
    sys_info.chg_addr_ok = 1;
}

/*------------------------------------------------------------------------------------*/
/**@brief Get broadcast address
   @param
   @return NULL: No broadcast address Others: Return array address
   @note
*/
/*------------------------------------------------------------------------------------*/
u8 *get_chargebox_adv_addr(void)
{
    if (sys_info.chg_addr_ok) {
        return &adv_addr_tmp_buf[2][0];
    } else {
        return NULL;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Read broadcast address from vm
   @param None
   @return TRUE: Read successfully 0: Unable to read address
   @note Successful reading will be recorded in the corresponding array.
*/
/*------------------------------------------------------------------------------------*/
u8 chgbox_addr_read_from_vm(void)
{
    if (6 == syscfg_read(CFG_CHGBOX_ADDR, &adv_addr_tmp_buf[2][0], 6)) {
        sys_info.chg_addr_ok = 1;
        log_info("Read adv addr OK:");
        put_buf(&adv_addr_tmp_buf[2][0], 6);
        return TRUE;
    } else {
        sys_info.chg_addr_ok = 0;
        log_error("Read adv addr error\n");
        return FALSE;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Scan the charging case to obtain the addresses of two headphones
   @param None
   @return 1: No operation 0: Pairing
   @note No broadcast address was detected (chg_addr_ok==0). Perform pairing scan to obtain the broadcast address (the left and right earphones are online and open)
*/
/*------------------------------------------------------------------------------------*/
u8 chgbox_addr_save_to_vm(void)
{
    if (6 == syscfg_write(CFG_CHGBOX_ADDR, &adv_addr_tmp_buf[2][0], 6)) {
        log_info("Write adv addr OK!\n");
        return TRUE;
    } else {
        log_error("Write adv addr error!\n");
        return FALSE;
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Scan the charging case to obtain the addresses of two headphones
   @param None
   @return 1: No operation 0: Pairing
   @note No broadcast address was detected (chg_addr_ok==0). Perform pairing scan to obtain the broadcast address (the left and right earphones are online and open)
*/
/*------------------------------------------------------------------------------------*/
u8 chgbox_adv_addr_scan(void)
{
    //Note: Some headsets must receive the open power command before running the Bluetooth process to get the address.
    static u8 caa_cnt = 0;
    if (!sys_info.chg_addr_ok) {
        if (ear_info.online[EAR_L] && ear_info.online[EAR_R] && sys_info.chgbox_status == CHG_STATUS_COMM) {
            caa_cnt++;
            if (caa_cnt < 8) {
                //0~4 directly returns 1, no operation is performed, and the 200 ms operation is left to the outside to issue the open power command.
                if (caa_cnt == 5) { //Exchange address (pairing)
                    log_debug("ss-0\n");
                    app_chargebox_send_mag(CHGBOX_MSG_SEND_PAIR);
                }
                if (caa_cnt > 4) {
                    log_debug("ss-1\n");
                    return 0;//Do not send other commands after sending the pairing command to avoid interference.
                }
            } else {
                caa_cnt = 0; //If the address cannot be obtained (chg addr ok==0), clear 0 and loop
            }
        }
    }
    log_debug("ss-2\n");
    return 1;
}

/*------------------------------------------------------------------------------------*/
/**@brief charging station address exchange app
   @param None
   @return Whether the address exchange was successful
   @note If the left and right earphones are online, exchange addresses. If the exchange is successful, record the addresses.
*/
/*------------------------------------------------------------------------------------*/
u8 app_chargebox_api_exchange_addr(void)
{
    u8 ret = FALSE;
    if (ear_info.online[EAR_L] && ear_info.online[EAR_R]) {
        enter_hook();
        ret = chargebox_exchange_addr(get_lr_adr_cb, exchange_addr_succ_cb);
        exit_hook();
    }

    if (ret) {
        //Record the address after successful address exchange
        chgbox_addr_save_to_vm();
    }
    return ret;
}

/*------------------------------------------------------------------------------------*/
/**@brief private command example
 *@param none
 *@return none
 *@note 1. The custom command must be between 0xC0 and 0xFE
 *2. The sending length must be less than 32 bytes
 *3. The data read back is in lr_buf and the length is in lr_len
 */
/*------------------------------------------------------------------------------------*/
void app_chargebox_api_send_cmd_demo(void)
{
    extern u8 lr_buf[2][32];
    extern u8 lr_len[2];
    u8 buf[3];
    buf[0] = CMD_USER;
    buf[1] = 0x12;
    buf[2] = 0x34;
    enter_hook();
    if (chargebox_api_write_read(EAR_L, buf, 3, 4) == TRUE) {
        //The headset has reply data
        log_dump(lr_buf[EAR_L], lr_len[EAR_L]);
    }
    if (chargebox_api_write_read(EAR_R, buf, 3, 4) == TRUE) {
        //The headset has reply data
        log_dump(lr_buf[EAR_R], lr_len[EAR_R]);
    }
    exit_hook();
}

/*------------------------------------------------------------------------------------*/
/**@brief The charging box sends a power command to obtain the power
   @param flag:1 Close the cover 0 Open the cover
   @return None
   @note Send the battery level, charging status, and battery level of earphone A to earphone B, obtain the battery level of earphone B, and determine whether B is online based on the response (for both earphones)
*/
/*------------------------------------------------------------------------------------*/
void app_chargebox_api_send_power(u8 flag)
{
    u8 power;
    u8 ret0, ret1, is_charge = 0;
    power = get_box_power_lvl();//Get the battery capacity of the warehouse
    if (sys_info.status[USB_DET] == STATUS_ONLINE) {
        is_charge = 1;
    }
    enter_hook();
    if (flag == 0) {
        ret0 = chargebox_send_power_open(EAR_L, power, is_charge, ear_info.power[EAR_R]);
        ret1 = chargebox_send_power_open(EAR_R, power, is_charge, ear_info.power[EAR_L]);
    } else {
        ret0 = chargebox_send_power_close(EAR_L, power, is_charge, ear_info.power[EAR_R]);
        ret1 = chargebox_send_power_close(EAR_R, power, is_charge, ear_info.power[EAR_L]);
    }
    exit_hook();
    app_chargebox_api_check_online(ret0, ret1);
    if (ret0 == TRUE) {
        ear_info.power[EAR_L] = chargebox_get_power(EAR_L);
        log_info("Ear_L:%d_%d", ear_info.power[EAR_L]&BIT(7) ? 1 : 0, ear_info.power[EAR_L] & (~BIT(7)));
    } else {
        /* log_error("Can't got L\n"); */
    }
    if (ret1 == TRUE) {
        ear_info.power[EAR_R] = chargebox_get_power(EAR_R);
        log_info("Ear_R:%d_%d", ear_info.power[EAR_R]&BIT(7) ? 1 : 0, ear_info.power[EAR_R] & (~BIT(7)));
    } else {
        /* log_error("Can't got R\n"); */
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Charging compartment communication thread
   @param priv: extended parameters
   @return None
   @note This thread is responsible for sending data to the left and right ears.
*/
/*------------------------------------------------------------------------------------*/
void app_chargebox_task_handler(void *priv)
{
    int msg[32];
    log_info("data thread running! \n");

    while (1) {
        if (os_task_pend("taskq", msg, ARRAY_SIZE(msg)) != OS_TASKQ) {
            continue;
        }
        switch (msg[1]) {
        case CHGBOX_MSG_SEND_POWER_OPEN:
            app_chargebox_api_send_power(0);
            break;
        case CHGBOX_MSG_SEND_POWER_CLOSE:
            app_chargebox_api_send_power(1);
            break;
        case CHGBOX_MSG_SEND_CLOSE_LID:
            app_chargebox_api_send_close_cid();
            break;
        case CHGBOX_MSG_SEND_SHUTDOWN:
            app_chargebox_api_send_shutdown();
            break;
        case CHGBOX_MSG_SEND_PAIR:
            log_info("CHANGE ear ADDR\n");
            if (app_chargebox_api_exchange_addr() == TRUE) {
                sys_info.pair_succ = 1;
            } else {
                log_error("pair_fail\n");
            }
            break;
        default:
            log_info("default msg: %d\n", msg[1]);
            break;
        }
    }
}

CHARGEBOX_PLATFORM_DATA_BEGIN(chargebox_data)
.L_port = TCFG_CHARGEBOX_L_PORT,
 .R_port = TCFG_CHARGEBOX_R_PORT,
  CHARGEBOX_PLATFORM_DATA_END()

  /*------------------------------------------------------------------------------------*/
  /**@brief Charging compartment initialization content in advance
     @param priv: extended parameters
     @return None
     @note
  */
  /*------------------------------------------------------------------------------------*/
  void app_chargebox_timer_handle(void *priv)
{
    static u8 ms200_cnt = 0;
    static u8 ms500_cnt = 0;

    ms200_cnt++;
    if (ms200_cnt >= 2) {
        ms200_cnt = 0;
        app_chargebox_event_to_user(CHGBOX_EVENT_200MS);
    }
    ms500_cnt++;
    if (ms500_cnt >= 5) {
        ms500_cnt = 0;
        app_chargebox_event_to_user(CHGBOX_EVENT_500MS);
    }
}

/*------------------------------------------------------------------------------------*/
/**@brief Charging compartment initialization content in advance
   @param None
   @return None
   @note Read the broadcast address, initialize the module, create a communication thread, and register related functions to the timer
*/
/*------------------------------------------------------------------------------------*/
int chargebox_advanced_init(void)
{
    chgbox_addr_read_from_vm();
    chargebox_api_init(&chargebox_data);
    task_create(app_chargebox_task_handler, NULL, CHGBOX_THR_NAME);
    os_mutex_create(&power_mutex);
    sys_timer_add(NULL, app_chargebox_timer_handle, 100);//Push event handling
    return 0;
}

__initcall(chargebox_advanced_init);

#endif
