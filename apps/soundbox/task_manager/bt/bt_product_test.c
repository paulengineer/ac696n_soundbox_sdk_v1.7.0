

#include "system/includes.h"
#include "media/includes.h"

#include "app_config.h"
#include "app_task.h"

#include "btstack/avctp_user.h"
#include "btstack/btstack_task.h"
#include "btstack/bluetooth.h"
#include "btstack/btstack_error.h"
#include "btctrler/btctrler_task.h"
#include "classic/hci_lmp.h"

#include "bt/bt_tws.h"
#include "bt/bt_ble.h"
#include "bt/bt.h"
#include "bt/vol_sync.h"
#include "bt/bt_emitter.h"
#include "bt_common.h"
#include "aec_user.h"

#include "math.h"
#include "spp_user.h"


#include "app_chargestore.h"
#include "app_charge.h"
#include "app_main.h"
#include "app_power_manage.h"
#include "user_cfg.h"

#include "asm/pwm_led.h"
#include "asm/timer.h"
#include "asm/hwi.h"
#include "cpu.h"

#include "ui/ui_api.h"
#include "ui_manage.h"
#include "ui/ui_style.h"

#include "key_event_deal.h"
#include "clock_cfg.h"
#include "gSensor/gSensor_manage.h"
#include "soundcard/soundcard.h"

#include "audio_dec.h"
#include "tone_player.h"
#include "dac.h"
#define LOG_TAG_CONST        BT
#define LOG_TAG             "[BT]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

#if TCFG_APP_BT_EN
#define __this 	(&app_bt_hdl)

/*************************************************************

             This file function is mainly for function processing of Bluetooth mass production testing.

**************************************************************/

/*----------------------------------------------------------------------------*/
/**@brief Bluetooth quick test
   @param
   @return
   @note Link the prototype and Bluetooth test box to enable quick testing and enable the mic amplification function.
   			 When the button is pressed, the button sound is played to check whether the hardware is welded properly.
*/
/*----------------------------------------------------------------------------*/
void bt_fast_test_api(void)
{
    log_info("------------bt_fast_test_api---------\n");
    //Enter the quick test mode. The user judges the test based on this mark, such as testing the button-turning on the key tone, testing the mic-turning on the amplification, turning off Bluetooth and entering powerdown, turning it off to discover the connectable
    bt_user_priv_var.fast_test_mode = 1;
#ifdef AUDIO_MIC_TEST
    mic_test_start();
#endif
}

/*----------------------------------------------------------------------------*/
/**@brief The callback function on the link of the Bluetooth mode prototype to be tested, turning off other states
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void bt_dut_api(u8 value)
{
    log_info("bt in dut \n");
    sys_auto_shut_down_disable();
#if TCFG_USER_TWS_ENABLE
    extern 	void tws_cancle_all_noconn();
    tws_cancle_all_noconn() ;
#else
    sys_timer_del(app_var.auto_stop_page_scan_timer);
    extern void bredr_close_all_scan();
    bredr_close_all_scan();
#endif

    if (bt_user_priv_var.auto_connection_timer) {
        sys_timeout_del(bt_user_priv_var.auto_connection_timer);
        bt_user_priv_var.auto_connection_timer = 0;
    }

#if TCFG_USER_BLE_ENABLE
    bt_ble_adv_enable(0);
#endif
}

/*----------------------------------------------------------------------------*/
/**@brief Bluetooth mode enters fixed frequency state
   @param
   @return
   @note During mass production, it can be triggered by pressing a button to enter the fixed frequency state. At this time, Bluetooth will be in a channel.
   			 To send a signal, you can set the frequency point of the fixed frequency by setting the following variables:
		  	const int config_bredr_fcc_fix_fre = 0;
*/
/*----------------------------------------------------------------------------*/
void bt_fix_fre_api(u8 fre)
{
    log_info("bt in fix fre \n");
    bt_dut_api(0);

    bit_clr_ie(IRQ_BREDR_IDX);
    bit_clr_ie(IRQ_BT_CLKN_IDX);

    bredr_fcc_init(BT_FRE, fre);

}


