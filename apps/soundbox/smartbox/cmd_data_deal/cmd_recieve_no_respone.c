#include "smartbox/config.h"
#include "smartbox/event.h"

///>>>>>>>>>>>>>> Processing when receiving a command from the app that does not require a response
#if (SMART_BOX_EN)
void cmd_recieve_no_respone(void *priv, u8 OpCode, u8 *data, u16 len)
{
    printf("cmd_recieve_no_respone, %x\n", OpCode);
}
#endif//Smart box one


