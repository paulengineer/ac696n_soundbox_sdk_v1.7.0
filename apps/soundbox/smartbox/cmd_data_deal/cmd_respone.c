#include "smartbox/config.h"
#include "smartbox/event.h"
#include "smartbox_update.h"
#include "file_transfer.h"

///>>>>>>>>>>>>>>>>The device receives the reply to the command reported to the app.
void cmd_respone(void *priv, u8 OpCode, u8 status, u8 *data, u16 len)
{
    printf("cmd_respone:%x\n", OpCode);
#if RCSP_UPDATE_EN
    if (0 == JL_rcsp_update_cmd_receive_resp(priv, OpCode, status, data, len)) {
        return;
    }
#endif

    switch (OpCode) {
    case JL_OPCODE_FILE_TRANSFER_END:
        file_transfer_download_end(status, data, len);
        break;
    case JL_OPCODE_FILE_TRANSFER_CANCEL:
        file_transfer_download_active_cancel_response(status, data, len);
        break;
    case JL_OPCODE_FILE_RENAME:
        file_transfer_file_rename(status, data, len);
        break;
    default:
        break;
    }
}