/*----------------------------------------------------------------------------*/
/**@brief Bluetooth mode enters fixed frequency test receiving and transmitting
   @param mode: 0 test transmission 1: test reception
   			  mac_addr: the address of the test setting
			  fre: fixed frequency frequency point 0=2402 1=2403
			  packet_type: packet type

				#defineDH1_1 0
				#defineDH3_1 1
				#defineDH5_1 2
				#defineDH1_2 3
				#defineDH3_2 4
				#defineDH5_2 5


			  payload: high 8 bits 1:single carrier 0:prbs9 (lower 8 bits are invalid)
			  			           Lower 8 bits of data packet content 0x00 0x55 0xaa 0xff

   @return
   @note During mass production, send the set parameters through the serial port, and set the parameters for sending and receiving.

   Turn off fixed frequency receiving and transmitting test:
	void link_fix_txrx_disable();

	Update receiving results:
	void bt_updata_fix_rx_result()

struct link_fix_rx_result {
    u32 rx_err_b; //err bit received
    u32 rx_sum_b; //Correct bit received
    u32 rx_perr_p; //Crc error packet number received
    u32 rx_herr_p; //Number of error packets other than crc received
    u32 rx_invail_p; //The number of packets received with too many crc error bits will be discarded and not counted in the err bit.
};

*/

/*----------------------------------------------------------------------------*/
void bt_fix_txrx_api(u8 mode, u8 *mac_addr, u8 fre, u8 packet_type, u16 payload)
{
    bt_dut_api(0);
    local_irq_disable();
    link_fix_txrx_disable();
    if (mode) {
        link_fix_rx_enable(mac_addr, fre, packet_type, 0xffff);
    } else {
        link_fix_tx_enable(mac_addr, fre, packet_type, 0xffff);
    }
    local_irq_enable();
}


void bt_updata_fix_rx_result()
{
    struct link_fix_rx_result fix_rx_result;
    link_fix_rx_update_result(&fix_rx_result);
    printf("err_b:%d sum_b:%d perr:%d herr_b:%d invaile:%d  \n",
           fix_rx_result.rx_err_b,
           fix_rx_result.rx_sum_b,
           fix_rx_result.rx_perr_p,
           fix_rx_result.rx_herr_p,
           fix_rx_result.rx_invail_p
          );
}


extern void ble_fix_fre_api();
/*----------------------------------------------------------------------------*/
/**@brief Bluetooth mass production serial port control processing
   @param
   @return
   @note The following is a simple example demo of Bluetooth being controlled through the serial port for mass production testing.
			 For the command format, you can view the <<Jerry Bluetooth serial port mass production control.pdf>> document command,
			 Customers can add and modify as needed
			 You need to open the code process in uart_bt_product.c or debug the serial port sending and receiving by yourself.


*/
/*----------------------------------------------------------------------------*/

#if 0
#include"asm/uart_dev.h"
#define  UART_HEAD  0x12345678


#define  GET_BT_ADDR     0x01 //Get the Bluetooth address of the small machine
#define  SET_BT_ADDR     0x02 //Set the Bluetooth address of the small machine
#define  SET_DUT         0x03 //Set the small computer into dut mode, which can be linked to the instrument to test performance
#define  SET_BREDR_FRE   0x04 //Set the small machine to enter bredr fixed frequency
#define  SET_BLE_FRE     0x05 //Set the small machine to enter BLE fixed frequency
#define  SAVE_OFFSET     0x06 //Update and save the frequency offset of the small computer. Make sure that the tested frequency offset has no problem and can be saved.
#define  UPDATA_OFFSET   0x07 //Update frequency offset of small machine
#define  SET_RESET       0x08 //Small computer reset


static  uart_bus_t *product_uart_bus;
void set_bt_uart_bus(uart_bus_t *uart_bus)
{
    product_uart_bus = uart_bus;
}

u16 bt_product_checksum(u8 *data, u16 len)
{
    u16 sum = 0;
    u16 i ;
    for (i = 0; i < len; i++) {
        sum += data[i];
    }
    return sum;
}

void bt_product_get_addr(u8 cmd, u8 *addr)
{
    u16 sum = 0;
    u8 return_data[20];

    return_data[0] = (u8)(UART_HEAD >> 24);
    return_data[1] = (u8)(UART_HEAD >> 16);
    return_data[2] = (u8)(UART_HEAD >> 8);
    return_data[3] = (u8)UART_HEAD;

    return_data[4] = 7;   //len
    return_data[5] = cmd; //cmd

    memcpy(&return_data[6], addr, 6);
    sum = bt_product_checksum(return_data, 11);

    return_data[12] = sum >> 8;
    return_data[13] = sum;

    if (product_uart_bus) {
        product_uart_bus->write(return_data, 14);
    }
}

