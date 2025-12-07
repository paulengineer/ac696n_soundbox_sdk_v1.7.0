/*********************************************************************************************
    *   Filename        : ble_api.h

    *   Description     :

    *   Author          : mx

    *   Email           : lmx@zh-jieli.com

    *   Last modifiled  : 2020-07-01 16:36

    *   Copyright:(c)JIELI  2011-2020  @ , All Rights Reserved.
*********************************************************************************************/
#ifndef __BLE_API_H__
#define __BLE_API_H__


#include "typedef.h"
#include "btstack/btstack_typedef.h"


///***Note: The enumeration of this file is closely related to library compilation, and is mainly provided for users to call. Users cannot add values ​​in between themselves. */
////----user (command) codes----////

/**
 * @brief hci connection handle type
 */

typedef enum {
    /*
     */
    BLE_CMD_ADV_ENABLE  = 1,
    BLE_CMD_ADV_PARAM,
    BLE_CMD_ADV_DATA,
    BLE_CMD_RSP_DATA,
    BLE_CMD_DISCONNECT,
    BLE_CMD_REGIEST_THREAD,
    BLE_CMD_ATT_SEND_INIT,
    BLE_CMD_ATT_MTU_SIZE,
    BLE_CMD_ATT_VAILD_LEN,
    BLE_CMD_ATT_SEND_DATA,
    BLE_CMD_REQ_CONN_PARAM_UPDATE,

    BLE_CMD_SCAN_ENABLE,
    BLE_CMD_SCAN_PARAM,
    BLE_CMD_STACK_EXIT,
    BLE_CMD_CREATE_CONN,
    BLE_CMD_CREATE_CONN_CANCEL,

    BLE_CMD_ADV_PARAM_EXT,
    BLE_CMD_SEND_TEST_KEY_NUM,
    BLE_CMD_LATENCY_HOLD_CNT,
    BLE_CMD_SET_DATA_LENGTH,
    BLE_CMD_SET_HCI_CFG,
    BLE_CMD_SCAN_ENABLE2,
    BLE_CMD_ATT_SERVER_REQ_RESUME,

    //MULTI API, multi-machine interface
    BLE_CMD_MULTI_ATT_SEND_INIT,
    BLE_CMD_MULTI_ATT_SET_CONN_HANDLE,
    BLE_CMD_MULTI_ATT_SEND_DATA,
    BLE_CMD_MULTI_ATT_MTU_SIZE,
    BLE_CMD_MULTI_ATT_VAILD_LEN,

    //< ble5
    BLE_CMD_EXT_ADV_PARAM = 0x40,
    BLE_CMD_EXT_ADV_DATA,
    BLE_CMD_EXT_RSP_DATA,
    BLE_CMD_EXT_ADV_ENABLE,
    BLE_CMD_SET_PHY,
    BLE_CMD_EXT_SCAN_PARAM,
    BLE_CMD_EXT_SCAN_ENABLE,
    BLE_CMD_EXT_CREATE_CONN,
    BLE_CMD_PERIODIC_ADV_PARAM,
    BLE_CMD_PERIODIC_ADV_DATA,
    BLE_CMD_PERIODIC_ADV_ENABLE,
    BLE_CMD_PERIODIC_ADV_CREAT_SYNC,

    //client
    BLE_CMD_SEARCH_PROFILE = 0x80,
    BLE_CMD_WRITE_CCC,
    BLE_CMD_ONNN_PARAM_UPDATA,
} ble_cmd_type_e;

typedef enum {
    BLE_CMD_RET_SUCESS =  0, //Executed successfully
    BLE_CMD_RET_BUSY = -100, //Command processing busy
    BLE_CMD_PARAM_OVERFLOW,  //Transfer overflow
    BLE_CMD_OPT_FAIL,        //Operation failed
    BLE_BUFFER_FULL,         //cache full
    BLE_BUFFER_ERROR,        //Cache error
    BLE_CMD_PARAM_ERROR,     //Error in passing parameters
    BLE_CMD_STACK_NOT_RUN,   //The protocol stack is not running
    BLE_CMD_CCC_FAIL,        //Notification is not enabled, causing notify or indicate to fail to be sent.
} ble_cmd_ret_e;

//--------------------------------------------
ble_cmd_ret_e ble_user_cmd_prepare(ble_cmd_type_e cmd, int argc, ...);

struct conn_update_param_t {
    u16 interval_min;  //(unit:0.625ms)
    u16 interval_max;  //(unit:0.625ms)
    u16 latency;       //(unit: interval)
    u16 timeout;       //(unit:10ms)
};

