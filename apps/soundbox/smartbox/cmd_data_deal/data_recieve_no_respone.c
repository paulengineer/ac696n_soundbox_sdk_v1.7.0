#include "smartbox/config.h"
#include "smartbox/event.h"
#include "file_transfer.h"

///>>>>>>>>>>>>The device receives the data sent by the app and does not need to reply.
#if (SMART_BOX_EN)
void data_recieve_no_respone(void *priv, u8 CMD_OpCode, u8 *data, u16 len)
{
//    printf("data_recieve_no_respone %x\n", CMD_OpCode);
    switch (CMD_OpCode) {
    case JL_OPCODE_FILE_TRANSFER:
        file_transfer_download_doing(data, len);
        break;
    }
}
#endif//Smart box one

