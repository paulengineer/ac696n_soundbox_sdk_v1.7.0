#ifndef	_LED7_DRV_H_
#define _LED7_DRV_H_


typedef struct _led7_VAR {
    u8  bCoordinateX;
    u8  bFlashChar;
    u8  bShowBuff[4]; //[0] ~ [3] Display numbers/letters for all segments displayed
    u32 bShowIcon;    //Each 1 bit corresponds to 1 segment of LED4, maybe icon > 7 segments
    u32 bFlashIcon;   //flashing sign
    u8  bShowBuff1[9]; //[i]->i-th pin, each bit of value corresponds to a pin, used when scanning
} LED7_VAR;

#define LED7_PLAY  		BIT(0) 		//0: play icon
#define LED7_PAUSE 		BIT(1) 		//1: Pause icon
#define LED7_USB   		BIT(2) 		//2: USB icon
#define LED7_SD   		BIT(3) 		//3: SD icon
#define LED7_2POINT 	BIT(4) 		//4: colon icon
#define LED7_FM 		BIT(5) 		//5: FM icon
#define LED7_DOT 		BIT(6) 		//6: Decimal point icon
#define LED7_MP3 		BIT(7) 		//7: MP3 icon
#define LED7_REPEAT 	BIT(8) 		//8: REPEAT icon
#define LED7_CHARGE 	BIT(9) 		//9: Charging icon
#define LED7_BT 		BIT(10) 	//10: Charging icon
#define LED7_AUX 		BIT(11)  	//11: AUX icon
#define LED7_WMA 		BIT(12) 	//12: WMA icon

typedef u32 UI_LED7_ICON;

typedef enum  _led7_pin_type {
    LED7_PIN7, //7 pins
    LED7_PIN12, //12 pins
    LED7_PIN13, //13 pins
} LED7_PIN_TYPE;

struct seg2pin {
    u8 pinH;
    u8 pinL;
};

struct icon_seg2pin {
    UI_LED7_ICON icon;
    struct seg2pin seg2pin;
};

struct led7_pin7 {
    u8 pin[7];
};

struct led7_pin12 {
    u8 pin_comh[5];
    u8 pin_segl[7];
};

struct led7_pin13 {
    u8 pin_com[6];
    u8 pin_seg[7];
};


union led7_pin_cfg {
    struct led7_pin7 pin7;
    struct led7_pin12 pin12;
    struct led7_pin13 pin13;
};

#define LED_A   BIT(0)
#define LED_B	BIT(1)
#define LED_C	BIT(2)
#define LED_D	BIT(3)
#define LED_E	BIT(4)
#define LED_F	BIT(5)
#define LED_G	BIT(6)
#define LED_H	BIT(7)


struct led7_platform_data {
    LED7_PIN_TYPE pin_type;
    union led7_pin_cfg pin_cfg;
};

#define LED7_PLATFORM_DATA_BEGIN(data) \
		const struct led7_platform_data data = {

#define LED7_PLATFORM_DATA_END() \
};

//UI LED7 API:
//==================================================================================//
//                        		Module initialization display interface //
//==================================================================================//
void *led7_init(const struct led7_platform_data *_data);
const struct ui_display_api *ui_led7_init(void *para);

//==================================================================================//
//                        		Set display coordinate interface //
/*
  	   ___    ___    ___    ___
	  |___|  |___|  |___|  |___|
	  |___|  |___|  |___|  |___|
	 ---0------1------2------3------> X
*/
//==================================================================================//
void led7_setX(u8 X);

//==================================================================================//
//                        		Character class display interface //
//==================================================================================//
void led7_show_char(u8 chardata); 			//Display characters (append mode)
void led7_flash_char_start(u8 index);       //flash single character
void led7_flash_char_stop(u8 index);        //Unblink a single character
void led7_show_string(u8 *str);   			//Display string (append mode)
void led7_show_string_reset_x(u8 *str);  	//Display a string, x starts from 0
void led7_show_string_align_right(u8 *str); //Led7 displays string (clear screen & right mode)
void led7_show_string_align_left(u8 *str);  //Led7 displays string (clear screen & left mode)

//==================================================================================//
//                        		Digital display interface //
//==================================================================================//
void led7_show_number(u16 val); //Display numbers (clear screen & high-order display 0)
void led7_show_number2(u16 val); //Display numbers (clear screen & high bits not displayed)
void led7_show_number_add(u16 val); //Display numbers (append mode)

//==================================================================================//
//                        		Icon class display interface //
//==================================================================================//
void led7_show_icon(UI_LED7_ICON icon); //Show single icon (append)
void led7_flash_icon(UI_LED7_ICON icon); //Flash single icon (append)

//==================================================================================//
//                        		Mode class display interface //
//==================================================================================//

//==================================================================================//
//                        		Clear screen display interface //
//==================================================================================//
void led7_show_null(void); //Clear all displays (numbers, strings and icons)
void led7_clear_string(void); //Clear display of numbers and letters
void led7_clear_icon(UI_LED7_ICON icon); //Clear Show Single Icon
void led7_clear_all_icon(void); //Clear show all icons


#endif	/*	Led h	*/
