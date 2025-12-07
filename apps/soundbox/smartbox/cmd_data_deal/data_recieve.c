#include "smartbox/config.h"
#include "smartbox/event.h"

///>>>>>>>>The device receives the data sent by the app and needs the device to reply.
#if (SMART_BOX_EN)

void data_recieve(void *priv, u8 OpCode_SN, u8 CMD_OpCode, u8 *data, u16 len)
{
    printf("data_recieve, %x\n", CMD_OpCode);
}

#endif//Smart box one

