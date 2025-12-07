/*********************************************************************************************
    *  Filename        : btcontroller_modules.h

    *  Description     : Lto Optimize Macro definition

    *  Author          : Bingquan

    *  Email           : bingquan_cai@zh-jieli.com

    *  Last modifiled  : 2018-12-19 16:38

    *  Copyright:(c)JIELI  2011-2017  @ , All Rights Reserved.
*********************************************************************************************/
#ifndef _BTCONTROLLER_MODE_H_
#define _BTCONTROLLER_MODE_H_

/*
The ble test serial port uses the USB port by default. The code must ensure that the USB port is not used elsewhere.
Turn on the test mode, and some functions such as uart0 key are turned off by default. Please see special circumstances.
Handle it yourself

1. When providing laboratory test rf bqb, configure BT_BQB

2. When providing laboratory testing rf fcc, configure BT_FCC

3. If you want to test with fixed frequency, configure BT_FRE frequency point: 2402, the maximum transmit power

4. The performance test is equipped with BT_PER. Just use the instrument to connect directly to the test. After the test is completed
It needs to be reset or powered on to resume the normal process. Without reset or powered on, only one device can be linked.

Mass production test performance can be directly configured with BT_NORMAL and then controlled through an external operation.
Call void bredr_set_dut_enble(u8 en,u8 phone )
en 1: Enable bredr dut test and then you can use instrument link test
phone: 1 can be connected by mobile phone, 0 cannot be connected by mobile phone

If the prototype enters the dut test by pressing buttons and other operations, calling bredr_set_dut_enble enable can be linked to the instrument.
At the same time, call the following function to turn off the headset quick link and turn on the discoverable link.
    tws_cancle_all_noconn();
    user_send_cmd_prepare(USER_CTRL_WRITE_SCAN_ENABLE, 0, NULL);
    user_send_cmd_prepare(USER_CTRL_WRITE_CONN_ENABLE, 0, NULL);


5. You can call the void bt_fix_fre_api() function to implement the classic Bluetooth fixed frequency test, frequency point 2402, maximum transmit power.
The previous state cannot be restored after calling it. It is only used for mass production testing. After testing, it needs to be reset or powered on again!

6. You can call the void ble_fix_fre_api() function to implement the ble fixed frequency test, with the maximum transmit power.

*/

#define BT_NORMAL      0x01
#define BT_BQB         0x02
#define BT_FCC         0x04
#define BT_FRE         0x10
#define BT_PER         0x20


#define CONFIG_BT_MODE             BT_NORMAL

#endif