typedef enum {
    PFL_SERVER_UUID16 = 1, //Specify 16bit UUID search method
    PFL_SERVER_UUID128,    //Specify 128bit UUID search method
    PFL_SERVER_ALL,        //Search all uuid
} search_profile_type_e;


//------
struct create_conn_param_t {
    u16 conn_interval;        //0--public address,1--random address
    u16 conn_latency;         //(unit: interval)
    u16 supervision_timeout;  //(unit:10ms)
    u8 peer_address_type;     //0--public address,1--random address
    u8 peer_address[6];
} _GNU_PACKED_;

typedef struct {
    u8   event_type;    //0--ADV_IND,1--ADV_DIRECT_IND,2--ADV_SCAN_IND,3--ADV_NONCONN_IND,4--SCAN_RSP
    u8   address_type;  //0--public address,1--random address
    u8   address[6];    //peer_address
    s8   rssi;          //range:-127 ~128 dbm
    u8   length;        //Broadcast packet length
    u8   data[0];       //Broadcast packet content
} adv_report_t;

typedef struct {
    //base info
    u8   type;       //< See <btstack/hci_cmds.h> SM_...
    u8   size;
    u16  con_handle; //connection 's handle, >0
    u8   addr_type;  //0--public address,1--random address
    u8   address[6];
    //extend info
    u8   data[4];
} sm_just_event_t;

//BLE_CMD_SET_HCI_CFG
typedef enum {
    HCI_CFG_OWN_ADDRESS_TYPE =  0, //
    HCI_CFG_ADV_FILTER_POLICY, //
    HCI_CFG_SCAN_FILTER_POLICY, //
    HCI_CFG_INITIATOR_FILTER_POLICY, //
    //add here
} hci_cfg_par_e;

typedef enum {
    REMOTE_TYPE_UNKNOWN  = 0,//Not queried or the queried party did not respond.
    REMOTE_TYPE_ANDROID,
    REMOTE_TYPE_IOS,
} remote_type_e;

//-----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------

/**********************************************************************************
   @function gatt client role initialization
   @return
 *********************************************************************************/
void gatt_client_init(void);

/**********************************************************************************
   @function registers gatt client role, event callback processing
   @param [in] handler event handling function
   @return
 *********************************************************************************/
void gatt_client_register_packet_handler(btstack_packet_handler_t handler);

/**********************************************************************************
   @function initializes the pairing table
   @param [in]
   @return
   note: Initialize once after power-on
 *********************************************************************************/
void le_device_db_init(void);

/**********************************************************************************
   @function register passkey input callback
   @param [in]
   @return
 *********************************************************************************/
void reset_PK_cb_register(void (*reset_pk)(u32 *));

/**********************************************************************************
   @function sets the Bluetooth public address of ble
   @param [in] addr
   @return 0--success, non-0--fail
   note: You can select the address type by configuring the interface ble_op_set_own_address_type
   note: Modifying the address must take effect when ble is not working (no scan, no adv, not connected)
 *********************************************************************************/
int le_controller_set_mac(void *addr);

/**********************************************************************************
   @function Get the Bluetooth public address of ble
   @param [out] addr
   @return 0--success, non-0--fail
 *********************************************************************************/
int le_controller_get_mac(void *addr);

/**********************************************************************************
   @function initializes the Bluetooth random address of ble
   @param [in] addr
   @return 0--success, non-0--fail
   note: You can select the address type by configuring the interface ble_op_set_own_address_type
   note: Modifying the address must take effect when ble is not working (no scan, no adv, not connected)
 *********************************************************************************/
int le_controller_set_random_mac(void *addr);

/**********************************************************************************
   @function Get the Bluetooth random address of ble
   @param [out] addr
   @return 0--success, non-0--fail
 *********************************************************************************/
int le_controller_get_random_mac(void *addr);

/**********************************************************************************
   @function configure protocol stack GATT role processing, default server
   @param [in] role 0--server, or 1--client,or 2--server+client
   @return
 *********************************************************************************/
void ble_stack_gatt_role(u8 role);

/**********************************************************************************
   @function client initialized after connection
   @param [in] handle connection con_handle, range: >0
   @param [in] buffer configuration cache address
   @param [in] buffer_size cache size
   @return
 *********************************************************************************/
void user_client_init(u16 handle, u8 *buffer, u16 buffer_size);

/**********************************************************************************
   @function Gets the signal strength of the other party on the link
   @param [in] con_handle connection handle, range: >0
   @return rssi intensity, range:-127 ~128 dbm
 *********************************************************************************/
s8 ble_vendor_get_peer_rssi(u16 conn_handle);

/**********************************************************************************
   @function enables period interval event reporting
   @param [in] con_handle connection handle, range: >0
   @param [in] enable 1 or 0
   @return true or false
 *********************************************************************************/
