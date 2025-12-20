#ifndef	_LCD_SEG3X9_DRV_H_
#define _LCD_SEG3X9_DRV_H_

typedef struct _lcd_seg3x9_var {
    u8  bCoordinateX;
    u8  bFlashChar;
    u8  bShowBuff[4]; //[0] ~ [3] Display numbers/letters for all segments displayed
    u32 bShowIcon;    //Each 1 bit corresponds to 1 segment of LED4, maybe icon > 7 segments
    u32 bFlashIcon;   //flashing sign
} LCD_SEG3X9_VAR;

#define LCD_SEG3X9_USB   		BIT(0) 		//0: USB icon
#define LCD_SEG3X9_SD   		BIT(1) 		//1: SD icon
#define LCD_SEG3X9_VOL   		BIT(2) 		//2: SD icon
#define LCD_SEG3X9_MHZ 			BIT(3) 		//3: FM icon
#define LCD_SEG3X9_DIGIT1 		BIT(4) 		//4: Number 1
#define LCD_SEG3X9_2POINT 		BIT(5) 		//5: colon
#define LCD_SEG3X9_DOT 			BIT(6) 		//6: point

typedef u32 UI_LCD_SEG3X9_ICON;

struct lcd_seg3x9_pin {
    u8 pin_com[3];
    u8 pin_seg[9];
};

enum LCD_SEG3X9_BIAS {
    LCD_SEG3X9_BIAS_OFF = 0,
    LCD_SEG3X9_BIAS_1_2, 	// 1/2 bias
    LCD_SEG3X9_BIAS_1_3, 	// 1/3 bias
    LCD_SEG3X9_BIAS_1_4,  	// 1/4 bias
};

enum LCD_SEG3X9_COM_NUMBER {
    LCD_SEG3X9_COM_NUMBER_3 = 0,
    LCD_SEG3X9_COM_NUMBER_4,
    LCD_SEG3X9_COM_NUMBER_5,
    LCD_SEG3X9_COM_NUMBER_6,
};

enum LCD_SEG3X9_VOLTAGE {
    LCD_SEG3X9_VOLTAGE_2_6V = 0, 	//000b
    LCD_SEG3X9_VOLTAGE_2_7V, 		//001b
    LCD_SEG3X9_VOLTAGE_2_8V, 		//010b
    LCD_SEG3X9_VOLTAGE_2_9V, 		//011b
    LCD_SEG3X9_VOLTAGE_3_0V, 		//100b
    LCD_SEG3X9_VOLTAGE_3_1V, 		//101b
    LCD_SEG3X9_VOLTAGE_3_2V, 		//110b
    LCD_SEG3X9_VOLTAGE_3_3V, 		//111b
};


struct lcd_seg3x9_platform_data {
    enum LCD_SEG3X9_VOLTAGE vlcd;
    enum LCD_SEG3X9_BIAS bias;
    struct lcd_seg3x9_pin pin_cfg;
};


//==================================================================================//
//                        		Regarding the LCD segment code screen wiring problem //
// 1. The COM port needs to be connected in order starting from COM0, such as 3COM, then the IO must occupy COM0/1/2, not COM1/2/3;
// 2.COM0/1/2 and LCD screen do not need to be connected according to corresponding requirements, such as:
// 		LCD_COM0 --> CHIP_COM2;
// 		LCD_COM1 --> CHIP_COM1;
// 		LCD_COM2 --> CHIP_COM0;
// 	But it is generally recommended to wire in order;
// 2.SEG can choose SEG0~SEG21 wiring according to the actual situation, such as;
// 		LCD_SEG0 --> CHIP_SEG7;
// 		LCD_SEG1 --> CHIP_SEG8;
// 		LCD_SEG2 --> CHIP_SEG9;
//==================================================================================//
#define LCD_SEG3X9_PLATFORM_DATA_BEGIN(data) \
		const struct lcd_seg3x9_platform_data data = {

#define LCD_SEG3X9_PLATFORM_DATA_END() \
};

//UI LED7 API:
//==================================================================================//
//                        		Module initialization display interface //
//==================================================================================//
void lcd_seg3x9_init(const struct lcd_seg3x9_platform_data *_data);
const struct ui_display_api *ui_lcd_seg3x9_init(void *para);
//==================================================================================//
//                        		Set display coordinate interface //
/*
  	   ___    ___    ___
	  |___|  |___|  |___|
	  |___|  |___|  |___|
	 ---0------1------2----> X
*/
//==================================================================================//
void lcd_seg3x9_setX(u8 X);

//==================================================================================//
//                        		Character class display interface //
//==================================================================================//
void lcd_seg3x9_show_char(u8 chardata); 			//Display characters (append mode)
void lcd_seg3x9_flash_char_start(u8 index);       	//flash single character
void lcd_seg3x9_flash_char_stop(u8 index);        	//Unblink a single character
void lcd_seg3x9_show_string(u8 *str);   			//Display string (append mode)
void lcd_seg3x9_show_string_reset_x(u8 *str);  		//Display a string, x starts from 0
void lcd_seg3x9_show_string_align_right(u8 *str); //Led7 displays string (clear screen & right mode)
void lcd_seg3x9_show_string_align_left(u8 *str);  //Led7 displays string (clear screen & left mode)

//==================================================================================//
//                        		Digital display interface //
//==================================================================================//
void lcd_seg3x9_show_number(u16 val); //Display numbers (clear screen & high-order display 0)
void lcd_seg3x9_show_number2(u16 val); //Display numbers (clear screen & high bits not displayed)
void lcd_seg3x9_show_number_add(u16 val); //Display numbers (append mode)

//==================================================================================//
//                        		Icon class display interface //
//==================================================================================//
void lcd_seg3x9_show_icon(UI_LCD_SEG3X9_ICON icon); //Show single icon (append)
void lcd_seg3x9_flash_icon(UI_LCD_SEG3X9_ICON icon); //Flash single icon (append)

//==================================================================================//
//                        		Mode class display interface //
//==================================================================================//

//==================================================================================//
//                        		Clear screen display interface //
//==================================================================================//
void lcd_seg3x9_show_null(void); //Clear all displays (numbers, strings and icons)
void lcd_seg3x9_clear_string(void); //Clear display of numbers and letters
void lcd_seg3x9_clear_icon(UI_LCD_SEG3X9_ICON icon); //Clear Show Single Icon
void lcd_seg3x9_clear_all_icon(void); //Clear show all icons


#endif /* #ifndef _LCD_SEG3X9_DRV_H_ */

