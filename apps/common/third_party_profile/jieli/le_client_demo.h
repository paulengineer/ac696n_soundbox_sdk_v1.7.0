// binary representation
// attribute size in bytes (16), flags(16), handle (16), uuid (16/128), value(...)
#ifndef _LE_CLIENT_DEMO_H
#define _LE_CLIENT_DEMO_H

#include <stdint.h>
#include "btstack/le/att.h"

//Search for matching connection methods
typedef enum {
    CLI_CREAT_BY_ADDRESS = 0,//Create a connection at the specified address
    CLI_CREAT_BY_NAME,//Create a connection by specifying the device name
    CLI_CREAT_BY_TAG,//Match manufacturer ID to create connection
} cli_creat_mode_e;

//host events
typedef enum {
    CLI_EVENT_MATCH_DEV = 1,//Matching device found
    CLI_EVENT_CONNECTED, //Device connection successful
    CLI_EVENT_DISCONNECT,//Device disconnected
    CLI_EVENT_MATCH_UUID,//Search matching uuid
    CLI_EVENT_SEARCH_PROFILE_COMPLETE, //Search profile service ends
} le_client_event_e;


typedef struct {
    //Service 16bit uuid, non-0 represents uuid16 format, 0--represents uuid128 format, services_uuid128
    u16 services_uuid16;
    //Service 16bit uuid, non-0 represents uuid16 format, 0--represents uuid128 format, characteristic_uuid128
    u16 characteristic_uuid16;
    u8  services_uuid128[16];
    u8  characteristic_uuid128[16];
    u16 opt_type; //property
    u8 read_long_enable: 1; //In
    u8 read_report_reference: 1; //In
    u8 res_bits: 6; //
} target_uuid_t;

//Search handle for operation records
#define OPT_HANDLE_MAX   16
typedef struct {
    //matching uuid
    target_uuid_t *search_uuid;
    //Operable handle
    u16 value_handle;
} opt_handle_t;

//Maximum number of matching devices
#define CLIENT_MATCH_CONN_MAX    3

typedef struct {
    u8 create_conn_mode;   //Cli creat mode e
    u8 bonding_flag;       //It will be bound after connection. The default is quick connection and no device search.
    u8 compare_data_len;   //Match message length
    const u8 *compare_data;//Matching information, if it is address content, from high to low
} client_match_cfg_t;


typedef struct {
    //Search for matching information
    const client_match_cfg_t *match_dev_cfg[CLIENT_MATCH_CONN_MAX];
    //Encryption security configuration 0 or 1
    u8 security_en;
    //Number of search services
    u8 search_uuid_cnt; // <= OPT_HANDLE_MAX
    //Search service
    const target_uuid_t *search_uuid_table;
    //The callback handles the received notify or indicate data
    void (*report_data_callback)(att_data_report_t *data_report, target_uuid_t *search_uuid);
    //Host event callback processing
    void (*event_callback)(le_client_event_e event, u8 *packet, int size);
} client_conn_cfg_t;

//Clear binding pairing information
void client_clear_bonding_info(void);
void client_send_conn_param_update(void);
void ble_module_enable(u8 en);
struct ble_client_operation_t *ble_get_client_operation_table(void);
void bt_ble_init(void);
void bt_ble_adv_enable(u8 enable);

#endif
