#include "file_transfer.h"
#include "system/includes.h"
#include "system/fs/fs.h"
#include "btstack_3th_protocol_user.h"
#include "dev_manager.h"

#if (SMART_BOX_EN && TCFG_DEV_MANAGER_ENABLE)

#define FTP_FILE_DATA_UNIT						(512)     //(234)//Cannot exceed the mtu size of the rcsp protocol
#define FTP_FILE_DATA_RECIEVE_REMAIN_SIZE		(128) 	  //Receive cache reservation
#define FTP_FILE_DATA_RECIEVE_BUF_MIN_SIZE		(FTP_FILE_DATA_UNIT + FTP_FILE_DATA_RECIEVE_REMAIN_SIZE)
#define FTP_FILE_DATA_RECIEVE_TIMEOUT			(3*1000)  //The length of time to wait for timeout to pull data. When the timeout expires, the data will be pulled automatically.
#define FTP_DOWNLOAD_FOLDER_NAME				"downlad" //Download catalog
#define FTP_FILE_VAILD_MARK						"JL_FTP"  //File content tags needed for resumed downloading
#define FTP_FILE_VAILD_MARK_TIMER_UNIT			(10*1000) //Unit ms
#define FTP_FILE_CRC_CAC_MAX_COUNTER			(100)	  //The number of data blocks to be verified at one time during file verification

//#define FTP_DEBUG_ENABLE
#ifdef FTP_DEBUG_ENABLE
#define ftp_printf	printf
#else
#define ftp_printf(...)
#endif//Ftp debug enable

enum {
    FTP_END_REASON_NONE = 0,			//no errors
    FTP_END_REASON_WRITE_ERR,			//Write failed
    FTP_END_REASON_DATA_OVER_LIMIT, 	//Data out of range
    FTP_END_REASON_DATA_CRC_ERR,    	//File verification failed
};

struct __file_check {
    u16  crc_tmp;
    u32  counter;
    u32  remain;
};


struct __ftp_download {
    u32  file_size;
    u32  file_offset;
    u8	 win[FTP_FILE_DATA_UNIT];
    u8   packet_id;
    u8   packet_id_max;
    u8	 last_packet;
    u16  mark_timer;
    u16  get_timeout;
    u16  start_timerout;
    u16  file_crc;
    struct __file_check check;
    char *filepath;
    FILE *file;
    struct __dev *dev;
    void (*end_callback)(void);
};
static struct __ftp_download *ftp_d = NULL;

static void file_transfer_download_get_data(void);
static void __file_transfer_download_file_check_caculate(void *priv);