bool ble_vendor_interval_event_enable(u16 conn_handle, int enable);


/**********************************************************************************
   @function Configure the default MTU size of the protocol stack ATT
   @param [in] mtu_size, range: 23~517
   @return configured mtu_size value
 *********************************************************************************/
u16 ble_vendor_set_default_att_mtu(u16 mtu_size);

/**********************************************************************************
   @function sets search end
   @param [in]
   @return
 *********************************************************************************/
void user_client_set_search_complete(void);

/**********************************************************************************
   @function provides the type address corresponding to the generated ble
   @param [out] address
   @param [in] type
   1--STATIC_DEVICE_ADDR
   2--NON_RESOLVABLE_PRIVATE_ADDR
   3--RESOLVABLE_PRIVATE_ADDR
   @return
 *********************************************************************************/
void ble_vendor_address_generate(u8 *address, u8 type);

/**********************************************************************************
   @function generates the unique corresponding ble address based on the provided edr address
   @param [out] ble_address
   @param [in] edr_address
   @return
 *********************************************************************************/
void lib_make_ble_address(u8 *ble_address, u8 *edr_address);

/**********************************************************************************
   @function configures the address type of the device, the default is 0--public address
   @param [in] address_type Range: 0x00 to 0x03
   @return see ble_cmd_ret_e
   !!!Note: When setting, it must be configured before setting broadcast parameters or scanning parameters or creating connection parameters.
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_own_address_type(u8 address_type) */
#define ble_op_set_own_address_type(address_type)     \
	ble_user_cmd_prepare(BLE_CMD_SET_HCI_CFG, 2,HCI_CFG_OWN_ADDRESS_TYPE,(int)address_type)

/**********************************************************************************
   @function switches BLE broadcast on and off, !!!Note: You must configure the broadcast parameters before turning on broadcast.
   @param [in] enable 0 or 1
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_adv_enable(int enable) */
#define ble_op_adv_enable(enable)     \
	ble_user_cmd_prepare(BLE_CMD_ADV_ENABLE, 1, (int)enable)

/**********************************************************************************
   @function configure adv filter policy, default 0
   @param [in] type Range: 0x00 to 0x03
   @return see ble_cmd_ret_e
   !!!Note: When setting, it must be configured before setting broadcast parameters.
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_adv_filter_policy(u8 type) */
#define ble_op_set_adv_filter_policy(type)     \
	ble_user_cmd_prepare(BLE_CMD_SET_HCI_CFG, 2,HCI_CFG_ADV_FILTER_POLICY,type)

/**********************************************************************************

   @function Configure broadcast parameters,!!! Note: Broadcast must be turned off when setting
   @param [in] adv_interval broadcast period, Range: 0x0020 to 0x4000 (unit: 0.625ms)
   @param [in] adv_type broadcast type, Range: 0x00 to 0x04
   @param [in] adv_channel broadcast type channel, range:Range: 0x01 to 0x07
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_adv_param(u16 adv_interval,u8 adv_type) */
#define ble_op_set_adv_param(adv_interval,adv_type,adv_channel)     \
	ble_user_cmd_prepare(BLE_CMD_ADV_PARAM, 3, (int)adv_interval, (int)adv_type, (int)adv_channel)


/**********************************************************************************
   @function Configure broadcast parameters,!!! Note: Broadcast must be turned off when setting
   @param [in] adv_interval broadcast period, Range: 0x0020 to 0x4000 (unit: 0.625ms)
   @param [in] adv_type broadcast type, Range: 0x00 to 0x04
   @param [in] adv_channel broadcast type channel, range:Range: 0x01 to 0x07
   @param [in] peer_info (global variable address), when directed broadcast, fill in the address information of the other party.
                                peer_info[0]--address type range 0~1, peer_info[1~7]--address content
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_adv_param_ext(u16 adv_interval,u8 adv_type,u8 adv_channel,const u8 *peer_info) */
#define ble_op_set_adv_param_ext(adv_interval,adv_type,adv_channel,peer_info)     \
	ble_user_cmd_prepare(BLE_CMD_ADV_PARAM_EXT, 4, (int)adv_interval, (int)adv_type, (int)adv_channel, (void*)peer_info)


/**********************************************************************************

   @function configures broadcast Advertising Data content,!!! Note: Broadcasting must be turned off when setting
   @param [in] adv_len adv packet length, Range: 0x00 to 0x1f
   @param [in] adv_data (global variable address), adv packet address
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_adv_data(u8 adv_len,const *u8 adv_data) */
#define ble_op_set_adv_data(adv_len,adv_data)     \
	ble_user_cmd_prepare(BLE_CMD_ADV_DATA, 2, (int)adv_len, (void*)adv_data)


