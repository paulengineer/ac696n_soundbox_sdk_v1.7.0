/*******************************************************************************************
 File Name: ap_res.h

 Version: 1.00

 Description:

 Author:yulin deng

 Email:flowingfeeze@163.com

 Date:Wednesday, June 22 2011

 Copyright:(c) 2011 @ , All Rights Reserved.
*******************************************************************************************/
#ifndef __ap_res_h
#define __ap_res_h
#include "typedef.h"

/******************************************************************
 ************************Data structure of resource header******************************
 Resource structure:
 Resource header res_head
 ------------------------------------------
 Resource directory item res_head_Item1(picture Item head)
 res_head_Item2(string Item head)
 res_head_Item3(multi-string Item head)
 ------------------------------------------
 Resource index table res_entry1(picture 1)
 ................
 res_entryN(picture N)
 res_entry1(lang 1)
 ................
 res_entryN(lang N)
 --------------------------------------------
 resource data picture data 1
 ................
 picture data N
 Lang ID 1 entry
 ................
 Lang ID N entry
 Lang 1 string data
 ................
 Lang N string data
 ******************************************************************/
#define   RESHEADITEM    16 		   //The length of each entry is unified to 16uint8s
#define   GROUPDEFINE   6
#define   ROW_COUNT_DEF   6
#define   TYPE_DIR        0
#define   TYPE_FILE       1


#ifndef uint8
#define uint8 u8
#endif
#ifndef uint16
#define uint16 u16
#endif
#ifndef uint32
#define uint32 u32
#endif
#ifndef int32
#define int32 int
#endif




typedef struct {
    uint8 magic[4]; //'R', 'U', '2', 0x19
    uint16 counts; //Number of resources
} res_head_t; //6 wint8s


/*Data structure of resource type index table*/
typedef struct {
    uint32 dwOffset; //Offset of resource content index table
    uint16 wCount; //Total number of resource types
    uint8 bItemType; //'P'--PIC Table,'S'--String Table,'X' --XML File
    uint8 type;
} res_entry_t;

/*Data structure of resource content information index*/
typedef struct {
    uint16 wWidth; //If it is a picture, it represents the width of the picture. If it is a string, it represents the total number of ids.
    uint16 wHeight; //If it is a picture, it represents the length of the picture. If it is a string, it represents the id of the language.
    uint32 bType; //Resource type,0x01--language string,0x02--PIC
    uint32 dwOffset; //The image data area is offset within the file, 4 uint8s
    uint32 dwLength; //Resource length, maximum 4G, 4 uint8s
} res_infor_t; //13 wint8s


/*Data structure of multi-language resource id index table*/
typedef struct {
    uint32 dwOffset; // The character ID number corresponds to the offset of the string encoding in the file.
    uint16 dwLength; //  String length. That is, the number of bytes of the unicode encoded string
} res_langid_entry_t; // 6 wint8s

typedef struct {
    uint8 filetype; //File Type 0--Directory 1 File
    char name[12];
    int32 DirEntry;
} file_record_m;

// extern res_entry_t  res_entry;
u8 ResOpen(const char *filename);
void *ResGetFp();
uint16 ResShowPic(uint16 pic_id, uint8 x, uint8 y);
uint16 ResShowMultiString(uint8 x, uint8 y, uint16 StringID);
void ResClose();
u8 InitRes();




#define  LCDPAGE  8
#define  LCDCOLUMN   128
#define  SCR_WIDTH         LCDCOLUMN
#define  SCR_HEIGHT        (LCDPAGE*8)

#define  MENUICONWIDTH    12   //The width of the icon to the left of the menu item (pixels)
#define  MENUITEMHEIGHT   16   //Menu item height (pixels)
#define  SCROLLBARWIDTH    6   //Vertical scroll bar width (pixels)

extern u8 LCDBuff[LCDPAGE][LCDCOLUMN];


#endif
