#include "app_config.h"
#include "typedef.h"
#include "fs.h"
#include "norflash.h"
#include "spi/nor_fs.h"
#include "rec_nor/nor_interface.h"
#include "update_loader_download.h"
#include "update.h"

typedef struct _nor_update_info {
    u32 src_file_addr;
    u32 src_file_len;
} nor_update_info_parm;

static nor_update_info_parm nor_update_info;
static void *update_fp = NULL;

//=============================================================//
//                  Plug-in NorFlash upgrade V2 version //
/* APP NorFlash upgrade model (APP_NORFLASH_UFW_UPDATA)
  ________                  ________                  ________
 |        |                |        |                |        |
 |        |     (1)        |        |    (2)         |        |
 |   APP  | --------->     |NorFlash|   -------->    |  CHIP  |
 |        | nor_update.ufw |        | nor_update.ufw |        |
 |________|                |________|                |________|

NOTE:
 About the process (1): This process is to obtain the upgrade file (nor_update.ufw) from the remote end and write it to a certain location in the external flash. The nor_update.ufw file needs to be physically and continuously stored in the external flash. Note that this process is completed by the user in the ota defined by himself, and is not included in this file process and needs to be developed by the user himself;
 About process (2): This process is the upgrade process implemented in this document, with few changes (the main changes are related to the hardware-related interface for reading external flash). After the user completes process (1) (nor_update.ufw already has an external flash), the norflash_update_ufw_init function can be called at any time to start the upgrade;

 */
//============================================================//

#define NORFLASH_UFW_UPDATE_VERIFY_ALL_FILE 		1 //1: Verify the nor_update.ufw file written by the user to the external flash before upgrading; 0: Do not verify

extern const int support_norflash_ufw_update_en;

//===========================================================//
// norflash operation interface
//===========================================================//

static u32 user_remote_base_addr = 0; //
static u32 user_remote_cur_offset = 0;
static void *dev_ptr = NULL;
/*----------------------------------------------------------------------------*/
/**@brief Get the location and length of the upgrade file stored in external flash
   @param buf, the structure is nor_update_info
   @return void
   @note
*/
/*----------------------------------------------------------------------------*/
static void get_nor_update_info_param(void *buf)
{
    if (buf) {
        printf("src_file_addr = 0x%x", nor_update_info.src_file_addr); //External flash stores the physical address of the flash.bin file
        printf("src_file_len = 0x%x", nor_update_info.src_file_len);   //External flash stores the physical address of the flash.bin file
        memcpy(buf, (u8 *)&nor_update_info, sizeof(nor_update_info));
    }
}



static u32 user_remote_device_get_cur_addr(void)
{
    return (user_remote_base_addr + user_remote_cur_offset);
}
/*----------------------------------------------------------------------------*/
/**@brief Open the external flash upgrade file (initialize the external flash reading interface)
   @param void
   @return 0: open error;
   		   Non-0: Open successfully
   @note
*/
/*----------------------------------------------------------------------------*/
static u16 norflash_ufw_update_f_open(void)
{
    printf("%s", __func__);

    dev_ptr = dev_open("res_nor", NULL);
    if (dev_ptr) {
        printf("open dev succ 0x%x", dev_ptr);
    } else {
        printf("open dev fail");
        return 0;
    }

    return 1;
}

/*----------------------------------------------------------------------------*/
/**@brief Read the contents of the external flash upgrade file
   @param fp: NULL, reserved
   @param buff: read data buf
   @param len: read data length
   @return len: read successfully
            (-1): Reading error
   @note
*/
/*----------------------------------------------------------------------------*/
static u16 norflash_ufw_update_f_read(void *fp, u8 *buff, u16 len)
{
    //All:
    int rlen = 0;
    if (dev_ptr) {
        wdt_clear();
        rlen = dev_bulk_read(dev_ptr, buff, user_remote_device_get_cur_addr(), len);
        //printf("%s: addr = 0x%x, rlen = %d, dev_ptr = 0x%x", __func__, user_remote_device_get_cur_addr(), rlen, dev_ptr);
        user_remote_cur_offset += len;
        //put_buf(buff, 128);
    }

    return len;
}