/**********************************************************************************

   @function Configure broadcast Scan Response Data content,!!! Note: Broadcast must be turned off when setting
   @param [in] rsp_len rsp packet length, Range: 0x00 to 0x1f
   @param [in] rsp_data (global variable address), rsp packet address
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_rsp_data(u8 rsp_len,const *u8 rsp_data) */
#define ble_op_set_rsp_data(rsp_len,rsp_data)     \
	ble_user_cmd_prepare(BLE_CMD_RSP_DATA, 2, (int)rsp_len, (void*)rsp_data)


/**********************************************************************************

   @function requests to disconnect ble connection
   @param [in] con_handle connection handle, range: >0
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_disconnect(u16 con_handle) */
#define ble_op_disconnect(con_handle)     \
	ble_user_cmd_prepare(BLE_CMD_DISCONNECT, 1, (int)con_handle)

/**********************************************************************************

   @function configures the RAM size of the ATT sending module
   @param [in] con_handle connection con_handle, range: >0
   @param [in] att_ram_addr Pass in the ATT sending module ram address, the address is aligned by 4 bytes
   @param [in] att_ram_size Pass in the ATT sending module ram size
   @param [in] att_payload_size The maximum length of the payload sent in the ATT packet <= MTU, range: 20 to MTU size
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_att_send_init(u16 con_handle,u8 *att_ram_addr,int att_ram_size,int att_payload_size) */
#define ble_op_att_send_init(con_handle,att_ram_addr,att_ram_size,att_payload_size)     \
	ble_user_cmd_prepare(BLE_CMD_ATT_SEND_INIT, 4, con_handle,att_ram_addr,att_ram_size,att_payload_size)


/**********************************************************************************

   @function MULTI API: Configure ATT sending module initialization
   @param [in] att_ram_addr Pass in the ATT sending module ram address, the address is aligned by 4 bytes
   @param [in] att_ram_size Pass in the ATT sending module ram size
   @param [in] att_payload_size The maximum length of the payload sent in the ATT packet <= MTU, range: 20 to MTU size
   @return see ble_cmd_ret_e
   note: For multi-machine processing, you only need to initialize it once.
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_multi_att_send_init(u8 *att_ram_addr,int att_ram_size,int att_payload_size) */
#define ble_op_multi_att_send_init(att_ram_addr,att_ram_size,att_payload_size)     \
	ble_user_cmd_prepare(BLE_CMD_MULTI_ATT_SEND_INIT, 3, att_ram_addr,att_ram_size,att_payload_size)


/**********************************************************************************

   @function MULTI API: configure ATT connection handle
   @param [in] con_handle connection con_handle, range: >0
   @param [in] handle_index range:0~7 //Hanlde id of multiple connections
   @param [in] role range:0-slave,1-master
   @return see ble_cmd_ret_e
   note:Multiple machine processing
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_multi_att_send_conn_handle(u16 con_handle,int handle_index,int role) */
#define ble_op_multi_att_send_conn_handle(con_handle,handle_index,role)     \
	ble_user_cmd_prepare(BLE_CMD_MULTI_ATT_SET_CONN_HANDLE, 3, con_handle,handle_index,role)

/**********************************************************************************

   @function Configure the size of the locally sendable MTU according to the receiving MTU size of the other party.
   @param [in]mtu The size of the other party’s mtu payload
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_att_set_send_mtu(u16 mtu) */
#define ble_op_att_set_send_mtu(mtu)     \
	ble_user_cmd_prepare(BLE_CMD_ATT_MTU_SIZE, 1, mtu);


/**********************************************************************************

   @function MULTI API: Configure the locally sendable MTU size based on the receiving MTU size of the other party.
   @param [in] con_handle connection con_handle, range: >0
   @param [in] mtu The size of the other party’s mtu payload
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
   note:Multiple machine processing
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_multi_att_set_send_mtu(u16 con_handle,u16 mtu) */
#define ble_op_multi_att_set_send_mtu(con_handle,mtu)     \
	ble_user_cmd_prepare(BLE_CMD_MULTI_ATT_MTU_SIZE, 2, con_handle,mtu);


/**********************************************************************************

   @function Gets the ATT sending module, the length of data that can be written in cbuffer
   @param [out] remain_size_ptr Output the writable length value
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_att_get_remain(int *remain_size_ptr) */
#define ble_op_att_get_remain(remain_size_ptr)     \
	ble_user_cmd_prepare(BLE_CMD_ATT_VAILD_LEN, 1, remain_size_ptr)

