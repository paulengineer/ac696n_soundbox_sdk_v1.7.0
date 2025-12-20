#ifndef _APP_SOUND_BOX_
#define _APP_SOUND_BOX_

#include "typedef.h"
#include "sdfile.h"
#include "fs.h"
#include "asm/sfc_norflash_api.h"

/*
*The default baud rate is 115200
*For a physical serial port and an asynchronous protocol, the packetization method is as follows
*
*CRC is CRC16(L + T + SQ + DATA)
*Among them, L refers to the length of (T+SQ+DATA)
*DATA includes CMD and specific data flow
*
* +----+----+----+--+--+---+---+----+---....---+
*| 5A | AA | A5 | CRC | L | T | SQ | DATA |
* +----+----+----+--+--+---+---+----+---....---+
*
*T represents the type of package, where
*0x00 --indicates reply, where SQ is the sequence number corresponding to the packet that needs to be responded to
*No matter which mode, the reply package uses this type
*0x12 --Indicates the configuration file channel, which actively sends data
*For example, in the configuration tool, use this to automatically send data from PC to mini computer or from mini computer to PC.
*/

/*T represents the type of package*/
#define REPLY_STYLE 		0x00	//No matter which mode, the reply package uses this type
#define INITIATIVE_STYLE 	0x12	//Use this type for packets that actively send data.

/*
 *0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
 +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 |   VERSION |AT| X| X| X| X| X| X| X| X| X| X| X|
 +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
*/
#define PROTOCOL_VER_AT_NEW		0x0001  //Use new mode
#define PROTOCOL_VER_AT_OLD		0x0011  //Use old mode

/*The file id to which this file belongs is 0*/
#define CFG_TOOL_FILEID		0x00000000

/*The file id to which this file belongs is 0*/
#if ((defined CONFIG_NEW_CFG_TOOL_ENABLE) && (defined CONFIG_SOUNDBOX))
#define CFG_TOOL_FILE		SDFILE_RES_ROOT_PATH"cfg_tool.bin"
#else
#define CFG_TOOL_FILE		SDFILE_APP_ROOT_PATH"cfg_tool.bin"
#endif

/*The file id of the old tuning tool eq file is 1*/
#define CFG_OLD_EQ_FILEID		0x00000001
#define CFG_OLD_EQ_FILE			SDFILE_RES_ROOT_PATH"eq_cfg_hw.bin"

/*The old mixing tool reverb file belongs to file id 2*/
#define CFG_OLD_EFFECT_FILEID	0x00000002
#define CFG_OLD_EFFECT_FILE		SDFILE_RES_ROOT_PATH"effects_cfg.bin"

/*The file id of the new tuning tool eq file is 3*/
#define CFG_EQ_FILEID			0x00000003
#define CFG_EQ_FILE				SDFILE_RES_ROOT_PATH"eq_cfg_hw.bin"

/*****************************************************************/
/****CMD used by PCs and small computers. CMD is included in DATA and is the first Byte of DATA*****/
/*****************************************************************/

#define ONLINE_SUB_OP_QUERY_BASIC_INFO 			0x00000023	//Query basic information of firmware
#define ONLINE_SUB_OP_QUERY_FILE_SIZE 			0x0000000B	//Query file size
#define ONLINE_SUB_OP_QUERY_FILE_CONTENT	 	0x0000000C	//Read file contents
#define ONLINE_SUB_OP_PREPARE_WRITE_FILE	    0x00000022	//Prepare to write file
#define ONLINE_SUB_OP_READ_ADDR_RANGE			0x00000027	//Read the contents of the address range
#define ONLINE_SUB_OP_ERASE_ADDR_RANGE			0x00000024	//Erase address range contents
#define ONLINE_SUB_OP_WRITE_ADDR_RANGE			0x00000025	//Write the contents of the address range
#define ONLINE_SUB_OP_ENTER_UPGRADE_MODE		0x00000026	//Enter upgrade mode

/*Receive data from other tools*/
#define DEFAULT_ACTION							0x000000FF	//Data from other tools

/*****************************************************************/
/*****The minicomputer receives the DATA of the PC. The specific data carried varies according to the command**********/
/*****************************************************************/

//Query basic information of firmware
typedef struct {
    uint32_t cmd_id; 		//The command number is 0x23
} R_QUERY_BASIC_INFO;

//Query file size
typedef struct {
    uint32_t cmd_id; 		//The command number is 0x0 b
    uint32_t file_id; 		//The id of the queried file, the id of the configuration file is 0
} R_QUERY_FILE_SIZE;

