#ifndef __LCDSIMULATOR_H__
#define __LCDSIMULATOR_H__

#include "menu.h"
#include "font/language_list.h"
#include "typedef.h"

// #define USE_BLANK_FUNC   1
// #define  LCDPAGE  8
// #define  LCDCOLUMN   128
// #define        SCR_WIDTH         LCDCOLUMN
// #define        SCR_HEIGHT        (LCDPAGE*8)

#define  MENUICONWIDTH    12   //The width of the icon to the left of the menu item (pixels)
#define  MENUITEMHEIGHT   16   //Menu item height (pixels)
#define  SCROLLBARWIDTH    6   //Vertical scroll bar width (pixels)
#define  MENUITEMSUMPERSCR  (SCR_HEIGHT/MENUITEMHEIGHT)    //Maximum menu items that can be displayed on each screen
#define  MENUITEMPAGEHEIGHT   2    //Number of pages occupied by each menu item 2 LCDPAGE --> 2*8=16 pixels

#define  RESFILESTARTADDRESS  0    //The starting address of the resource file


#define PROGRESSLENGTH  100    //Progress bar length (pixels)
#define SLIDERLENGTH    100	   //Slider length (pixels)
#define SLIDERMOVESTEP  5      //The moving step size of the slider
#define SLIDER_NOMOVE_TIMEEXIT   10  //The slider will automatically exit if it does not move for longer than this time, (*0.5 s)

#define MENUWAITTIME   (8*2)   //If the menu interface is not operated for more than menuwaittime, it will automatically return.

#define ntohl(x) (unsigned long)((x>>24)|((x>>8)&0xff00)|(x<<24)|((x&0xff00)<<8))
#define ntoh(x)  (unsigned short int )((x>>8&0x00ff)|x<<8&0xff00)

//#pragma pack(1)
typedef u8(* FUN)(u8 mode);

typedef struct _MENULIST {
    u8   ItemSum;        //Total number of menu items
    u8   ActiveItemNum;  //Current active menu item number: 1 item sum
    u8   IconID[2];      //The first is the ID number of the icon displayed when the menu is selected, and the second is the ID number of the icon displayed when the menu is not selected.
    u16  TitleID;        //The title string ID number of the menu. If there is no title, the value is 0.
    u16   *ItemString;   //String ID number corresponding to the menu item
//	FUN fun;
} MENULIST;

//////Function declaration//////

u8 TurnPixelReverse_Page(u8 startpage, u8 pagelen);
u8 TurnPixelReverse_Rect(u8 left, u8 top, u8 right, u8 bottom);

void  UI_MenuSelectOn(u8 showitemnum);
void Scrol_String(u16 StringID);
u8 SetScrollBar(u8 Start_x);
u8 SetSlideBlock(u8 Start_x, u8 Start_y);

u8 UI_Slider(FUN gslider);
u8 UI_Progress(u8 currentpos, u8 progress_y_pos, u8 progresslength);
u8 SetSlider(u8 start_x, u8 start_y, u8 length);
u8 SetProgress(u8 start_x, u8 start_y, u8 length);
u8 ClearLcdBuf_Page(u8 startpage, u8 pagelen);
u8 ClearLcdBuf_Rect(u8 left, u8 top, u8 right, u8 bottom);
u8 draw_slider(s8 currentpos, u8 slider_y_pos, u8 sliderlength);
#define UI_SLIDER_CURR_VALUE	0
#define UI_SLIDER_DEC			1
#define UI_SLIDER_INC			2

extern s8   MenuItemSelectOnNum;		 //Current screen active page number: 0 (menuitemsumperscr 1)
extern s8   CurrentScreenNum;			 //The number of screens you are currently on, starting from 0
extern u8   NeedScreenSumViaItem;		 //The total number of menu items will occupy the number of screens on the screen
extern u8   LaseScreenRemainMenuItem;	 //The number of menu items that only need to be displayed on the last screen
extern u8   LanguageMode;

extern void clear_lcd();
extern void draw_lcd(u8 start_page, u8 page_len);
extern void clear_lcd_area(u8 start_page, u8 end_page);

#endif