void bt_product_set_addr(u8 cmd, u8 *addr)
{
    u16 sum = 0;
    u8 return_data[20];

    /*put_buf(addr,6); */

////Set the address again, and then restart search discovery, etc.
    bt_update_mac_addr(addr);
#if TCFG_USER_TWS_ENABLE
    extern 	void tws_cancle_all_noconn();
    tws_cancle_all_noconn() ;
#else
    sys_timer_del(app_var.auto_stop_page_scan_timer);
    extern void bredr_close_all_scan();
    bredr_close_all_scan();
#endif

#if TCFG_USER_BLE_ENABLE
    bt_ble_adv_enable(0);
#endif
    lmp_hci_write_local_address(addr);

    user_send_cmd_prepare(USER_CTRL_WRITE_SCAN_ENABLE, 0, NULL);
    user_send_cmd_prepare(USER_CTRL_WRITE_CONN_ENABLE, 0, NULL);

    return_data[0] = (u8)(UART_HEAD >> 24);
    return_data[1] = (u8)(UART_HEAD >> 16);
    return_data[2] = (u8)(UART_HEAD >> 8);
    return_data[3] = (u8)UART_HEAD;

    return_data[4] = 1;   //len
    return_data[5] = cmd; //cmd

    sum = bt_product_checksum(return_data, 6);
    return_data[6] = sum >> 8;
    return_data[7] = sum;

    //// Update protocol stack address
    if (product_uart_bus) {
        product_uart_bus->write(return_data, 8);
    }
}

void bt_product_save_offset(u8 cmd, u8 *data)
{
    u32 offset = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
    u16 sum = 0;
    u8 return_data[20];

    printf("%d \n", offset);

    bt_osc_offset_ext_save(offset);

    return_data[0] = (u8)(UART_HEAD >> 24);
    return_data[1] = (u8)(UART_HEAD >> 16);
    return_data[2] = (u8)(UART_HEAD >> 8);
    return_data[3] = (u8)UART_HEAD;

    return_data[4] = 1;    //len
    return_data[5] = cmd; //cmd

    sum = bt_product_checksum(return_data, 6);
    return_data[6] = sum >> 8;
    return_data[7] = sum;

    if (product_uart_bus) {
        product_uart_bus->write(return_data, 8);
    }
}


void bt_product_updata_offset(u8 cmd, u8 *data)
{
    u32 offset = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
    u16 sum = 0;
    u8 return_data[20];

    printf("%d \n", offset);

    bt_osc_offset_ext_updata(offset);

    return_data[0] = (u8)(UART_HEAD >> 24);
    return_data[1] = (u8)(UART_HEAD >> 16);
    return_data[2] = (u8)(UART_HEAD >> 8);
    return_data[3] = (u8)UART_HEAD;

    return_data[4] = 1;    //len
    return_data[5] = cmd; //cmd

    sum = bt_product_checksum(return_data, 6);
    return_data[6] = sum >> 8;
    return_data[7] = sum;

    if (product_uart_bus) {
        product_uart_bus->write(return_data, 8);
    }
}

void bt_product_test_uart(u8 *data, u8 len)
{
    u32 head = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];

    /*y_printf(" head %x \n",head); */

    if (head != UART_HEAD) {
        return;
    }

    u8 param_len = data[4];
    u8 cmd  = data[5];
    u16 checksum = data[4 + 1 + param_len] << 8 | data[4 + 1 + param_len + 1];
    u16 checksum1 = bt_product_checksum(data, 4 + 1 + param_len);

    /*y_printf(" param_len=%d cmd=%x %x %x\n",param_len,cmd,checksum,checksum1); */

    switch (cmd) {
    case GET_BT_ADDR:
        printf("  GET_BT_ADDR  \n");
        bt_product_get_addr(cmd, bt_get_mac_addr());
        break;
    case SET_BT_ADDR:
        printf("  SET_BT_ADDR  \n");
        bt_product_set_addr(cmd, &data[6]);
        break;
    case SET_DUT:
        printf("  SET_DUT  \n");
        bredr_set_dut_enble(1, 0);
        break;
    case SET_BREDR_FRE:
        printf("  SET_BREDR_FRE  \n");
        bt_fix_fre_api(0);
        break;
    case SET_BLE_FRE:
        printf("  SET_BLE_FRE  \n");
        ble_fix_fre_api();
        break;
    case SAVE_OFFSET:
        printf("  SET_OFFSET  \n");
        bt_product_save_offset(cmd, &data[6]);
        break;
    case UPDATA_OFFSET:
        printf("  UPDATA_OFFSET  \n");
        bt_product_updata_offset(cmd, &data[6]);
        break;
    case SET_RESET:
        printf("  SET_RESET  \n");
        cpu_reset();
        break;
    }
}
#endif
#endif