//*------------------------------------------------------------------------------------------*/
/**@brief Verification batch processing message sending processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_file_check_continue(void)
{
    int msg[4];
    msg[0] = (int)__file_transfer_download_file_check_caculate;
    msg[1] = 1;
    msg[2] = 0;
    os_taskq_post_type("app_core", Q_CALLBACK, 3, msg);
}

//*------------------------------------------------------------------------------------------*/
/**@brief file data block crc check
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void __file_transfer_download_file_check_caculate(void *priv)
{
    if (ftp_d == NULL) {
        return ;
    }
    wdt_clear();
    JL_ERR err = 0;
    u32 cnt;
    if (ftp_d->check.counter >= FTP_FILE_CRC_CAC_MAX_COUNTER)		{
        cnt = FTP_FILE_CRC_CAC_MAX_COUNTER;
    } else {
        cnt = ftp_d->check.counter;
    }
    printf("cnt = %d, check.counter = %d, crc_tmp = %x\n", cnt, ftp_d->check.counter, ftp_d->check.crc_tmp);
    for (int i = 0; i < cnt; i++) {
        fread(ftp_d->file, ftp_d->win, sizeof(ftp_d->win));
        ftp_d->check.crc_tmp = CRC16_with_initval(ftp_d->win, sizeof(ftp_d->win), ftp_d->check.crc_tmp);
    }
    ftp_d->check.counter -= cnt;
    if (ftp_d->check.counter == 0) {
        if (ftp_d->check.remain) {
            fread(ftp_d->file, ftp_d->win, ftp_d->check.remain);
            printf("remain\n");
            put_buf(ftp_d->win, ftp_d->check.remain);
            ftp_d->check.crc_tmp = CRC16_with_initval(ftp_d->win, ftp_d->check.remain, ftp_d->check.crc_tmp);
        }
        //crc_check end
        if (ftp_d->check.crc_tmp == ftp_d->file_crc) {
            printf("crc check ok!!, start rename\n");
            fseek(ftp_d->file, ftp_d->file_size, SEEK_SET);
            //Enter the renaming process
            err = JL_CMD_send(JL_OPCODE_FILE_RENAME, NULL, 0, 1);
            if (err) {
                //The command fails to be sent and stops directly.
                file_transfer_close();
            }
            return ;
        } else {
            printf("crc check fail, crc_tmp = %x, file_crc = %x!!\n", ftp_d->check.crc_tmp, ftp_d->file_crc);
            u8 reason = FTP_END_REASON_DATA_CRC_ERR;
            fdelete(ftp_d->file);
            ftp_d->file = NULL;
            JL_ERR err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER_END, &reason, 1, 1);
            if (err) {
                //The command fails to be sent and stops directly.
                file_transfer_close();
            }
        }
    } else {
        file_transfer_download_file_check_continue();
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file verification processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_file_check(void)
{
    ftp_d->check.crc_tmp = 0;
    ftp_d->check.counter = ftp_d->file_size / sizeof(ftp_d->win);
    ftp_d->check.remain = ftp_d->file_size % sizeof(ftp_d->win);
    ftp_d->file_offset = ftp_d->file_size;
    printf("crc_tmp = %x, counter = %d, remain = %d\n", ftp_d->check.crc_tmp, ftp_d->check.counter, ftp_d->check.remain);
    fseek(ftp_d->file, 0, SEEK_SET);
    file_transfer_download_file_check_continue();
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer rename
   @param rename: rename
   @return
   @note The data received by this process is the content of the actual file transfer
*/
/*----------------------------------------------------------------------------*/
static int file_rename(const char *rename)
{
    if (ftp_d && ftp_d->file) {
        //Close the file before Rename
        fclose(ftp_d->file);
        ftp_d->file = NULL;
        //Reopen file
        //printf("ftp_d->filepath:%s, rename:%s\n", ftp_d->filepath, rename);
        ftp_d->file = fopen(ftp_d->filepath, "r");
        //Free(path);
        if (ftp_d->file) {
            //File opened successfully, renamed
            int ret = frename(ftp_d->file, rename);
            if (ret) {
                printf("rename fail\n");
            } else {
                printf("rename ok\n");
            }
            return ret;
        } else {
            printf("rename file open err!!");
        }
    }
    return -1;
}

