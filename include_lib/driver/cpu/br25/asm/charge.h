#ifndef _CHARGE_H_
#define _CHARGE_H_

#include "typedef.h"

/*------Full charging voltage selection 3.869V-4.567V-------*/
#define CHARGE_FULL_V_3869		0
#define CHARGE_FULL_V_3907		1
#define CHARGE_FULL_V_3946		2
#define CHARGE_FULL_V_3985		3
#define CHARGE_FULL_V_4026		4
#define CHARGE_FULL_V_4068		5
#define CHARGE_FULL_V_4122		6
#define CHARGE_FULL_V_4157		7
#define CHARGE_FULL_V_4202		8
#define CHARGE_FULL_V_4249		9
#define CHARGE_FULL_V_4295		10
#define CHARGE_FULL_V_4350		11
#define CHARGE_FULL_V_4398		12
#define CHARGE_FULL_V_4452		13
#define CHARGE_FULL_V_4509		14
#define CHARGE_FULL_V_4567		15
#define CHARGE_FULL_V_MAX       16
/*****************************************/

/*Full charging current selection 2mA-30mA*/
#define CHARGE_FULL_mA_2		0
#define CHARGE_FULL_mA_4		1
#define CHARGE_FULL_mA_6	 	2
#define CHARGE_FULL_mA_10		3
#define CHARGE_FULL_mA_14		4
#define CHARGE_FULL_mA_20		5
#define CHARGE_FULL_mA_24		6
#define CHARGE_FULL_mA_30		7

/*
 	Charging current selection
	Constant current: 20-320mA
*/
#define CHARGE_mA_20			0
#define CHARGE_mA_40			1
#define CHARGE_mA_60			2
#define CHARGE_mA_80			3
#define CHARGE_mA_100			4
#define CHARGE_mA_120			5
#define CHARGE_mA_140			6
#define CHARGE_mA_160			7
#define CHARGE_mA_180			8
#define CHARGE_mA_200			9
#define CHARGE_mA_220			10
#define CHARGE_mA_240			11
#define CHARGE_mA_260			12
#define CHARGE_mA_280			13
#define CHARGE_mA_300			14
#define CHARGE_mA_320			15

#define CHARGE_CCVOL_V			300		//The lowest charging current gear shifts to the voltage conversion point of the user-set charging current gear (ac693 x has no trickle charging, the lowest current gear is used when the battery voltage is low, and the user-set charging current gear is used when the battery voltage is greater than the set value)

#define DEVICE_EVENT_FROM_CHARGE	(('C' << 24) | ('H' << 16) | ('G' << 8) | '\0')


struct charge_platform_data {
    u8 charge_en;	//Built-in charging enable
    u8 charge_poweron_en;	//Power on charging enable
    u8 charge_full_V;	//Fully charged voltage
    u8 charge_full_mA;	//Fully charged current
    u8 charge_mA;	//Charging current size
    u8 ldo5v_pulldown_en;	//The 100 k pull-down resistor of Ldo5v is enabled. If the charging compartment requires a larger load to detect the insertion, please set this variable to 1
    u16 ldo5v_off_filter;	//ldo5v unplug filter value, filter time = (filter*2 + 20)ms, ldoin<0.6V and the time is greater than the filter time, it is considered to be unplugged. For the charging compartment that is fully charged and drops directly from 5V to 0V, this value must be set to 0. For the charging compartment that is fully charged and drops from 5V to 0V first and then boosts to xV, the value needs to be set according to the actual situation.
};

#define CHARGE_PLATFORM_DATA_BEGIN(data) \
		struct charge_platform_data data  = {

#define CHARGE_PLATFORM_DATA_END()  \
};


enum {
    CHARGE_FULL_33V = 0,	//Fill the mark bit
    TERMA_33V,				//Analog test signal
    VBGOK_33V,				//Analog test signal
    CICHARGE_33V,			//Trickle constant current signal
};

enum {
    CHARGE_EVENT_CHARGE_START,
    CHARGE_EVENT_CHARGE_CLOSE,
    CHARGE_EVENT_CHARGE_FULL,
    CHARGE_EVENT_LDO5V_KEEP,
    CHARGE_EVENT_LDO5V_IN,
    CHARGE_EVENT_LDO5V_OFF,
    CHARGE_EVENT_USB_CHARGE_IN,
    CHARGE_EVENT_USB_CHARGE_OFF,
};


extern void set_charge_online_flag(u8 flag);
extern u8 get_charge_online_flag(void);
extern u8 get_charge_poweron_en(void);
extern void charge_start(void);
extern void charge_close(void);
extern u8 get_charge_mA_config(void);
extern void set_charge_mA(u8 charge_mA);
extern u8 get_ldo5v_pulldown_en(void);
extern u8 get_ldo5v_online_hw(void);
extern u8 get_lvcmp_det(void);
extern void charge_check_and_set_pinr(u8 mode);
extern u16 get_charge_full_value(void);
extern const struct device_operations charge_dev_ops;

#endif    //_CHARGE_H_