/*----------------------------------------------------------------------------*/
/**@brief offset upgrade file address
   @param fp: NULL, reserved
   @param type: SEEK_SET, SEEK_CUR, SEEK_END
   @param offset: offset length
   @return 0: Operation successful
            Non-0: Operation error
   @note
*/
/*----------------------------------------------------------------------------*/
static int norflash_ufw_update_f_seek(void *fp, u8 type, u32 offset)
{
    //ALL:
    //printf("%s", __func__);
    if (type == SEEK_SET) {
        user_remote_cur_offset = offset;
    } else {
        ASSERT(0, "ONLY SUPPORT SEEK_SET");
    }
    return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief Close external flash read operation
   @param err: Incoming upgrade status
   @return 0: Operation successful
            Non-0: Operation error
   @note
*/
/*----------------------------------------------------------------------------*/
static u16 norflash_ufw_update_f_stop(u8 err)
{
    //All:
    printf("%s, err = 0x%x", __func__, err);

    return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief notification upgrade file size
   @param priv: NULL, reserved
   @param size: size of file to be upgraded
   @return 0: Operation successful
            Non-0: Operation error
   @note
*/
/*----------------------------------------------------------------------------*/
static int norflash_ufw_update_notify_update_content_size(void *priv, u32 size)
{
    //All:
    printf("%s: size: 0x%x", __func__, size);

    return 0;
}


static const update_op_api_t norflash_ufw_update_op_api = {
    .ch_init = NULL,
    .f_open = norflash_ufw_update_f_open,
    .f_read = norflash_ufw_update_f_read,
    .f_seek = norflash_ufw_update_f_seek,
    .f_stop = norflash_ufw_update_f_stop,
    .notify_update_content_size = norflash_ufw_update_notify_update_content_size,
};

/*----------------------------------------------------------------------------*/
/**@brief When the external flash upgrade file verification is completed, this function will be called
   @param priv: callback incoming parameters
   @param type: upgrade mode
   @param cmd: 1) UPDATE_LOADER_OK The external flash upgrade file is verified successfully, the CPU is reset, and the built-in flash firmware upgrade process is started.
   				 2) UPDATE_LOADER_ERR External flash upgrade file verification failed
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void norflash_ufw_update_end_callback(void *priv, int type, u8 cmd)
{
    //All:
    printf("%s: type: 0x%x, cmd = 0x%x", __func__, type, cmd);

    if (type == USER_NORFLASH_UFW_UPDATA) {
        if (cmd == UPDATE_LOADER_OK) {
            printf("soft reset to update >>>");
            cpu_reset(); //Reset allows the main control to enter the upgrade built-in flash
        }
    }
}

/*----------------------------------------------------------------------------*/
/**@brief fills in the private parameters of the upgrade structure
   @param p: Upgrade structure pointer (UPDATA_PARM)
   @return void
   @note
*/
/*----------------------------------------------------------------------------*/
static void norflash_ufw_update_private_param_fill(UPDATA_PARM *p)
{
    get_nor_update_info_param(p->parm_priv);
}

/*----------------------------------------------------------------------------*/
/**@brief The firmware upgrade verification process is completed, cpu reset jumps to upgrade the new firmware
   @param type: upgrade type
   @return void
   @note
*/
/*----------------------------------------------------------------------------*/
static void norflash_ufw_update_before_jump_handle(int type)
{
    printf("soft reset to update >>>");
    cpu_reset(); //Reset allows the main control to enter the upgrade built-in flash
}

/*----------------------------------------------------------------------------*/
/**@brief External norflash upgrade process status processing
   @param type: upgrade type
   @param state: current upgrade status
   @param priv: Private parameter pointer related to state
   @return void
   @note
*/
/*----------------------------------------------------------------------------*/
static void norflash_ufw_update_state_cbk(int type, u32 state, void *priv)
{
    update_ret_code_t *ret_code = (update_ret_code_t *)priv;

    printf("state:%x err:%x\n", ret_code->stu, ret_code->err_code);

    switch (state) {
    case UPDATE_CH_EXIT:
        if ((0 == ret_code->stu) && (0 == ret_code->err_code)) {
            //Update mode api (bt update);
            update_mode_api_v2(USER_NORFLASH_UFW_UPDATA,
                               norflash_ufw_update_private_param_fill,
                               norflash_ufw_update_before_jump_handle);
        }

        break;

    default:
        break;
    }
}

/*----------------------------------------------------------------------------*/
/**@brief Read the content of the upgrade file through the address
   @param buf, read data cache
   @param addr, the address to read external flash data
   @param len, read the length of external flash data
   @return u16 read length
   @note
*/
/*----------------------------------------------------------------------------*/
static u16 norflash_update_file_read(void *buf, u32 addr, u32 len)
{
    int rlen = 0;

    if (dev_ptr) {
        wdt_clear();
        //printf("%s: addr = 0x%x, rlen = 0x%x", __func__, addr, len);
        rlen = dev_bulk_read(dev_ptr, buf, addr, len);
        //put_buf(buff, 128);
    }

    return rlen;
}

/*----------------------------------------------------------------------------*/
/**@brief Start the external flash upgrade interface. This interface allows users to call this interface to upgrade the built-in flash after ensuring that nor_update.ufw is programmed to the external flash.
   @param norflash_addr: The physical address of the upgrade file in the external flash
   @return void
   @note
*/
/*----------------------------------------------------------------------------*/
//Using ufw file format
void norflash_update_ufw_init(u32 norflash_addr)
{
    if (support_norflash_ufw_update_en == 0) {
        return;
    }
    user_remote_base_addr = norflash_addr;
    nor_update_info.src_file_addr = norflash_addr;

#if NORFLASH_UFW_UPDATE_VERIFY_ALL_FILE
    if (norflash_ufw_update_f_open()) {
        if (update_file_verify(norflash_addr, norflash_update_file_read) != 0) {
            //Verification failed
            return;
        }
    }
#endif /* #if NORFLASH_UFW_UPDATE_VERIFY_ALL_FILE */

    update_mode_info_t nofrflash_ufw_update_info = {
        .type = USER_NORFLASH_UFW_UPDATA,
        .state_cbk = norflash_ufw_update_state_cbk,
        .p_op_api = &norflash_ufw_update_op_api,
        .task_en = 1,
    };

    app_active_update_task_init(&nofrflash_ufw_update_info);
}