/**********************************************************************************

   @function MULTI API: Get the ATT sending module, the length of data that can be written in cbuffer
   @param [in] con_handle connection con_handle, range: >0
   @param [out] remain_size_ptr Output the writable length value
   @return see ble_cmd_ret_e
   note:Multiple machine processing
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_multi_att_get_remain(u16 con_handle,int *remain_size_ptr) */
#define ble_op_multi_att_get_remain(con_handle,remain_size_ptr)     \
	ble_user_cmd_prepare(BLE_CMD_MULTI_ATT_VAILD_LEN, 2,con_handle, remain_size_ptr)

/**********************************************************************************

   @function ATT operation handle sends data
   @param [in] att_handle att fuck handle
   @param [in] data data address
   @param [in] len data length <= cbuffer writable length
   @param [in] att_op_type see att_op_type_e (att.h)
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_att_send_data(u16 att_handle,u8 *data,u16 len, att_op_type_e att_op_type) */
#define ble_op_att_send_data(att_handle,data,len,att_op_type)     \
	ble_user_cmd_prepare(BLE_CMD_ATT_SEND_DATA, 4, att_handle, data, len, att_op_type)


/**********************************************************************************

   @function MULTI API: ATT operation handle sends data
   @param [in] con_handle connection con_handle, range: >0
   @param [in] att_handle att fuck handle
   @param [in] data data address
   @param [in] len data length <= cbuffer writable length
   @param [in] att_op_type see att_op_type_e (att.h)
   @return see ble_cmd_ret_e
   note:Multiple machine processing
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_multi_att_send_data(u16 con_handle,u16 att_handle,u8 *data,u16 len, att_op_type_e att_op_type) */
#define ble_op_multi_att_send_data(con_handle,att_handle,data,len,att_op_type)     \
	ble_user_cmd_prepare(BLE_CMD_MULTI_ATT_SEND_DATA, 5, con_handle,att_handle, data, len, att_op_type)



/**********************************************************************************

   @function requests to update connection parameters
   @param [in] con_handle connection con_handle, range: >0
   @param [in] con_param (global variable address), connection parameter
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_conn_param_request(u16 con_handle,const struct conn_update_param_t *con_param) */
#define ble_op_conn_param_request(con_handle,con_param)     \
	ble_user_cmd_prepare(BLE_CMD_REQ_CONN_PARAM_UPDATE, 2, con_handle, (void*)con_param)

/**********************************************************************************

   @function  initiate data length exchange
   @param [in] tx_octets
   @param [in] tx_time
   @param [in]
   @param [in]
   @return    see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_data_length(u16 con_handle,u16 tx_octets,u16 tx_time) */
#define ble_op_set_data_length(con_handle,tx_octets,tx_time)     \
	ble_user_cmd_prepare(BLE_CMD_SET_DATA_LENGTH, 3, con_handle, tx_octets, tx_time)


/**********************************************************************************

   @function ble5.0 configure broadcast parameters
   @param [in] param broadcast parameter
   @param [in] param_len parameter length
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_ext_adv_param(u8 *param,u16 param_len) */
#define ble_op_set_ext_adv_param(param,param_len)     \
	ble_user_cmd_prepare(BLE_CMD_EXT_ADV_PARAM, 2, param, param_len)

/**********************************************************************************

   @function ble5.0 configure adv packet
   @param [in]data data packet content
   @param [in]data_len data packet length
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_ext_adv_data(u8 *data,u16 data_len) */
#define ble_op_set_ext_adv_data(data,data_len)     \
	ble_user_cmd_prepare(BLE_CMD_EXT_ADV_DATA, 2, data, data_len)


/**********************************************************************************

   @function ble5.0 configure respond packet
   @param [in]data data packet content
   @param [in]data_len data packet length
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_ext_rsp_data(u8 *data,u16 data_len) */
#define ble_op_set_ext_rsp_data(data,data_len)     \
	ble_user_cmd_prepare(BLE_CMD_EXT_RSP_DATA, 2, data, data_len)



/**********************************************************************************

   @function ble5.0 switch broadcast
   @param [in] cmd command information
   @param [in] cmd_len command length
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_ext_adv_enable(u8 *cmd,u16 cmd_le) */
#define ble_op_set_ext_adv_enable(cmd,len)     \
	ble_user_cmd_prepare(BLE_CMD_EXT_ADV_ENABLE, 2, cmd, cmd_len)


/**********************************************************************************

   @function ble5.0 configure phy
   @param [in]con_handle connection con_handle,range:>0
   @param [in]all_phys
   @param [in]tx_phy
   @param [in]rx_phy
   @param [in]phy_options
   @return    see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_ext_phy(u16 con_handle,u16 all_phys,u16 tx_phy,u16 rx_phy,u16 phy_options) */