//Read file contents
typedef struct {
    uint32_t cmd_id;  		//The command number is 0x0 c
    uint32_t file_id; 		//file id
    uint32_t offset;  		//offset
    uint32_t size;
} R_QUERY_FILE_CONTENT;

//Prepare to write file
typedef struct {
    uint32_t cmd_id; 		//The command number is 0x22
    uint32_t file_id; 		//file id
    uint32_t size; 			//file size
} R_PREPARE_WRITE_FILE;

//Read the contents of the address range
typedef struct {
    uint32_t cmd_id; 		//The command number is 0x23
    uint32_t addr;   		//Flash physical address
    uint32_t size;   		//Read range size
} R_READ_ADDR_RANGE;

//Erase address range contents
typedef struct {
    uint32_t cmd_id;  		//The command number is 0x24
    uint32_t addr;    		//starting address
    uint32_t size;    		//erase size
} R_ERASE_ADDR_RANGE;

//Write the contents of the address range
typedef struct {
    uint32_t cmd_id;  		//The command number is 0x25
    uint32_t addr;    		//physical address
    uint32_t size;    		//Content size
    /*uint8_t body[0];*///Specific content, size is size
} R_WRITE_ADDR_RANGE;

//Enter upgrade mode
typedef struct {
    uint32_t cmd_id; 		//The command number is 0x26
} R_ENTER_UPGRADE_MODE;

/*****************************************************************/
/*******The minicomputer returns the DATA sent by the PC. The specific content varies depending on the command*******/
/*****************************************************************/

//(1) Query basic information of firmware
typedef struct {
    uint16_t protocolVer; 	//Protocol version, currently 1
    char progCrc[32]; 		//CRC of firmware, return string, terminated by \0
    char sdkName[32]; 		//SDK name, ends with \0
    char pid[16];     		//PID, ends with \0 (note that the maximum length is 16 bytes, and when it is 16 bytes, there is no need for 0 at the end)
    char vid[16];     		//VID, ends with \0
} S_QUERY_BASIC_INFO;

/***************************/
// The format of protocolVer is as follows:
// little endian format
// Low position -> High position
/*
 *0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15
 +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
 |   VERSION |AT| X| X| X| X| X| X| X| X| X| X| X|
 +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
*/
// X means not used
// VERSION is currently 1
// AT indicates whether to disable ATK,

//(2) Query file size
typedef struct {
    uint32_t file_size;		//file size
} S_QUERY_FILE_SIZE;

//(3) Read the file content
/*
 *Return: specific file content, the length is the size parameter in the command
 *Note: After the PC tool obtains the size of the configuration file, it will decide to split it into several commands to read.
 */

//(4) Prepare to write files
/*
 *For example, the physical address of cfg_tool.bin itself may be 100, and the erase unit is 4K (4096), and the size of cfg_tool.bin itself is 3999 bytes, then
 *file_addr = 100, file_size = 3999, earse_unit = 4096.
 *Note that next, the PC will read the contents of the range ```[0, 8192)```, modify the contents of ```[100,4099]```, and then pass other commands.
 *Write back the contents of the range ```[0,8192)```.
 */
typedef struct {
    uint32_t file_addr;    //Configuration file real physical address
    uint32_t file_size;    //The size of the configuration file (cfg tool.bin) itself
    uint32_t earse_unit;   //flash erase unit (if 4K, fill in 4096)
} S_PREPARE_WRITE_FILE;


//(5) Read the contents of the address range
/*
 *Return: specific file content, the length is the size parameter in the command
 *Note: After the PC tool obtains the size of the configuration file, it will decide to split it into several commands to read.
 */

//(6) Erase the contents of the address range
/*
 *Return two bytes of content, "FA" or "OK", indicating failure or success
 */

//(7)Write the contents of the address range
/*
 *Return two bytes of content, "FA" or "OK", indicating failure or success
 */

//(8)Enter upgrade mode
/*
 *After receiving the command, the small computer enters the upgrade mode
 */

#if (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_ONLINE_ENABLE)
/*The data stream received by Usb or serial port is passed in through this interface for data analysis.*/
void online_cfg_tool_data_deal(void *buf, u32 len);

/*Incoming data package is sent to PC*/
void all_assemble_package_send_to_pc(u8 id, u8 sq, u8 *buf, u32 len);
#endif

struct tool_interface {
    u8 id;
    void (*tool_message_deal)(u8 *buf, u32 len);
};

#define REGISTER_DETECT_TARGET(interface) \
	static struct tool_interface interface SEC_USED(.tool_interface)

extern struct tool_interface tool_interface_begin[];
extern struct tool_interface tool_interface_end[];

#define list_for_each_tool_interface(p) \
	for (p = tool_interface_begin; p < tool_interface_end; p++)

#endif