//*------------------------------------------------------------------------------------------*/
/**@brief file retransmission file header information saving processing
   @param file: file handle, win: temporary cache, offset: file offset
   @return
   @note During the file transfer process, the breakpoint resumption information saving process will be triggered periodically.
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_vaild_mark_fill(FILE *file, u8 *win, u32 offset)
{
    if (file) {
        fseek(file, 0, SEEK_SET);
        memset(win, 0, FTP_FILE_DATA_UNIT);
        memcpy(win, FTP_FILE_VAILD_MARK, strlen(FTP_FILE_VAILD_MARK));
        memcpy(win + strlen(FTP_FILE_VAILD_MARK), &offset, sizeof(offset));
        fwrite(file, win, FTP_FILE_DATA_UNIT);
        fseek(file, offset, SEEK_SET);
        printf("============================================%s, offset = %d\n", __FUNCTION__, offset);
    }
}


//*------------------------------------------------------------------------------------------*/
/**@brief Breakpoint resumption information analysis and processing
   @param file: file handle, file offset acquisition pointer
   @return
   @note Parsing is performed at the beginning of the file transfer, with the purpose of finding the offset of the resumed file.
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_intermittent_parse(FILE *file, u32 *offset)
{
    if (file) {
        char mark[10] = {0};
        fseek(file, 0, SEEK_SET);
        int rlen = fread(file, mark, strlen(FTP_FILE_VAILD_MARK));
        if (rlen) {
            if (strcmp(mark, FTP_FILE_VAILD_MARK) == 0) {
                printf("find VAILD_MARK !!\n");
                rlen = fread(file, offset, sizeof(u32));
                if (rlen) {
                    printf("read offset ok, %d!!\n", *offset);
                    fseek(file, *offset, SEEK_SET);
                } else {
                    printf("read offset fail!!\n");
                    *offset = 0;
                }
            }
        }
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file download data pull timeout processing
   @param priv: private parameters,
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_get_timeout(void *priv)
{
    ftp_printf("timeout!!!\n");
    //The required data has not been collected within the timeout period, and the data must be retrieved again.
    file_transfer_download_get_data();
}

//*------------------------------------------------------------------------------------------*/
/**@brief Periodic saving processing of breakpoint resumption
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_vaild_mark_scan(void *priv)
{
    if (ftp_d && ftp_d->file && ftp_d->mark_timer && ftp_d->last_packet == 0) {
        file_transfer_download_vaild_mark_fill(ftp_d->file, ftp_d->win, ftp_d->file_offset);
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file download data pulling processing
   @param None
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_get_data(void)
{
    if (ftp_d == NULL || ftp_d->file == NULL) {
        ftp_printf("file not ready %d!!\n", __LINE__);
        return;
    }

    u32 file_offset = 0;
    u16 recieve_max = rcsp_packet_write_alloc_len();
    if (recieve_max < FTP_FILE_DATA_RECIEVE_BUF_MIN_SIZE) {
        ftp_printf("not enough buf to recieve!!\n");
        return;
    } else {
        ///Reserve some receive buffers for other communications
        recieve_max -= FTP_FILE_DATA_RECIEVE_REMAIN_SIZE;
    }

    ftp_d->packet_id = 0;
    ftp_d->packet_id_max = recieve_max / FTP_FILE_DATA_UNIT;
    recieve_max = ftp_d->packet_id_max * FTP_FILE_DATA_UNIT;

    if (ftp_d->last_packet) {
        recieve_max = FTP_FILE_DATA_UNIT;
        file_offset = 0;
    } else {
        file_offset = ftp_d->file_offset;
    }
    ftp_printf("[get]recieve_max:%d, file_offset %d\n", recieve_max, file_offset);
    u8 parm[7] = {0};
    parm[0] = 0;
    WRITE_BIG_U16(parm + 1, recieve_max);
    WRITE_BIG_U32(parm + 3, file_offset);
    JL_ERR err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER, parm, sizeof(parm), 0);
    if (err) {
        ftp_printf("%s fail!!! %d\n", __FUNCTION__, err);
        return;
    }
    if (ftp_d->get_timeout == 0) {
        ftp_d->get_timeout = sys_timeout_add(NULL, file_transfer_download_get_timeout, FTP_FILE_DATA_RECIEVE_TIMEOUT);
    }
    return;
}

//*------------------------------------------------------------------------------------------*/
/**@brief File path length statistics
   @param root_path: root directory, folder: folder, filename: file name
   @return file path length
   @note
*/
/*----------------------------------------------------------------------------*/
static u32 creat_path_len(char *root_path, const char *folder, u8 *name, u16 name_len)
{
    return (strlen(root_path) + strlen(folder) + name_len + strlen("/") + 1);
}