#define ble_op_set_ext_phy(con_handle,all_phys,tx_phy,rx_phy,phy_options)     \
    ble_user_cmd_prepare(BLE_CMD_SET_PHY, 5, con_handle, all_phys, tx_phy, rx_phy, phy_options)


/**********************************************************************************

   @function ble5.0 configures host scan parameters
   @param [in]param parameter content
   @param [in]param_len parameter length
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_ext_scan_param(u8 *param,u16 param_le) */
#define ble_op_set_ext_scan_param(param,param_len)     \
        ble_user_cmd_prepare(BLE_CMD_EXT_SCAN_PARAM, 2, param, param_len)


/**********************************************************************************

   @function ble5.0 configures the host scan switch
   @param [in] cmd command information
   @param [in] cmd_len command length
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_ext_scan_enable(u8 *cmd,u16 cmd_le) */
#define ble_op_ext_scan_enable(cmd,cmd_len)     \
        ble_user_cmd_prepare(BLE_CMD_EXT_SCAN_ENABLE, 2, cmd, cmd_len)


/**********************************************************************************

   @function ble5.0 configuration host creation connection monitoring
   @param [in]conn_param connection parameter information
   @param [in]param_len parameter length
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_ext_create_conn(u8 *conn_param,u16 param_len_len) */
#define ble_op_ext_create_conn(conn_param,param_len)     \
    ble_user_cmd_prepare(BLE_CMD_EXT_CREATE_CONN, 2, conn_param, param_len)


/**********************************************************************************

   @function ignores the number of times latency is entered. !!!Note: Keep the device from entering latency mode to speed up response, but it will consume power
   @param [in] con_handle connection con_handle, range: >0
   @param [in] skip_interval Number of ignored intervals
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_latency_skip(u16 con_handle,u16 skip_interval) */
#define ble_op_latency_skip(con_handle,skip_interval)     \
	ble_user_cmd_prepare(BLE_CMD_LATENCY_HOLD_CNT, 2, con_handle, skip_interval)

/**********************************************************************************

   @function test box recognition key test
   @param [in] con_handle connection con_handle, range: >0
   @param [in] key_num key
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_test_key_num(u16 con_handle,u8 key_num) */
#define ble_op_test_key_num(con_handle,key_num)     \
	ble_user_cmd_prepare(BLE_CMD_SEND_TEST_KEY_NUM, 2, con_handle, key_num)

/**********************************************************************************

   @function exit ble protocol stack
   @param [in] control: 0--Exit stack (default), 1--Exit stack + controller
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_stack_exit(u8 control) */
#define ble_op_stack_exit(control)     \
	ble_user_cmd_prepare(BLE_CMD_STACK_EXIT, 1, control)

/**********************************************************************************

   @function mounts the protocol stack thread call
   @param [in] thread_callback callback function
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_regist_thread_call(void (*thread_callback)(void)) */
#define ble_op_regist_thread_call(thread_callback)     \
	ble_user_cmd_prepare(BLE_CMD_REGIEST_THREAD, 1, thread_callback)

/**********************************************************************************

   @function
   @param [in]
   @param [in]
   @param [in]
   @param [in]
   @return    see ble_cmd_ret_e
 *********************************************************************************/



/**********************************************************************************

   @function switches BLE search scanning on and off,!!! Note: The search parameters must be configured before starting the search.
   @param [in] enable 0 or 1
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
   note:filter_duplicate default is 1
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_scan_enable(u8 enable) */
#define ble_op_scan_enable(enable)     \
	ble_user_cmd_prepare(BLE_CMD_SCAN_ENABLE, 1, enable)

/**********************************************************************************

   @function switches BLE search scanning on and off,!!! Note: The search parameters must be configured before starting the search.
   @param [in] enable 0 or 1
   @param [in] filter_duplicate 0 or 1
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
   note:filter_duplicate default is 1
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_scan_enable2(u8 enable,u8 filter_duplicate) */
#define ble_op_scan_enable2(enable,filter_duplicate)     \
	ble_user_cmd_prepare(BLE_CMD_SCAN_ENABLE2, 2, enable,filter_duplicate)

/**********************************************************************************
   @function configure scan filter policy, default 0
   @param [in] type Range: 0x00 to 0x03
   @return see ble_cmd_ret_e
   !!!Note: When setting, it must be configured before setting the scan parameter ble_op_set_scan_param
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_scan_filter_policy(u8 type) */
#define ble_op_set_scan_filter_policy(type)     \
	ble_user_cmd_prepare(BLE_CMD_SET_HCI_CFG, 2,HCI_CFG_SCAN_FILTER_POLICY,type)

