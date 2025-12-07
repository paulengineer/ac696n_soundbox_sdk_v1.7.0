#ifndef DEVICE_IOKEY_H
#define DEVICE_IOKEY_H

#include "typedef.h"
#include "device/device.h"


// enum key_connect_way {
// ONE_PORT_TO_LOW, //One port of the button is connected to low level, and the other port is connected to IO
// ONE_PORT_TO_HIGH, //One port of the button is connected to high level, and the other port is connected to IO
// DOUBLE_PORT_TO_IO, //The two ports of the button are connected to IO
// };


#define ONE_PORT_TO_LOW 		0 		//One port of the button is connected to low level, and the other port is connected to IO
#define ONE_PORT_TO_HIGH		1 		//One port of the button is connected to high level, and the other port is connected to IO
#define DOUBLE_PORT_TO_IO		2		//The two ports of the button are connected to io
#define CUST_DOUBLE_PORT_TO_IO	3


struct one_io_key {
    u8 port;
};

struct two_io_key {
    u8 in_port;
    u8 out_port;
};

union key_type {
    struct one_io_key one_io;
    struct two_io_key two_io;
};

struct iokey_port {
    union key_type key_type;
    u8 connect_way;
    u8 key_value;
};

struct iokey_platform_data {
    u8 enable;
    u8 num;
    const struct iokey_port *port;
};

//IOKEY API:
extern int iokey_init(const struct iokey_platform_data *iokey_data);
extern u8 io_get_key_value(void);


#endif