//*------------------------------------------------------------------------------------------*/
/**@brief file path assembly processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
static void creat_file_path(char *path, char *root_path, const char *folder, u8 *name, u16 name_len)
{
    strcat(path, root_path);
    strcat(path, folder);
    strcat(path, "/");
    //strcat(path, name);
    memcpy(path + strlen(root_path) + strlen(folder) + 1, name, name_len);
    //printf("path = %s\n", path);
}


//*------------------------------------------------------------------------------------------*/
/**@brief file download starts
   @param OpCode_SN: data packet sequence number, data: data, len: data length
   @return file path length
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_download_start(u8 OpCode_SN, u8 *data, u16 len)
{
    if (ftp_d) {
        //The file transfer start command was received and the startup timeout process was stopped.
        if (ftp_d->start_timerout) {
            sys_timeout_del(ftp_d->start_timerout);
            ftp_d->start_timerout = 0;
        }
    }

    JL_ERR err = 0;
    ///Create file
    u32 file_size = READ_BIG_U32(data);//Occupies 4byte
    u16 file_crc = READ_BIG_U16(data + 4);//Occupies 2byte
    u8 *file_name = data + 4 + 2;
    u16 file_name_len = len - 6;
    if (ftp_d == NULL) {
        ftp_d = zalloc(sizeof(struct __ftp_download));
        if (ftp_d) {
            printf("%s, no mem\n", __FUNCTION__);
            JL_CMD_response_send(JL_OPCODE_FILE_TRANSFER_START, JL_PRO_STATUS_FAIL, OpCode_SN, NULL, 0);
            return ;
        }
    }

    ftp_printf("file_size = %d, file_crc = %x\n", file_size, file_crc);

    struct __dev *dev = dev_manager_find_active(0);
    if (!dev) {
        file_transfer_close();
        ftp_printf("no dev online !!\n");
        JL_CMD_response_send(JL_OPCODE_FILE_TRANSFER_START, JL_PRO_STATUS_FAIL, OpCode_SN, NULL, 0);
        return ;
    }
    char *root_path = dev_manager_get_root_path(dev);
    char *folder = FTP_DOWNLOAD_FOLDER_NAME;
    char *path = zalloc(creat_path_len(root_path, folder, file_name, file_name_len));

    u8 new_file = 0;
    ASSERT(path);
    creat_file_path(path, root_path, folder, file_name, file_name_len);
    ftp_d->file = fopen(path, "r");
    if (ftp_d->file) {
        printf("file exist\n");
        new_file = 0;
        fclose(ftp_d->file);
        ftp_d->file = NULL;
    } else {
        printf("file new\n");
        new_file = 1;
    }

    ftp_d->file = fopen(path, "w+");
    ftp_d->filepath = path;
    //Free(path);
    if (ftp_d->file == NULL) {
        ftp_printf("file create err\n");
        file_transfer_close();
        ///File opening failed, reply APP file transfer failed
        JL_CMD_response_send(JL_OPCODE_FILE_TRANSFER_START, JL_PRO_STATUS_FAIL, OpCode_SN, NULL, 0);
        return ;
    }
    ftp_d->dev = dev;
    ftp_d->file_offset = 0;
    ftp_d->file_crc = file_crc;
    ftp_d->last_packet = 0;
    ftp_d->file_size = file_size;
    if (ftp_d->file_size > sizeof(ftp_d->win)) {
        if (new_file == 0) {
            ///Parsing the file offset of breakpoint resume transfer
            file_transfer_download_intermittent_parse(ftp_d->file, &ftp_d->file_offset);
        }
        if (ftp_d->file_offset == 0 || ftp_d->file_offset > file_size) {
            printf("file offset err !! reset offset \n");
            ftp_d->file_offset = sizeof(ftp_d->win);
            file_transfer_download_vaild_mark_fill(ftp_d->file, ftp_d->win, ftp_d->file_offset);
        } else if (ftp_d->file_offset == file_size) {
            //The last file has been collected and the verification process has begun.
            printf("file aready download end \n");
            file_transfer_download_file_check();
            return ;
        }
    } else {
        ftp_d->last_packet = 1;
    }
    ///Reply app file transfer ready
    u16 file_data_unit = 0;
    WRITE_BIG_U16(&file_data_unit, FTP_FILE_DATA_UNIT);
    err = JL_CMD_response_send(JL_OPCODE_FILE_TRANSFER_START, JL_PRO_STATUS_SUCCESS, OpCode_SN, (u8 *)&file_data_unit, sizeof(u16));
    if (err == 0) {
        printf("%s ok!! file_offset: %d, data unit = %d\n", __FUNCTION__, ftp_d->file_offset, FTP_FILE_DATA_UNIT);
        ///After the reply starts successfully, start the data pull operation (this is the first time here)
        //fseek(ftp_d->file, ftp_d->file_offset, SEEK_SET);//Relocation file location
        file_transfer_download_get_data();
        ftp_d->mark_timer = sys_timer_add(NULL, file_transfer_download_vaild_mark_scan, FTP_FILE_VAILD_MARK_TIMER_UNIT);
        return ;
    } else {
        ftp_printf("%s resp fail!!\n", __FUNCTION__);
        file_transfer_close();
        ftp_d = NULL;
    }
    return;
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer, rename processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_file_rename(u8 status, u8 *data, u16 len)
{
    if (ftp_d)	{
        if (status == JL_PRO_STATUS_SUCCESS)	{
            printf("%s !!, %d\n", __FUNCTION__, __LINE__);
            put_buf(data, len);
            //Rename
            if (file_rename((const char *)data) == 0) {
                u8 reason = FTP_END_REASON_NONE;
                int err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER_END, &reason, 1, 1);
                if (err) {
                    file_transfer_close();
                }
                dev_manager_set_valid(ftp_d->dev, 1);
            } else {
                //If there are duplicate names, obtain a new name, such as: "xxx_n.mp3", n is a number
                int err = JL_CMD_send(JL_OPCODE_FILE_RENAME, NULL, 0, 1);
                if (err) {
                    file_transfer_close();
                }
            }
        } else {
            ftp_printf("%s fail!! %d\n", __FUNCTION__, status);
            if (ftp_d->file) {
                //Rename failed, file deleted
                printf("renam file fail, delete file\n");
                fdelete(ftp_d->file);
                ftp_d->file = NULL;
            }
            file_transfer_close();
        }
    }
}


//*------------------------------------------------------------------------------------------*/
/**@brief File download completed (F->A reply processing)
   @param status: command execution status, data: data, len: data length
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_download_end(u8 status, u8 *data, u16 len)
{
    if (ftp_d)	{
        ftp_printf("%s status %d\n", __FUNCTION__, status);
        file_transfer_close();
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer, the last packet of data is received and processed
   @param data: data content len: data length
   @return
   @note The file transfer process is to write the first packet of data in the file last.
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_download_doing_last_packet(u8 *data, u16 len)
{
    u8 reason = FTP_END_REASON_NONE;
    JL_ERR err = 0;
    if (len > FTP_FILE_DATA_UNIT) {
        printf("last packet data len err!!\n");
        reason = FTP_END_REASON_DATA_OVER_LIMIT;
        err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER_END, &reason, 1, 1);
        if (err) {
            //The command fails to be sent and stops directly.
            file_transfer_close();
        }
        return ;
    }
    if (ftp_d->get_timeout) {
        sys_timeout_del(ftp_d->get_timeout);
        ftp_d->get_timeout = 0;
    }
    printf("get last packet ok\n");
    fseek(ftp_d->file, 0, SEEK_SET);
    int wlen = fwrite(ftp_d->file, data, len);
    if (wlen != len) {
        ftp_printf("%s err !! %d\n", __FUNCTION__, wlen);
        reason = FTP_END_REASON_WRITE_ERR;//File write exception
        err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER_END, &reason, 1, 1);
        if (err) {
            //The command fails to be sent and stops directly.
            file_transfer_close();
        }
    } else {
        //File reception completed, file verification
        file_transfer_download_file_check();
    }
    //fseek(ftp_d->file, ftp_d->file_offset, SEEK_SET);
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer process processing (A->F)
   @param data: data, len: data length
   @return
   @note The data received by this process is the content of the actual file transfer
*/
/*----------------------------------------------------------------------------*/
void file_transfer_download_doing(u8 *data, u16 len)
{
    if (ftp_d && ftp_d->file) {
        ftp_printf("id = %d, len = %d\n", data[0], len - 1);

        if (ftp_d->packet_id != data[0]) {
            ftp_printf("warning !! packet_id err %d, %d\n", ftp_d->packet_id, data[0]);
            return ;
        }
        len -= 1;
        data += 1;
        ftp_d->packet_id ++;
        u8 reason = FTP_END_REASON_NONE;
        int wlen = 0;
        JL_ERR err = 0;

        if (ftp_d->last_packet) {
            file_transfer_download_doing_last_packet(data, len);
            return ;
        }

        if (ftp_d->file_offset >= ftp_d->file_size) {
            printf("err, file data is over limit!!\n");
            reason = FTP_END_REASON_DATA_OVER_LIMIT;//Data out of range
            err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER_END, &reason, 1, 1);
            if (err) {
                //The command fails to be sent and stops directly.
                file_transfer_close();
            }
            return ;
        }

        wlen = fwrite(ftp_d->file, data, len);
        if (wlen != len) {
            ftp_printf("%s err !! %d\n", __FUNCTION__, wlen);
            reason = FTP_END_REASON_WRITE_ERR;//File write exception
            err = JL_CMD_send(JL_OPCODE_FILE_TRANSFER_END, &reason, 1, 1);
            if (err) {
                //The command fails to be sent and stops directly.
                file_transfer_close();
            }
        } else {
            if (len != FTP_FILE_DATA_UNIT) {
                ftp_printf("data is not a normal unit !!\n");
            }
            ftp_d->file_offset += len;
            ftp_printf("ftp_d->file_offset:%d, ftp_d->file_size:%d, len:%d\n", ftp_d->file_offset, ftp_d->file_size, len);
            if (ftp_d->file_offset >= ftp_d->file_size) {
                ftp_printf("file recieve end!! get file first packet\n");
                if (ftp_d->mark_timer) {
                    sys_timer_del(ftp_d->mark_timer);
                    ftp_d->mark_timer = 0;
                }
                ftp_d->last_packet = 1;
                file_transfer_download_get_data();
                return;
            }
            ftp_d->last_packet = 0;
            if (ftp_d->get_timeout) {
                //Receiving data successfully, reset the timeout
                ftp_printf("reset timeout!!\n");
                sys_timer_modify(ftp_d->get_timeout, FTP_FILE_DATA_RECIEVE_TIMEOUT);
            }
            if (ftp_d->packet_id >= ftp_d->packet_id_max) {
                //This data packet has been collected and new data is being fetched.
                ftp_printf("get more!!\n");
                file_transfer_download_get_data();
            }
        }
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer, passive cancellation processing
   @param OpCode_SN: Data packet sn code, used when replying
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_download_passive_cancel(u8 OpCode_SN, u8 *data, u16 len)
{
    file_transfer_close();
    printf("passive_cancel answer\n");
    JL_CMD_response_send(JL_OPCODE_FILE_TRANSFER_CANCEL, JL_PRO_STATUS_SUCCESS, OpCode_SN, NULL, 0);
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer, proactive cancellation processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_download_active_cancel(void)
{
    if (ftp_d) {
        file_transfer_close();
        JL_CMD_send(JL_OPCODE_FILE_TRANSFER_CANCEL, NULL, 0, 1);
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer, active cancellation processing reply processing
   @param
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_download_active_cancel_response(u8 status, u8 *data, u16 len)
{
    if (status == JL_PRO_STATUS_SUCCESS) {
        printf("active_cancel_response ok!!");
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief file transfer shutdown processing
   @param
   @return
   @note Mainly does some resource release processing
*/
/*----------------------------------------------------------------------------*/
void file_transfer_close(void)
{
    if (ftp_d) {
        if (ftp_d->check.counter) {
            printf("crc caculating !! close err\n");
            return ;
        }
        if (ftp_d->start_timerout) {
            sys_timeout_del(ftp_d->start_timerout);
            ftp_d->start_timerout = 0;
        }
        if (ftp_d->get_timeout) {
            sys_timeout_del(ftp_d->get_timeout);
            ftp_d->get_timeout = 0;
        }
        if (ftp_d->mark_timer) {
            sys_timer_del(ftp_d->mark_timer);
            ftp_d->mark_timer = 0;
        }
        if (ftp_d->file) {
            if (ftp_d->last_packet == 0) {
                //The file has not been transferred completely. If the power is not directly cut off, there is a chance to update the file offset information for resumed transfer.
                file_transfer_download_vaild_mark_fill(ftp_d->file, ftp_d->win, ftp_d->file_offset);
            }
            fclose(ftp_d->file);
        }
        if (ftp_d->filepath) {
            free(ftp_d->filepath);
        }
        if (ftp_d->end_callback) {
            ftp_d->end_callback();
        }
        free(ftp_d);
        ftp_d = NULL;
        printf("file_transfer_close!!!!!!\n");
    }
}

//*------------------------------------------------------------------------------------------*/
/**@brief File transfer startup timeout processing
   @param
   @return
   @note In response to app preprocessing, no file transfer start command is sent within the set time to trigger a timeout.
*/
/*----------------------------------------------------------------------------*/
static void file_transfer_start_timeout(void)
{
    printf("%s\n", __FUNCTION__);
    file_transfer_close();
}


//*------------------------------------------------------------------------------------------*/
/**@brief file transfer initialization processing
   @param end_callback: File transfer end processing callback
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void file_transfer_init(void (*end_callback)(void))
{
    if (ftp_d) {
        ftp_printf("file downloading err %d!!\n", __LINE__);
        return ;
    }
    ftp_d = zalloc(sizeof(struct __ftp_download));
    if (ftp_d == NULL) {
        if (end_callback) {
            end_callback();
        }
        return ;
    }
    ftp_d->end_callback = end_callback;
    //If no file transfer start command is issued within the timeout period, exit the file transfer process.
    ftp_d->start_timerout = sys_timeout_add(NULL, file_transfer_start_timeout, 2000);
}
#else

void file_transfer_init(void (*end_callback)(void))
{
}
void file_transfer_download_start(u8 OpCode_SN, u8 *data, u16 len)
{
}
void file_transfer_download_end(u8 status, u8 *data, u16 len)
{
}
void file_transfer_download_doing(u8 *data, u16 len)
{
}
void file_transfer_download_passive_cancel(u8 OpCode_SN, u8 *data, u16 len)
{
}
void file_transfer_download_active_cancel(void)
{
}
void file_transfer_download_active_cancel_response(u8 status, u8 *data, u16 len)
{
}
void file_transfer_file_rename(u8 status, u8 *data, u16 len)
{
}
void file_transfer_close(void)
{
}

#endif