/**********************************************************************************

   @function configure search parameters
   @param [in] scan_type search type Range: 0x00 to 0x01 (unit: 0.625ms)
   @param [in] scan_interval search period Range: 0x0004 to 0x4000 (unit: 0.625ms) >= scan_window
   @param [in] scan_window search window Range: 0x0004 to 0x4000 (unit: 0.625ms), <= scan_interval
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_scan_param(u8 scan_type,u16 scan_interval,u16 scan_window) */
#define ble_op_set_scan_param(scan_type,scan_interval,scan_window)     \
	ble_user_cmd_prepare(BLE_CMD_SCAN_PARAM, 3, scan_type, scan_interval, scan_window)

/**********************************************************************************
   @function configure creat filter policy, default 0
   @param [in] type Range: 0x00 to 0x03
   @return see ble_cmd_ret_e
   !!!Note: When setting, it must be configured before setting the creation connection parameter ble_op_create_connection
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_set_create_filter_policy(u8 type) */
#define ble_op_set_create_filter_policy(type)     \
	ble_user_cmd_prepare(BLE_CMD_SET_HCI_CFG, 2,HCI_CFG_INITIATOR_FILTER_POLICY,type)

/**********************************************************************************

   @function establishes BLE creation connection monitoring
   @param [in] create_conn_param connection parameter
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_create_connection(struct create_conn_param_t *create_conn_param) */
#define ble_op_create_connection(create_conn_param)     \
	ble_user_cmd_prepare(BLE_CMD_CREATE_CONN, 1, create_conn_param)

/**********************************************************************************

   @function Cancel BLE connection monitoring
   @param [in]
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_create_connection_cancel(void) */
#define ble_op_create_connection_cancel()     \
	ble_user_cmd_prepare(BLE_CMD_CREATE_CONN_CANCEL,0)

/**********************************************************************************

   @function ble Host searches all services
   @param [in]
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_search_profile_all(void) */
#define ble_op_search_profile_all()     \
	ble_user_cmd_prepare(BLE_CMD_SEARCH_PROFILE, 2, PFL_SERVER_ALL, 0)

/**********************************************************************************

   @function ble The host searches for the specified UUID16 service
   @param [in] uuid16 uuid
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_search_profile_uuid16(u16 uuid16) */
#define ble_op_search_profile_uuid16(uuid16)     \
	ble_user_cmd_prepare(BLE_CMD_SEARCH_PROFILE, 2, PFL_SERVER_UUID16, uuid16)

/**********************************************************************************

   @function ble The host searches for the specified UUID128 service
   @param [in] uuid16 uuid128
   @param [in]
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_search_profile_uuid128(const u8 *uuid128_pt) */
#define ble_op_search_profile_uuid128(uuid128_pt)     \
	ble_user_cmd_prepare(BLE_CMD_SEARCH_PROFILE, 2, PFL_SERVER_UUID128, uuid128_pt)

/**********************************************************************************

   @function ble host updates connection parameters
   @param [in] con_handle connection con_handle, range: >0
   @param [in] con_param (global variable address), connection parameter
   @param [in]
   @param [in]
   @return see ble_cmd_ret_e
 *********************************************************************************/
/* ble_cmd_ret_e ble_op_conn_param_update(u16 con_handle,struct conn_update_param_t *con_param) */
#define ble_op_conn_param_update(con_handle,con_param)     \
	ble_user_cmd_prepare(BLE_CMD_ONNN_PARAM_UPDATA, 2, con_handle, con_param)


/**********************************************************************************

   @function
   @param [in]
   @param [in]
   @param [in]
   @param [in]
   @return    see ble_cmd_ret_e
 *********************************************************************************/


/**********************************************************************************

   @function ble slave machine configuration pairing table (can not be set, use sdk default value)
   @param [in] pair_devices_count records paired devices range: 0~10, default 10
               If configured as 0: Pairing table record management is not used and the number of pairs is not limited.
   @param [in] is_allow_cover Whether to allow looping to cover records 1 or 0, default 1
   @param [in]
   @param [in]
   @return true or false
	note: Power on to call the configuration. If the number of configurations is different from before, all pairing table data will be cleared by default.
	note: VM power-off record protection
 *********************************************************************************/
void ble_list_config_reset(u8 pair_devices_count, u8 is_allow_cover);


/**********************************************************************************

   @function configures whether to accept pairing requests from new devices, recorded in the VM (can be left unset, use the SDK default value)
   @param [in] enable Whether to allow looping to overwrite records 1 or 0, default 1
   @param [in]
   @param [in]
   @param [in]
   @return true or false
	note: VM power-off record protection
	note:
 *********************************************************************************/
bool ble_list_pair_accept(u8 enable);

