#include "smartbox/cmd_user.h"

//*------------------------------------------------------------------------------------------*/
/**@brief smartbox custom command data reception and processing
   @param priv: global smartbox structure, OpCode: current command, OpCode_SN: current SN value, data: data, len: data length
   @return
   @note Secondary development requires adding custom commands, which can be extended through JL_OPCODE_CUSTOMER_USER.
  			 Do not define commands other than this command to avoid command conflicts caused by subsequent SDK updates.
*/
/*----------------------------------------------------------------------------*/
void smartbox_user_cmd_recieve(void *priv, u8 OpCode, u8 OpCode_SN, u8 *data, u16 len)
{
    //Custom data reception
    printf("%s:", __FUNCTION__);
    put_buf(data, len);
#if 0
    ///The following is the code to send the test
    u8 test_send_buf[] = {0x04, 0x05, 0x06};
    smartbox_user_cmd_send(test_send_buf, sizeof(test_send_buf));
#endif

    JL_CMD_response_send(OpCode, JL_PRO_STATUS_SUCCESS, OpCode_SN, NULL, 0);

}


//*------------------------------------------------------------------------------------------*/
/**@brief smartbox custom command data sending interface
   @param data: data, len: data length
   @return
   @note Secondary development requires adding custom commands, which can be extended through JL_OPCODE_CUSTOMER_USER.
  			 Do not define commands other than this command to avoid command conflicts caused by subsequent SDK updates.
*/
/*----------------------------------------------------------------------------*/
JL_ERR smartbox_user_cmd_send(u8 *data, u16 len)
{
    //Custom data reception
    printf("%s:", __FUNCTION__);
    put_buf(data, len);
    return JL_CMD_send(JL_OPCODE_CUSTOMER_USER, data, len, 1);
}


