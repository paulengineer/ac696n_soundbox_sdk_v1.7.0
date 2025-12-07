#ifndef __SMARTBOX_CMD_USER_H__
#define __SMARTBOX_CMD_USER_H__

#include "typedef.h"
#include "JL_rcsp_protocol.h"

//User-defined data reception
void smartbox_user_cmd_recieve(void *priv, u8 OpCode, u8 OpCode_SN, u8 *data, u16 len);
//Sending user-defined data
JL_ERR smartbox_user_cmd_send(u8 *data, u16 len);

#endif//Smartbox cmd user h