/**********************************************************************************
   @function binds the paired specified device and clears other paired devices
   @param [in] conn_addr The other party’s address is 6 bytes
   @param [in] conn_addr_type The other party’s address type range: 0~1
   @param [in]
   @param [in]
   @return true or false
	note: VM power-off record protection
 *********************************************************************************/
bool ble_list_bonding_remote(u8 *conn_addr, u8 conn_addr_type);


/**********************************************************************************

   @function ble slave clears the pairing table
   @param [in]
   @param [in]
   @return true or false
	note:
 *********************************************************************************/
bool ble_list_clear_all(void);

/**********************************************************************************

   @function ble slave checks whether the connection address is in the paired table
   @param [in] conn_addr The other party’s address is 6 bytes
   @param [in] conn_addr_type The other party’s address type range: 0~1
   @param [in]
   @param [in]
   @return true or false
	note:
 *********************************************************************************/
bool ble_list_check_addr_is_exist(u8 *conn_addr, u8 conn_addr_type);


/**********************************************************************************

   @function ble slave removes the device from the pairing table
   @param [in] conn_addr The other party’s connection address 6 bytes
   @param [in] conn_addr_type The other party’s connection address type range: 0~1
   @param [in]
   @param [in]
   @return true or false
	note:
 *********************************************************************************/
bool ble_list_delete_device(u8 *conn_addr, u8 conn_addr_type);


/**********************************************************************************

   @function ble slave gets the id_address (public address) of the last connected device in the pairing table
   @param [out] id_addr
   @param [in]
   @param [in]
   @return true or false
	note:
 *********************************************************************************/
bool ble_list_get_last_id_addr(u8 *id_addr);


/**********************************************************************************

   @function ble slave obtains the id_address (public address) corresponding to the connection address of the paired device
   @param [in] conn_addr The other party’s connection address 6 bytes
   @param [in] conn_addr_type The other party’s connection address type range: 0~1
   @param [out] id_addr
   @param [in]
   @param [in]
   @return true or false
	note:
 *********************************************************************************/
bool ble_list_get_id_addr(u8 *conn_addr, u8 conn_addr_type, u8 *id_addr);

/**********************************************************************************

   @function ble slave Get the system type of the paired device
   @param [in] conn_addr The other party’s connection address 6 bytes
   @param [in] conn_addr_type The other party’s connection address type range: 0~1
   @param [out] remote_type_e
   @param [in]
   @param [in]
   @return true or false
	note:
 *********************************************************************************/
bool ble_list_get_remote_type(u8 *conn_addr, u8 conn_addr_type, u8 *output_type);

/**********************************************************************************
   @function ble slave: att server actively initiates the request MTU exchange process after connecting
   @param [in] handle connection con_handle, range: >0
   @param [in]
   @param [in]
   @return
 *********************************************************************************/
void att_server_set_exchange_mtu(u16 con_handle);

/**********************************************************************************
   @function ble slave: att server enables flow control function
   @param [in] handle connection con_handle, range: >0
   @param [in] enable: 1 or 0
   @param [in]
   @return
	note: Can be called after Bluetooth initialization
 *********************************************************************************/
void att_server_flow_enable(u8 enable);

/**********************************************************************************
   @function ble slave: att server controls data collection flow control
   @param [in] handle connection con_handle, range: >0
   @param [in] hold_flag:1--Stop sending and receiving data, 0--Start normal sending and receiving data
   @param [in]
   @return
	note: You must first call att_server_flow_enable to enable flow control before the interface can take effect.
 *********************************************************************************/
void att_server_flow_hold(hci_con_handle_t con_handle, u8 hold_flag);

/**********************************************************************************
   @function ble slave: server When pairing and connecting, check the other party’s operating system
   @param [in] handle connection con_handle, range: >0
   @param [in] callback callback after checking
   @param [in]
   @return
	note: Called on the first pairing connection, after the HCI_EVENT_ENCRYPTION_CHANGE event
 *********************************************************************************/
void att_server_set_check_remote(u16 con_handle, void (*callback)(u16 con_handle, remote_type_e remote_type));


/**********************************************************************************
   @function detects whether the att module supports multiple machines
   @param [in] server_max
   @param [in] client_max
   @param [in]
   @return 0--success, non-0--fail
	note:
 *********************************************************************************/
int att_send_check_multi_dev(u8 server_max, u8 client_max);



/**********************************************************************************
   @function can modify the profile of the GATT service
   @param [in] profile_data
   @param [in]
   @param [in]
   @return 0--success, non-0--fail
	note: Modification is called when Bluetooth is not connected.
 *********************************************************************************/
int att_server_change_profile(u8 const *profile_data);





























#endif

