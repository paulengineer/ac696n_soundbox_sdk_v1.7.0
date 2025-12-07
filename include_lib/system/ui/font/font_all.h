#ifndef __FONT_ALL_H__
#define __FONT_ALL_H__

#include "generic/typedef.h"
#include "font/font_sdfs.h"

typedef struct {
    u8  width;
    u8  size;
    u16 addr;
} ASCSTRUCT;

//Flag bit
#define FONT_GET_WIDTH    		0x01
#define FONT_SHOW_PIXEL   		0x02
#define FONT_SHOW_MULTI_LINE 	0x04 /* Display multiple lines of text (default displays one line) */
#define FONT_SHOW_SCROLL    	0x08 /* scroll display*/
#define FONT_HIGHLIGHT_SCROLL 	0x10 /* Highlight scrolling*/
#define FONT_DEFAULT			(FONT_SHOW_PIXEL)

#define FONT_ENCODE_ANSI		0x00
#define FONT_ENCODE_UNICODE		0x01
#define FONT_ENCODE_UTF8		0x02

#define FONT_ENDIAN_BIG			0x00
#define FONT_ENDIAN_SMALL		0x01

struct font_file {
    char *name;
    FILE *fd;
};

struct font {
    struct font_file file;
    u16 nbytes;
    u8 size;
    u8 *pixelbuf;
};
struct dispbuf {
    int format;
    u32 color;
    void *rect;
    void *map;
};

enum FONT_STATUS {
    FT_ERROR_NONE,
    FT_ERROR_NOPIXFILE = 0x01,			//No font file
    FT_ERROR_NOASCPIXFILE = 0x02,		//There is no ascii font template file
    FT_ERROR_NOTABFILE = 0x04,			//No tab file
    FT_ERROR_NOMEM = 0x08,				//Out of memory
    FT_ERROR_CODEPAGE = 0x10,			//code page error
};

struct font_info {
    struct font ascpixel;		//Ascii pixels
    struct font pixel;			//Pixel
    struct font_file tabfile;	//Unicode to internal code file
    u8 sta;						//state
    u8 ratio;					//Magnification, default is 1
    u8 language_id;				//language id
    u8 bigendian;				//Big endian mode (unicode encoding)
    u8 isgb2312;                //Whether g b2312, used to distinguish gbk and g b2312 fonts
    u8 codepage;				//code page
    u16 x;
    u16 y;
    u16 text_width;				//text width
    u16 text_height;			//text height
    u16 string_width;			//string width
    u16 offset;                 //Show offset
    u32 flags;					//Flag bit
    struct dispbuf disp;		//Show related information
    void (*putchar)(struct font_info *info, u8 *pixel, u16 width, u16 height, u16 x, u16 y);
    void *dc;
};

#define font_ntohl(x) (unsigned long)((x>>24)|((x>>8)&0xff00)|(x<<24)|((x&0xff00)<<8))
#define font_ntoh(x) (unsigned short int )((x>>8&0x00ff)|x<<8&0xff00)

extern const struct font_info font_info_table[];

#endif
