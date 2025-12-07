#ifndef __BLE_USER_H__
#define __BLE_USER_H__

#include "typedef.h"

typedef enum {
    BLE_ST_NULL = 0,
    BLE_ST_INIT_OK,             //Protocol stack initialization ok
    BLE_ST_IDLE,                //Turn off broadcast or scan status
    BLE_ST_CONNECT,             //The link has just been connected
    BLE_ST_SEND_DISCONN,        //Send disconnect command and wait for link disconnection
    BLE_ST_DISCONN,             //Link down status
    BLE_ST_CONNECT_FAIL,        //Connection failed

    BLE_ST_ADV = 0x20,          //The device is in broadcasting state
    BLE_ST_NOTIFY_IDICATE,      //The device is connected and is allowed to send data (has been enabled and notified by the host)

    BLE_ST_SCAN = 0x40,             //Device is searching
    BLE_ST_CREATE_CONN,             //Initiate device connection
    BLE_ST_SEND_CREATE_CONN_CANNEL, //Cancel initiated device connection
    BLE_ST_SEARCH_COMPLETE,         //The link is connected, the profile search has been completed, and data operations can be sent.

    BLE_ST_SEND_STACK_EXIT = 0x60,  //Send the exit protocol stack command and wait for completion
    BLE_ST_STACK_EXIT_COMPLETE,     //The protocol stack exited successfully

} ble_state_e;

enum {
    APP_BLE_NO_ERROR = 0,
    APP_BLE_BUFF_FULL,       //If the buffer is full, the currently sent data packet will be discarded.
    APP_BLE_BUFF_ERROR,      //
    APP_BLE_OPERATION_ERROR, //Operation error
    APP_BLE_IS_DISCONN,      //link down
    APP_BLE_NO_WRITE_CCC,    //The host does not have write Client Characteristic Configuration
};

struct BLE_CONFIG_VAR {
    ble_state_e  JL_ble_status;
    struct ble_server_operation_t *rcsp_ble;
};

#endif//__BLE_USER_H__
