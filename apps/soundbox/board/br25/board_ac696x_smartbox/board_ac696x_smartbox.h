#ifndef CONFIG_BOARD_AC696X_SMARTBOX_CFG_H
#define CONFIG_BOARD_AC696X_SMARTBOX_CFG_H

#ifdef CONFIG_BOARD_AC696X_SMARTBOX

#define CONFIG_SDFILE_ENABLE
#define CONFIG_FLASH_SIZE       (1024 * 1024)

//*********************************************************************************//
//                                 Configuration starts //
//*********************************************************************************//
#define ENABLE_THIS_MODULE					1
#define DISABLE_THIS_MODULE					0

#define ENABLE								1
#define DISABLE								0

#define LINEIN_INPUT_WAY_ANALOG      0
#define LINEIN_INPUT_WAY_ADC         1

#define NO_CONFIG_PORT						(-1)

//*********************************************************************************//
//                                  app configuration //
//*********************************************************************************//
#define TCFG_APP_BT_EN			            1
#define TCFG_APP_MUSIC_EN			        1
#define TCFG_APP_LINEIN_EN					1
#define TCFG_APP_FM_EN					    0
#define TCFG_APP_PC_EN					    0
#define TCFG_APP_RTC_EN					    0
#define TCFG_APP_RECORD_EN				    0
#define TCFG_APP_SPDIF_EN                   0

//*********************************************************************************//
//                               PCM_DEBUG debug configuration //
//*********************************************************************************//

//#define AUDIO_PCM_DEBUG //PCM serial port debugging, writing card call data

//*********************************************************************************//
//                                 UART configuration //
//*********************************************************************************//
#define TCFG_UART0_ENABLE					ENABLE_THIS_MODULE                     //Serial port printing module enable
#define TCFG_UART0_RX_PORT					NO_CONFIG_PORT                         //Serial port receiving pin configuration (no config port can be selected for printing)
#define TCFG_UART0_TX_PORT  				IO_PORTA_05                            //Serial port sending pin configuration
#define TCFG_UART0_BAUDRATE  				1000000                                //Serial port baud rate configuration

//*********************************************************************************//
//                                 IIC configuration //
//*********************************************************************************//
/*Software IIC settings*/
#define TCFG_SW_I2C0_CLK_PORT               IO_PORTA_09                             //Software IIC CLK pin selection
#define TCFG_SW_I2C0_DAT_PORT               IO_PORTA_10                             //Software IIC DAT pin selection
#define TCFG_SW_I2C0_DELAY_CNT              50                                      //Iic delay parameter affects communication clock frequency

/*Hardware IIC port selection
  SCL SDA
  'A': IO_PORT_DP IO_PORT_DM
  'B': IO_PORTC_04 IO_PORTC_05
  'C': IO_PORTB_06 IO_PORTB_07
  'D': IO_PORTA_05 IO_PORTA_06
 */
#define TCFG_HW_I2C0_PORTS                  'B'
#define TCFG_HW_I2C0_CLK                    100000                                  //Hardware iic baud rate

//*********************************************************************************//
//                                 Hardware SPI configuration //
//*********************************************************************************//
#define	TCFG_HW_SPI1_ENABLE		ENABLE_THIS_MODULE
//A group IO: DI: PB2 DO: PB1 CLK: PB0
//B group IO: DI: PC3 DO: PC5 CLK: PC4
#define TCFG_HW_SPI1_PORT		'A'
#define TCFG_HW_SPI1_BAUD		2000000L
#define TCFG_HW_SPI1_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI1_ROLE		SPI_ROLE_MASTER

#define	TCFG_HW_SPI2_ENABLE		ENABLE_THIS_MODULE
//A group IO: DI: PB8 C: PB10 CLK: PB9
//B group IO: DI: PA13 C: DM CLK: DP
#define TCFG_HW_SPI2_PORT		'A'
#define TCFG_HW_SPI2_BAUD		2000000L
#define TCFG_HW_SPI2_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI2_ROLE		SPI_ROLE_MASTER

//*********************************************************************************//
//                                 FLASH configuration //
//*********************************************************************************//
#define TCFG_NORFLASH_DEV_ENABLE			DISABLE_THIS_MODULE //Need to close s d0
#define TCFG_FLASH_DEV_SPI_HW_NUM			1// 1: SPI1    2: SPI2
#define TCFG_FLASH_DEV_SPI_CS_PORT	    	IO_PORTA_03


//*********************************************************************************//
//                                  Charging parameter configuration //
//*********************************************************************************//
//Does it support chip built-in charging?
#define TCFG_CHARGE_ENABLE					ENABLE_THIS_MODULE
//Whether to support power-on charging
#define TCFG_CHARGE_POWERON_ENABLE			ENABLE
//Does it support the automatic power-on function when unplugging and charging?
#define TCFG_CHARGE_OFF_POWERON_NE			ENABLE

#define TCFG_CHARGE_FULL_V					CHARGE_FULL_V_4202

#define TCFG_CHARGE_FULL_MA					CHARGE_FULL_mA_10

#define TCFG_CHARGE_MA						CHARGE_mA_60


//*********************************************************************************//
//                                  SD configuration //
//*********************************************************************************//
#define     SD_CMD_DECT 	0
#define     SD_CLK_DECT  	1
#define     SD_IO_DECT 		2

#define TCFG_SD0_ENABLE						ENABLE_THIS_MODULE
//Group A IO: CMD:PC4 CLK:PC5 DAT0:PC3 //Group D IO: CMD:PB2 CLK:PB0 DAT0:PB3
//Group B IO: CMD:PB6 CLK:PB7 DAT0:PB5 //Group E IO: CMD:PA4 CLK:PC5 DAT0:DM
//Group C IO: CMD:PA4 CLK:PA2 DAT0:PA3 //Group F IO: CMD:PB6 CLK:PB7 DAT0:PB4
#define TCFG_SD0_PORTS						'D'
#define TCFG_SD0_DAT_MODE					1//A c696x does not support 4-wire mode
#define TCFG_SD0_DET_MODE					SD_CLK_DECT
#define TCFG_SD0_DET_IO 					IO_PORT_DM//Valid when sd det mode is 2
#define TCFG_SD0_DET_IO_LEVEL				0//IO check, 0: Low level detects card. 1: High level (external power supply) card detected. 2: High level (SD card power supply) card detected.
#define TCFG_SD0_CLK						(3000000*2L)


#define TCFG_KEEP_CARD_AT_ACTIVE_STATUS      1 //Keep card active
#define TCFG_SD_ACTIVE_STATUS_CTL_EN         0

//*********************************************************************************//
//                                 USB configuration //
//*********************************************************************************//
#define TCFG_PC_ENABLE						TCFG_APP_PC_EN//PC module enable
#define TCFG_UDISK_ENABLE					ENABLE_THIS_MODULE//U disk module enable
#define TCFG_OTG_USB_DEV_EN                 BIT(0)//USB0 = BIT(0)  USB1 = BIT(1)

#include "usb_std_class_def.h"

#undef      USB_MALLOC_ENABLE
#define     USB_MALLOC_ENABLE           1

#define TCFG_USB_PORT_CHARGE            DISABLE_THIS_MODULE
#define TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0       DISABLE
#if TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0
//In the case of reuse, if this USB port is used for charging (that is, LDO5V_IN is connected to this USB port),
//TCFG_OTG_MODE requires or sets TCFG_OTG_MODE_CHARGE to remove charge from the host area.
//separate; otherwise not required, if LDO5V_IN is bound to other IO, it cannot or
//TCFG_OTG_MODE_CHARGE
#define TCFG_DM_MULTIPLEX_WITH_SD_PORT      0//0:sd0 1:sd1 //dm sd configuration participating in reuse
#undef TCFG_OTG_MODE
#define TCFG_OTG_MODE                       (TCFG_OTG_MODE_HOST|TCFG_OTG_MODE_SLAVE|TCFG_OTG_MODE_CHARGE|OTG_DET_DP_ONLY)
#undef TCFG_SD0_DET_MODE
#define TCFG_SD0_DET_MODE					SD_CLK_DECT
#define TCFG_USB_SD_MULTIPLEX_IO            IO_PORTB_08
#endif

//*********************************************************************************//
//                                 fat_FLASH configuration //
//*********************************************************************************//
#define TCFG_CODE_FLASH_ENABLE				DISABLE_THIS_MODULE

#if  TCFG_NORFLASH_DEV_ENABLE
#define TCFG_NOR_FS_ENABLE                  0//ENABLE
#else
#define TCFG_NOR_FS_ENABLE                  0
#endif


//*******he shall
//                                 < ⅍ ////
//*******he shall
//#jones of CONY_NOM_MO
//#jones of CY_NUM 3
#define KEY_IO_NUM_MAX						6
#define KEY_AD_NUM_MAX						10
#define KEY_IR_NUM_MAX						21
#define KEY_TOUCH_NUM_MAX					6
#define KEY_RDEC_NUM_MAX                    6
#define KEY_CTMU_TOUCH_NUM_MAX				6

#define MULT_KEY_ENABLE						DISABLE 		//Whether to enable the combination key message, after enabling it, you need to configure the combination key mapping table
//*********************************************************************************//
//                                 iokey configuration //
//*********************************************************************************//
#define TCFG_IOKEY_ENABLE					DISABLE_THIS_MODULE //Whether to enable io button

#define TCFG_IOKEY_POWER_CONNECT_WAY		ONE_PORT_TO_LOW    //One end of the button is connected to low level and the other end is connected to io

#define TCFG_IOKEY_POWER_ONE_PORT			IO_PORTB_01        //Io key port

#define TCFG_IOKEY_PREV_CONNECT_WAY			ONE_PORT_TO_LOW  //One end of the button is connected to low level and the other end is connected to io
#define TCFG_IOKEY_PREV_ONE_PORT			IO_PORTB_00

#define TCFG_IOKEY_NEXT_CONNECT_WAY 		ONE_PORT_TO_LOW  //One end of the button is connected to low level and the other end is connected to io
#define TCFG_IOKEY_NEXT_ONE_PORT			IO_PORTB_02

//*********************************************************************************//
//                                 adkey configuration //
//*********************************************************************************//
#define TCFG_ADKEY_ENABLE                   ENABLE_THIS_MODULE//Whether to enable the ad button
#define TCFG_ADKEY_LED_IO_REUSE				DISABLE_THIS_MODULE	//ADKEY and LED IO are multiplexed, and LED can only be set to blue light display.
#define TCFG_ADKEY_IR_IO_REUSE				DISABLE_THIS_MODULE	//ADKEY and infrared IO multiplexing
#define TCFG_ADKEY_LED_SPI_IO_REUSE			DISABLE_THIS_MODULE	//ADKEY and LED SPI IO multiplexing
#define TCFG_ADKEY_PORT                     IO_PORTA_06         //Ad button port (you need to pay attention to whether the selected io port supports ad function)
#define TCFG_ADKEY_AD_CHANNEL               AD_CH_PA6
#define TCFG_ADKEY_EXTERN_UP_ENABLE         ENABLE_THIS_MODULE //Whether to use external pull-up

#if TCFG_ADKEY_EXTERN_UP_ENABLE
#define R_UP    220                 //22 k, the external pull-up resistance value can be set here
#else
#define R_UP    100                 //10 k, internal pull-up defaults to 10 k
#endif

//The resistors must be filled in from small to large, if not, it is the same as vddio, fill in 0x3ff l
#define TCFG_ADKEY_AD0      (0)                                 //0R
#define TCFG_ADKEY_AD1      (0x3ffL * 30   / (30   + R_UP))     //3k
#define TCFG_ADKEY_AD2      (0x3ffL * 62   / (62   + R_UP))     //6.2k
#define TCFG_ADKEY_AD3      (0x3ffL * 91   / (91   + R_UP))     //9.1k
#define TCFG_ADKEY_AD4      (0x3ffL * 150  / (150  + R_UP))     //15k
#define TCFG_ADKEY_AD5      (0x3ffL * 240  / (240  + R_UP))     //24k
#define TCFG_ADKEY_AD6      (0x3ffL * 330  / (330  + R_UP))     //33k
#define TCFG_ADKEY_AD7      (0x3ffL * 510  / (510  + R_UP))     //51k
#define TCFG_ADKEY_AD8      (0x3ffL * 1000 / (1000 + R_UP))     //100k
#define TCFG_ADKEY_AD9      (0x3ffL * 2200 / (2200 + R_UP))     //220k
#define TCFG_ADKEY_VDDIO    (0x3ffL)

#define TCFG_ADKEY_VOLTAGE0 ((TCFG_ADKEY_AD0 + TCFG_ADKEY_AD1) / 2)
#define TCFG_ADKEY_VOLTAGE1 ((TCFG_ADKEY_AD1 + TCFG_ADKEY_AD2) / 2)
#define TCFG_ADKEY_VOLTAGE2 ((TCFG_ADKEY_AD2 + TCFG_ADKEY_AD3) / 2)
#define TCFG_ADKEY_VOLTAGE3 ((TCFG_ADKEY_AD3 + TCFG_ADKEY_AD4) / 2)
#define TCFG_ADKEY_VOLTAGE4 ((TCFG_ADKEY_AD4 + TCFG_ADKEY_AD5) / 2)
#define TCFG_ADKEY_VOLTAGE5 ((TCFG_ADKEY_AD5 + TCFG_ADKEY_AD6) / 2)
#define TCFG_ADKEY_VOLTAGE6 ((TCFG_ADKEY_AD6 + TCFG_ADKEY_AD7) / 2)
#define TCFG_ADKEY_VOLTAGE7 ((TCFG_ADKEY_AD7 + TCFG_ADKEY_AD8) / 2)
#define TCFG_ADKEY_VOLTAGE8 ((TCFG_ADKEY_AD8 + TCFG_ADKEY_AD9) / 2)
#define TCFG_ADKEY_VOLTAGE9 ((TCFG_ADKEY_AD9 + TCFG_ADKEY_VDDIO) / 2)

#define TCFG_ADKEY_VALUE0                   0
#define TCFG_ADKEY_VALUE1                   1
#define TCFG_ADKEY_VALUE2                   2
#define TCFG_ADKEY_VALUE3                   3
#define TCFG_ADKEY_VALUE4                   4
#define TCFG_ADKEY_VALUE5                   5
#define TCFG_ADKEY_VALUE6                   6
#define TCFG_ADKEY_VALUE7                   7
#define TCFG_ADKEY_VALUE8                   8
#define TCFG_ADKEY_VALUE9                   9

//*********************************************************************************//
//                                 irkey configuration //
//*********************************************************************************//
#define TCFG_IRKEY_ENABLE                   DISABLE_THIS_MODULE//Whether to enable the ir button
#define TCFG_IRKEY_PORT                     IO_PORTA_02        //Ir key port

//*********************************************************************************//
//                             tocuh key configuration (not supported) //
//*********************************************************************************//
//#define TCFG_TOUCH_KEY_ENABLE ENABLE_THIS_MODULE //Whether to enable touch keys
#define TCFG_TOUCH_KEY_ENABLE 				DISABLE_THIS_MODULE 		//Whether to enable touch buttons

/* Touch key counting reference clock selection, the higher the frequency, the higher the accuracy
**Optional parameters:
	1.TOUCH_KEY_OSC_CLK,
    2.TOUCH_KEY_MUX_IN_CLK, //External input, generally not used, reserved
    3.TOUCH_KEY_PLL_192M_CLK,
    4.TOUCH_KEY_PLL_240M_CLK,
*/
#define TCFG_TOUCH_KEY_CLK 					TOUCH_KEY_PLL_192M_CLK 	//Touch button clock configuration
#define TCFG_TOUCH_KEY_CHANGE_GAIN 			4 	//Variable magnification, generally fixed
#define TCFG_TOUCH_KEY_PRESS_CFG 			-100//Touch press sensitivity, type: s16, the larger the value, the higher the sensitivity
#define TCFG_TOUCH_KEY_RELEASE_CFG0 		-50 //Touch release sensitivity 0, type: s16, the larger the value, the higher the sensitivity
#define TCFG_TOUCH_KEY_RELEASE_CFG1 		-80 //Touch release sensitivity 1, type: s16, the larger the value, the higher the sensitivity

//Key0 configuration
#define TCFG_TOUCH_KEY0_PORT 				IO_PORTB_06  //Touch button io configuration
#define TCFG_TOUCH_KEY0_VALUE 				1 		 	 //Touch key key0 key value

//Key1 configuration
#define TCFG_TOUCH_KEY1_PORT 				IO_PORTB_07  //Touch button key1 IO configuration
#define TCFG_TOUCH_KEY1_VALUE 				2 		 	 //Touch key key1 key value

//*********************************************************************************//
//                            ctmu tocuh key configuration (not supported) //
//*********************************************************************************//
#define TCFG_CTMU_TOUCH_KEY_ENABLE              DISABLE_THIS_MODULE             //Whether to enable CTMU touch buttons
//key0 configuration
#define TCFG_CTMU_TOUCH_KEY0_PORT 				IO_PORTB_06  //Touch key key0 IO configuration
#define TCFG_CTMU_TOUCH_KEY0_VALUE 				0 		 	 //Touch key key0 key value

//Key1 configuration
#define TCFG_CTMU_TOUCH_KEY1_PORT 				IO_PORTB_07  //Touch button key1 IO configuration
#define TCFG_CTMU_TOUCH_KEY1_VALUE 				1 		 	 //Touch key key1 key value

//*********************************************************************************//
//                                 rdec_key configuration //
//*********************************************************************************//
#define TCFG_RDEC_KEY_ENABLE					DISABLE_THIS_MODULE //Whether to enable the RDEC button
//RDEC0 configuration
#define TCFG_RDEC0_ECODE1_PORT					IO_PORTA_03
#define TCFG_RDEC0_ECODE2_PORT					IO_PORTA_04
#define TCFG_RDEC0_KEY0_VALUE 				 	0
#define TCFG_RDEC0_KEY1_VALUE 				 	1

//Rde c1 configuration
#define TCFG_RDEC1_ECODE1_PORT					IO_PORTB_02
#define TCFG_RDEC1_ECODE2_PORT					IO_PORTB_03
#define TCFG_RDEC1_KEY0_VALUE 				 	2
#define TCFG_RDEC1_KEY1_VALUE 				 	3

//Rde c2 configuration
#define TCFG_RDEC2_ECODE1_PORT					IO_PORTB_04
#define TCFG_RDEC2_ECODE2_PORT					IO_PORTB_05
#define TCFG_RDEC2_KEY0_VALUE 				 	4
#define TCFG_RDEC2_KEY1_VALUE 				 	5

//*********************************************************************************//
//                                 Audio configuration //
//*********************************************************************************//
#define TCFG_AUDIO_ADC_ENABLE				ENABLE_THIS_MODULE
//Mic has only one channel, and the right channel is always selected.
#define TCFG_AUDIO_ADC_MIC_CHA				LADC_CH_MIC_R
/*MIC LDO current gear setting:
    0:0.625ua 1:1.25ua 2:1.875ua 3:2.5ua*/
#define TCFG_AUDIO_ADC_LDO_SEL				2

// Ladc channel
#define TCFG_AUDIO_ADC_LINE_CHA0			LADC_LINE1_MASK
#define TCFG_AUDIO_ADC_LINE_CHA1			LADC_CH_LINE0_L

#define TCFG_AUDIO_DAC_ENABLE				ENABLE_THIS_MODULE
#define TCFG_AUDIO_DAC_LDO_SEL				1
/*
DACVDD voltage setting (to be determined according to the specific hardware connection method):
    DACVDD_LDO_1_20V DACVDD_LDO_1_30V DACVDD_LDO_2_35V DACVDD_LDO_2_50V
    DACVDD_LDO_2_65V DACVDD_LDO_2_80V DACVDD_LDO_2_95V DACVDD_LDO_3_10V*/
#define TCFG_AUDIO_DAC_LDO_VOLT				DACVDD_LDO_2_90V
/*Reserved interface, not used*/
#define TCFG_AUDIO_DAC_PA_PORT				NO_CONFIG_PORT
/*
Connection method on DAC hardware, optional configuration:
    DAC_OUTPUT_MONO_L left channel
    DAC_OUTPUT_MONO_R right channel
    DAC_OUTPUT_LR stereo
    DAC_OUTPUT_MONO_LR_DIFF Mono differential output
*/
#define TCFG_AUDIO_DAC_CONNECT_MODE    DAC_OUTPUT_LR



#define AUDIO_OUTPUT_WAY_DAC        0
#define AUDIO_OUTPUT_WAY_IIS        1
#define AUDIO_OUTPUT_WAY_FM         2
#define AUDIO_OUTPUT_WAY_HDMI       3
#define AUDIO_OUTPUT_WAY_SPDIF      4
#define AUDIO_OUTPUT_WAY_BT      	5	// bt emitter
#define AUDIO_OUTPUT_WAY_DONGLE		7
#define AUDIO_OUTPUT_WAY            AUDIO_OUTPUT_WAY_DAC
#define LINEIN_INPUT_WAY            LINEIN_INPUT_WAY_ANALOG

#define AUDIO_OUTPUT_AUTOMUTE       0//ENABLE
/*
 *System volume type selection
 *Software digital volume refers to the sound obtained by pure software.
 *Hardware digital volume refers to the digital module inside the DAC that calculates the sound and outputs it.
 */
#define VOL_TYPE_DIGITAL		0	//Software digital volume
#define VOL_TYPE_ANALOG			1	//Hardware simulated volume
#define VOL_TYPE_AD				2	//Combined volume (analog and digital hybrid adjustment)
#define VOL_TYPE_DIGITAL_HW		3  	//Hardware digital volume
#define VOL_TYPE_DIGGROUP       4   //Independent channel digital volume

//Digital volume management is enabled for each decoding channel. It must be enabled when the volume type is vol type diggroup.
#define SYS_DIGVOL_GROUP_EN     DISABLE


#define SYS_VOL_TYPE            VOL_TYPE_ANALOG

#if  (SYS_VOL_TYPE == VOL_TYPE_DIGGROUP)
#undef SYS_DIGVOL_GROUP_EN
#define SYS_DIGVOL_GROUP_EN     ENABLE
#endif



/*
 *Use digital volume during calls
 *0: The call uses the same volume adjustment type as SYS_VOL_TYPE
 *1: Calls use digital volume adjustment, which is smoother
 */
#define TCFG_CALL_USE_DIGITAL_VOLUME		0

// Enable changing macros, and use the music volume for the prompt volume.
#define APP_AUDIO_STATE_WTONE_BY_MUSIC      (1)
// 0: The prompt tone does not use the default volume; 1: The default prompt volume value
#define TONE_MODE_DEFAULE_VOLUME            (0)

/*
 *Supports capacitor-saving MIC module
 *(1) To enable the capacitor-saving mic, you must first support the module: TCFG_SUPPORT_MIC_CAPLESS
 *(2) This module can only be enabled if it supports this module: TCFG_MIC_CAPLESS_ENABLE
 */
#define TCFG_SUPPORT_MIC_CAPLESS			ENABLE_THIS_MODULE
//Capacitor saving mic enable
#define TCFG_MIC_CAPLESS_ENABLE				DISABLE_THIS_MODULE
//Audio effects code link management
#define AUDIO_EFFECTS_DRC_AT_RAM			0
#define AUDIO_EFFECTS_REVERB_AT_RAM			0
#define AUDIO_EFFECTS_ECHO_AT_RAM			0
#define AUDIO_EFFECTS_AFC_AT_RAM			0
#define AUDIO_EFFECTS_EQ_AT_RAM				0
#define AUDIO_EFFECTS_NOISEGATE_AT_RAM		0
#define AUDIO_EFFECTS_MIC_EFFECT_AT_RAM		0
#define AUDIO_EFFECTS_MIC_STREAM_AT_RAM		0
#define AUDIO_EFFECTS_DEBUG_AT_RAM			0
#define AUDIO_EFFECTS_SURROUND_AT_RAM       0

//*********************************************************************************//
//                                  Charging box configuration (not supported) //
//*********************************************************************************//
#define TCFG_CHARGESTORE_ENABLE				DISABLE_THIS_MODULE       //Whether to support smart recharge warehouse
#define TCFG_TEST_BOX_ENABLE			    0
#define TCFG_CHARGESTORE_PORT				IO_PORTA_02               //The io port for communication between the headset and the charging station
#define TCFG_CHARGESTORE_UART_ID			IRQ_UART1_IDX             //Serial number used for communication

#ifdef AUDIO_PCM_DEBUG
#ifdef	TCFG_TEST_BOX_ENABLE
#undef 	TCFG_TEST_BOX_ENABLE
#define TCFG_TEST_BOX_ENABLE				0		//Because using pcm uses serial port 1
#endif
#endif/*AUDIO_PCM_DEBUG*/

//*********************************************************************************//
//                                  LED configuration //
//******************************************************************************
#if TCFG_ADKEY_LED_IO_REUSE
//Turn on ADKEY and LED IO multiplexing function, LED uses ADKEY_IO
#define TCFG_PWMLED_ENABLE					ENABLE_THIS_MODULE			//Whether to support PMW LED push light module
#define TCFG_PWMLED_IOMODE					LED_ONE_IO_MODE				//Led mode, single io or two io push lights
#define TCFG_PWMLED_PIN						TCFG_ADKEY_PORT						//io port used by Led

#else

#define TCFG_PWMLED_ENABLE					0//ENABLE __THIS_MODULE //Whether to support PWM LED push light module
#define TCFG_PWMLED_IOMODE					LED_ONE_IO_MODE				//Led mode, single io or two io push lights
#define TCFG_PWMLED_PIN						IO_PORTB_06					//io port used by Led

#endif

#define TCFG_COLORLED_ENABLE				0//Enable this moudle //Whether to support colorful light module
#define TCFG_COLOR_RED_PIN					IO_PORTB_07
#define TCFG_COLOR_GREE_PIN					IO_PORTB_06
#define TCFG_COLOR_BLUE_PIN					IO_PORTC_05

#if TCFG_COLORLED_ENABLE
#undef AUDIO_OUTPUT_AUTOMUTE
#define AUDIO_OUTPUT_AUTOMUTE       		ENABLE	///COLOR_LED must enable AUTOMUTE for detecting energy
#endif


//*********************************************************************************//
//                                  UI configuration //
//*********************************************************************************//
#define TCFG_UI_ENABLE 						0//DISABLE_THIS_MODULE //UI master switch
#define CONFIG_UI_STYLE                     STYLE_JL_LED7
#define TCFG_UI_LED7_ENABLE 			 	ENABLE_THIS_MODULE 	//UI uses LED7 display
// #define TCFG_UI_LCD_SEG3X9_ENABLE ENABLE_THIS_MODULE //UI uses LCD segment code screen display
// #define TCFG_LCD_ST7735S_ENABLE ENABLE_THIS_MODULE
// #define TCFG_LCD_ST7789VW_ENABLE ENABLE_THIS_MODULE
#define TCFG_SPI_LCD_ENABLE                 DISABLE_THIS_MODULE //spi lcd switch
#define TCFG_TFT_LCD_DEV_SPI_HW_NUM			 1// 1: SPI1 2: SPI2 Configure the SPI port selected by LCD

//*********************************************************************************//
//                                  Clock configuration //
//*********************************************************************************//
#define TCFG_CLOCK_SYS_SRC					SYS_CLOCK_INPUT_PLL_BT_OSC   //System clock source selection
#define TCFG_CLOCK_SYS_HZ					24000000                     //System clock settings
#define TCFG_CLOCK_OSC_HZ					24000000                     //External crystal oscillator frequency setting
#define TCFG_CLOCK_MODE                     CLOCK_MODE_ADAPTIVE

//*********************************************************************************//
//                                  Low power configuration //
//*********************************************************************************//
#define TCFG_LOWPOWER_POWER_SEL				PWR_LDO15                    //Power mode settings, optional dcdc and ldo
#define TCFG_LOWPOWER_BTOSC_DISABLE			0                            //Whether btosc is maintained in low power mode
#define TCFG_LOWPOWER_LOWPOWER_SEL			0//SLEEP_EN //Whether the chip enters powerdown in SNIFF state

//Vddio dynamically sets gears
#define TCFG_VDDIO_SET_DYNAMIC_EN           DISABLE //After enabling, there will be slight noise during the switching process.
#define TCFG_VDDIO_DEV_MOUNT_LEVEL          VDDIOM_VOL_34V
#define TCFG_VDDIO_DEV_ACCESS_LEVEL         VDDIOM_VOL_34V

/*Strong VDDIO level configuration, optional:
    VDDIOM_VOL_20V VDDIOM_VOL_22V VDDIOM_VOL_24V VDDIOM_VOL_26V
    VDDIOM_VOL_30V VDDIOM_VOL_30V VDDIOM_VOL_32V VDDIOM_VOL_34V*/
#if TCFG_VDDIO_SET_DYNAMIC_EN
//The voltage difference between the value set by VDDIO and vbat must be greater than about 300mv, otherwise DAC noise will occur.
//VDDIO is dynamically loaded in TCFG_VDDIO_DEV_MOUNT_LEVEL, TCFG_VDDIO_DEV_ACCESS_LEVEL,
//TCFG_LOWPOWER_VDDIOM_LEVEL direct switch
#define TCFG_LOWPOWER_VDDIOM_LEVEL			VDDIOM_VOL_30V
#else
//The voltage difference between the value set by VDDIO and vbat must be greater than about 300mv, otherwise DAC noise will occur.
#if ((TCFG_SD0_ENABLE) ||(TCFG_SD1_ENABLE))
#define TCFG_LOWPOWER_VDDIOM_LEVEL			VDDIOM_VOL_34V    //The voltage difference between the value set by VDDIO and vbat must be greater than about 300mv, otherwise DAC noise will occur.
#else
#define TCFG_LOWPOWER_VDDIOM_LEVEL			VDDIOM_VOL_32V    //The voltage difference between the value set by VDDIO and vbat must be greater than about 300mv, otherwise DAC noise will occur.
#endif
#endif
/*Weak VDDIO level configuration, optional:
    VDDIOW_VOL_21V VDDIOW_VOL_24V VDDIOW_VOL_28V VDDIOW_VOL_32V*/
#define TCFG_LOWPOWER_VDDIOW_LEVEL			VDDIOW_VOL_28V               //Weak vddio level configuration

//*********************************************************************************//
//                                  EQ configuration //
//*********************************************************************************//
#define TCFG_EQ_ENABLE                      	1     //Support eq function, eq is always enabled
#if TCFG_EQ_ENABLE
#define TCFG_BT_MUSIC_EQ_ENABLE             	1     //Support Bluetooth music eq
#define TCFG_PHONE_EQ_ENABLE                	1     //Support call near-end eq
#define TCFG_AEC_DCCS_EQ_ENABLE           	    1     // AEC DCCS
#define TCFG_AEC_UL_EQ_ENABLE           	    1     // AEC UL
#define TCFG_MUSIC_MODE_EQ_ENABLE           	1     //Support music mode eq
#define TCFG_LINEIN_MODE_EQ_ENABLE          	1     //Support linein near-end eq
#define TCFG_FM_MODE_EQ_ENABLE              	0     //Support fm mode eq
#define TCFG_SPDIF_MODE_EQ_ENABLE           	1     //Support spdif mode eq
#define TCFG_PC_MODE_EQ_ENABLE              	1     //Support pc mode eq
#define TCFG_AUDIO_OUT_EQ_ENABLE				0 	  //high bass eq
#define TCFG_AUDIO_MIC_EFFECT_POST_EQ_ENABLE	0	  //MIC sound effect post-EQ enable (includes DRC)


#define EQ_SECTION_MAX                      20//eq number of segments
#define TCFG_DYNAMIC_EQ_ENABLE              0     //Dynamic eq enable, connected after eq, 32bit width data needs to be input
#endif//TCFG_EQ_ENABLE

#define TCFG_DRC_ENABLE						0 	  //DRC always enabled
#define TCFG_AUDIO_MDRC_ENABLE              0     //Multi-band DRC enablement 0: Disable multi-band DRC, 1: Enable multi-band DRC 2: Enable multi-band DRC and do full-band DRC again after multi-band DRC
#if TCFG_DRC_ENABLE
#define TCFG_BT_MUSIC_DRC_ENABLE            1     //Support Bluetooth music drc
#define TCFG_MUSIC_MODE_DRC_ENABLE          1     //Support music mode drc
#define TCFG_LINEIN_MODE_DRC_ENABLE         1     //Support linein mode drc
#define TCFG_FM_MODE_DRC_ENABLE             0     //Support fm mode drc
#define TCFG_SPDIF_MODE_DRC_ENABLE          1     //Support spdif mode drc
#define TCFG_PC_MODE_DRC_ENABLE             1     //Support pc mode drc
#define TCFG_AUDIO_OUT_DRC_ENABLE			0 	  //drc after treble and bass eq
#define TCFG_PHONE_DRC_ENABLE               0     //Support call near-end DRC (downlink DRC)
#endif//TCFG_DRC_ENABLE

#define LINEIN_MODE_SOLE_EQ_EN              0  //Does Linein mode require independent eq and drc?

//*********************************************************************************//
//                          New speaker configuration tool && tuning tool //
//*********************************************************************************//
#define TCFG_SOUNDBOX_TOOL_ENABLE			DISABLE		  	//Whether to support the speaker online configuration tool
#define TCFG_EFFECT_TOOL_ENABLE				DISABLE		  	//Whether to support online audio debugging, to enable this item you also need to enable eq total enable tcfg eq enabl,
#define TCFG_NULL_COMM						0				//unsupported communication
#define TCFG_UART_COMM						1				//Serial communication
#define TCFG_USB_COMM						2				//Usb communication
#if (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_EFFECT_TOOL_ENABLE)
#define TCFG_COMM_TYPE						TCFG_USB_COMM	//Communication method selection
#else
#define TCFG_COMM_TYPE						TCFG_NULL_COMM
#endif
#define TCFG_ONLINE_TX_PORT					IO_PORT_DP      //Uart mode debugging tx port selection
#define TCFG_ONLINE_RX_PORT					IO_PORT_DM      //Uart mode debugging rx port selection
#define TCFG_ONLINE_ENABLE                  (TCFG_EFFECT_TOOL_ENABLE)    //Whether to support the sound effect online debugging function

/*************************************Non-user configuration area*************************************/
#if (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_ONLINE_ENABLE)
#if TCFG_COMM_TYPE == TCFG_UART_COMM
#undef TCFG_UDISK_ENABLE
#define TCFG_UDISK_ENABLE 0
#undef TCFG_SD0_PORTS
#define TCFG_SD0_PORTS 'D'
#endif
#endif

#include "usb_std_class_def.h"
#if (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_EFFECT_TOOL_ENABLE)
#if (TCFG_COMM_TYPE == TCFG_USB_COMM)
#define TCFG_USB_CDC_BACKGROUND_RUN         ENABLE
#if (TCFG_USB_CDC_BACKGROUND_RUN && (!TCFG_PC_ENABLE))
#undef TCFG_OTG_USB_DEV_EN
#define TCFG_OTG_USB_DEV_EN                 0
#endif
#endif
#if (TCFG_COMM_TYPE == TCFG_UART_COMM)
#define TCFG_USB_CDC_BACKGROUND_RUN         DISABLE
#endif
#endif
/**********************************************************************************/


//*********************************************************************************//
//                                  Reverb configuration //
//*********************************************************************************//
#define TCFG_MIC_EFFECT_ENABLE       0//DISABLE
#define TCFG_MIC_EFFECT_START_DIR    0//Start the reverb directly when you turn on the computer

#define MIC_EFFECT_REVERB             1//reverberation
#define MIC_EFFECT_ECHO               2//echo
#define MIC_EFFECT_REVERB_ECHO        3//Reverb+Echo
#define MIC_EFFECT_MEGAPHONE          4//Loudspeaker
// #define TCFG_MIC_EFFECT_SEL MIC_EFFECT_REVERB
#define TCFG_MIC_EFFECT_SEL           MIC_EFFECT_ECHO


#define CALLING_MIC_EFFECT_DISABLE            DISABLE //Whether to turn off reverberation during the call 1 turns off 0 does not turn off; //After setting to 1, the default TCFG_AEC_ENABLE setting will be used
#define TCFG_MIC_VOICE_CHANGER_ENABLE         DISABLE  //Voice changing module enabled
#define TCFG_MIC_AUTOTUNE_ENABLE              DISABLE//Electronic music module enable
#define TCFG_MIC_TUNNING_EQ_ENABLE            DISABLE//Reverb treble and bass enable
/*************************************Non-user configuration area*************************************/
#if TCFG_MIC_EFFECT_ENABLE
#undef EQ_SECTION_MAX
#define EQ_SECTION_MAX 25
#undef AUDIO_EFFECTS_DRC_AT_RAM
#define AUDIO_EFFECTS_DRC_AT_RAM 1  //Turn on reverb, drc, put ram

#if (!CALLING_MIC_EFFECT_DISABLE)
#ifdef TCFG_AEC_ENABLE
#undef TCFG_AEC_ENABLE
#define TCFG_AEC_ENABLE 0
#endif
#endif//TCFG_AEC_ENABLE

#if TCFG_DYNAMIC_EQ_ENABLE
#undef TCFG_DYNAMIC_EQ_ENABLE
#define TCFG_DYNAMIC_EQ_ENABLE 0
#endif

#if TCFG_AUDIO_MDRC_ENABLE
#undef TCFG_AUDIO_MDRC_ENABLE
#define TCFG_AUDIO_MDRC_ENABLE 0
#endif
#if !TCFG_EQ_ENABLE
#undef TCFG_EQ_ENABLE
#define TCFG_EQ_ENABLE 1//Reverb must be turned on eq
#endif
#if !TCFG_DRC_ENABLE
#undef TCFG_DRC_ENABLE
#define TCFG_DRC_ENABLE 1//Reverb must be turned on drc
#endif

#endif
/**********************************************************************************/

#define TCFG_MIC_DODGE_EN  0//Is dodge enabled?


#define TCFG_REVERB_SAMPLERATE_DEFUAL  (44100)
#define MIC_EFFECT_SAMPLERATE			(44100L)

#if TCFG_MIC_EFFECT_ENABLE
#undef MIC_SamplingFrequency
#define     MIC_SamplingFrequency         1
#undef MIC_AUDIO_RATE
#define     MIC_AUDIO_RATE              MIC_EFFECT_SAMPLERATE
#undef  SPK_AUDIO_RATE
#define SPK_AUDIO_RATE                  TCFG_REVERB_SAMPLERATE_DEFUAL
#endif




/*********The amplifier function uses the mic_effect.c reverberation process, and the function selection is in effect_reg.c ***********/
/*********Configure the MIC_EFFECT_CONFIG macro definition*************************************/
#define TCFG_LOUDSPEAKER_ENABLE            DISABLE //Amplifier function enabled
#define TCFG_USB_MIC_ECHO_ENABLE           DISABLE //Cannot be turned on at the same time as tcfg mic effect enable
#define TCFG_USB_MIC_DATA_FROM_MICEFFECT   DISABLE //Make sure the reverb is turned on before turning on the usbmic
#define TCFG_KARAOKE_EARPHONE              DISABLE

//*********************************************************************************//
//                                  g-sensor configuration //
//*********************************************************************************//
#define TCFG_GSENSOR_ENABLE                       0     //G sensor enable
#define TCFG_DA230_EN                             0
#define TCFG_SC7A20_EN                            0
#define TCFG_STK8321_EN                           0
#define TCFG_GSENOR_USER_IIC_TYPE                 0     //0: Software IIC 1: Hardware IIC

//*********************************************************************************//
//                                  System configuration //
//*********************************************************************************//
#define TCFG_AUTO_SHUT_DOWN_TIME		    0   //Automatic shutdown time when there is no Bluetooth connection
#define TCFG_SYS_LVD_EN						1   //Power detection enable
#define TCFG_POWER_ON_NEED_KEY				0	  //Do you need to press the button to start the configuration?
#define TWFG_APP_POWERON_IGNORE_DEV         4000//Ignore the mounted device when powering on. If it is 0, it will not be ignored. If it is not 0, it will be ignored for n milliseconds.

//*********************************************************************************//
//                                  AI configuration //
//*********************************************************************************//
#define CONFIG_APP_BT_ENABLE // AI function, process master switch

///Note: Only choose one of the following function configurations
#ifdef CONFIG_APP_BT_ENABLE
#define    SMART_BOX_EN 			 0
#define    TRANS_DATA_EN             0
#define	   ANCS_CLIENT_EN			 0
#define	   BLE_CLIENT_EN 			 0
#define	   AI_APP_PROTOCOL 			 1
#define    TUYA_DEMO_EN              0
#else
#define    SMART_BOX_EN 			 0
#define    TRANS_DATA_EN             0
#define	   ANCS_CLIENT_EN			 0
#define	   BLE_CLIENT_EN 			 0
#define    AI_APP_PROTOCOL           0
#define    TUYA_DEMO_EN              0
#endif

///Note: Does the corresponding third-party application platform need to support voice reporting? If so, please enable BT_MIC_EN.
//The corresponding speech coding parameters are defined in mic_rec.c
#define BT_MIC_EN                    	1

#if (SMART_BOX_EN)                       //Rcsp needs to open ble
#define CONFIG_DOUBLE_BANK_ENABLE    0
#define RCSP_UPDATE_EN		         1     //Whether to support rcsp upgrade
#define OTA_TWS_SAME_TIME_ENABLE     0     //Whether to support tws synchronous upgrade
#define UPDATE_MD5_ENABLE            1     //Does the upgrade support md5 verification?
#define RCSP_FILE_OPT				 1
#define JL_EARPHONE_APP_EN			 1
#define TCFG_LFN_EN					 1
#define TCFG_BS_DEV_PATH_EN			 1
#else
#define CONFIG_DOUBLE_BANK_ENABLE    1
#define OTA_TWS_SAME_TIME_ENABLE     0
#define RCSP_UPDATE_EN               0
#define UPDATE_MD5_ENABLE            0     //Does the upgrade support md5 verification?
#define RCSP_FILE_OPT				 0
#define JL_EARPHONE_APP_EN			 0
#endif

#if RCSP_UPDATE_EN
#define APP_UPDATE_EN                0    //If you need to use the app to upgrade, you need to turn on this macro.
#else
#define APP_UPDATE_EN                0    //If customers need to develop their own app upgrade protocol, they need to open this macro and provide read\seek and other interfaces required for upgrade. Please refer to the documentation for details.
#endif


//*********************************************************************************//
//                                  Bluetooth configuration //
//*********************************************************************************//
#define TCFG_USER_TWS_ENABLE                 1   //Tws function enabled
#if TCFG_USER_TWS_ENABLE
#undef CONFIG_DOUBLE_BANK_ENABLE
#define CONFIG_DOUBLE_BANK_ENABLE    0
#endif
#ifdef CONFIG_APP_BT_ENABLE
#define TCFG_USER_BLE_ENABLE                      1   //Dual-mode project, ble function is enabled by default
#else
#define TCFG_USER_BLE_ENABLE                      0   //Ble function enabled
#endif
#define TCFG_USER_BT_CLASSIC_ENABLE         1   //Classic Bluetooth function enabled
#define TCFG_BT_SUPPORT_AAC                 0   //Aac format support
#define TCFG_USER_EMITTER_ENABLE            0   //(Not supported yet) emitter function enabled
#define TCFG_BT_SNIFF_ENABLE                0   //bt sniff function enabled

#define USER_SUPPORT_PROFILE_SPP    1
#define USER_SUPPORT_PROFILE_HFP    1
#define USER_SUPPORT_PROFILE_A2DP   1
#define USER_SUPPORT_PROFILE_AVCTP  1
#define USER_SUPPORT_PROFILE_HID    0
#define USER_SUPPORT_PROFILE_PNP    1
#define USER_SUPPORT_PROFILE_PBAP   0

//Bluetooth multi-connection
#if TCFG_USER_BLE_ENABLE
//spp+le combination enable, please pay attention to the use of RAM if you open it more
//le dolian
#define TRANS_MULTI_BLE_EN                0 //Bluetooth ble multi-link: 1 master and 1 slave, or 2 masters
#define TRANS_MULTI_BLE_SLAVE_NUMS        1 //range(0~1)
#define TRANS_MULTI_BLE_MASTER_NUMS       1 //range(0~2)
#endif

#if TRANS_MULTI_BLE_EN && SMART_BOX_EN
#error "please close usb one enalbe"
#endif

#if TCFG_USER_TWS_ENABLE
#define TCFG_BD_NUM						    1   //Configuration of the number of connected devices
#define TCFG_AUTO_STOP_PAGE_SCAN_TIME       0   //Configure the time for automatically closing PAGE SCAN after the first one-to-two device is connected (unit: minutes)
#define TCFG_USER_ESCO_SLAVE_MUTE           1   //The slave makes a sound when talking to the box
#else
#define TCFG_BD_NUM						    1   //Configuration of the number of connected devices
#define TCFG_AUTO_STOP_PAGE_SCAN_TIME       0 //Configure the time for automatically closing PAGE SCAN after the first one-to-two device is connected (unit: minutes)
#define TCFG_USER_ESCO_SLAVE_MUTE           0   //The slave makes a sound when talking to the box
#endif

#define BT_INBAND_RINGTONE                  0   //Whether to play the phone’s own ringtone
#define BT_PHONE_NUMBER                     1   //Whether to play the incoming call number
#define BT_SUPPORT_DISPLAY_BAT              1   //Whether to enable power detection
#define BT_SUPPORT_MUSIC_VOL_SYNC           0   //Whether to enable volume synchronization

#if BT_SUPPORT_MUSIC_VOL_SYNC

//Volume synchronization function is not supported yet

#error "not support!!!"
#endif//

#if (AI_APP_PROTOCOL)
#define TCFG_BLUETOOTH_BACK_MODE			0
#else
#define TCFG_BLUETOOTH_BACK_MODE			1	//background mode
#endif

#if (TCFG_BLUETOOTH_BACK_MODE == 0)
#if TCFG_USER_TWS_ENABLE
#undef TCFG_MEDIA_LIB_USE_MALLOC
#define TCFG_MEDIA_LIB_USE_MALLOC		   1
#else

//696 Non-background decoding library space uses overlay
#ifdef TCFG_MEDIA_LIB_USE_MALLOC
#undef TCFG_MEDIA_LIB_USE_MALLOC
#define TCFG_MEDIA_LIB_USE_MALLOC			0
#endif//TCFG_MEDIA_LIB_USE_MALLOC
#endif//TCFG_USER_TWS_ENABLE
#endif//(TCFG_BLUETOOTH_BACK_MODE == 0)

#if (TCFG_USER_TWS_ENABLE && TCFG_BLUETOOTH_BACK_MODE) && (TCFG_BT_SNIFF_ENABLE==0) && defined(CONFIG_LOCAL_TWS_ENABLE)
#define TCFG_DEC2TWS_ENABLE					0
#define TCFG_PCM_ENC2TWS_ENABLE				0
#define TCFG_TONE2TWS_ENABLE				0
#else
#define TCFG_DEC2TWS_ENABLE					0
#define TCFG_PCM_ENC2TWS_ENABLE				0
#define TCFG_TONE2TWS_ENABLE				0
#endif



#if (APP_ONLINE_DEBUG && !USER_SUPPORT_PROFILE_SPP)
#error "NEED ENABLE USER_SUPPORT_PROFILE_SPP!!!"
#endif


//*********************************************************************************//
//                                  linein configuration //
//*********************************************************************************//
#define TCFG_LINEIN_ENABLE					TCFG_APP_LINEIN_EN	// linein enable
// #define TCFG_LINEIN_LADC_IDX 0 //ladc channel used by linein, corresponding to ladc_list
#define TCFG_LINEIN_LR_CH					AUDIO_LIN0L_CH
#define TCFG_LINEIN_CHECK_PORT				IO_PORTB_01			// Linein detectionio
#define TCFG_LINEIN_PORT_UP_ENABLE        	1					// Detect io pull-up enable
#define TCFG_LINEIN_PORT_DOWN_ENABLE       	0					// Detect io pull-down enable
#define TCFG_LINEIN_AD_CHANNEL             	NO_CONFIG_PORT		// Detect whether io uses ad detection
#define TCFG_LINEIN_VOLTAGE                	0					// Threshold during Ad detection
#if(TCFG_MIC_EFFECT_ENABLE)
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG
#else
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ADC//LINEIN_INPUT_WAY_ANALOG
#endif
#define TCFG_LINEIN_MULTIPLEX_WITH_FM		DISABLE 				// Linein foot and FM foot are reused
#define TCFG_LINEIN_MULTIPLEX_WITH_SD		DISABLE 				// Linein detection and SD cmd reuse
#define TCFG_LINEIN_SD_PORT		            0// 0:sd0 1:sd1 //Select the reused sd

//*********************************************************************************//
//                                  music configuration //
//*********************************************************************************//
#define TCFG_DEC_G729_ENABLE                ENABLE
#define TCFG_DEC_MP3_ENABLE					ENABLE
#define TCFG_DEC_WMA_ENABLE					ENABLE
#define TCFG_DEC_WAV_ENABLE					ENABLE
#define TCFG_DEC_FLAC_ENABLE				DISABLE
#define TCFG_DEC_APE_ENABLE					DISABLE
#define TCFG_DEC_M4A_ENABLE					DISABLE
#define TCFG_DEC_ALAC_ENABLE				DISABLE
#define TCFG_DEC_AMR_ENABLE					DISABLE
#define TCFG_DEC_DTS_ENABLE					DISABLE
#define TCFG_DEC_MIDI_ENABLE                DISABLE
#define TCFG_DEC_G726_ENABLE                DISABLE
#define TCFG_DEC_MTY_ENABLE					DISABLE
#define TCFG_DEC_WTGV2_ENABLE				DISABLE


#define TCFG_DEC_ID3_V1_ENABLE				DISABLE
#define TCFG_DEC_ID3_V2_ENABLE				DISABLE
#define TCFG_DEC_DECRYPT_ENABLE				DISABLE
#define TCFG_DEC_DECRYPT_KEY				(0x12345678)

////<variable speed and pitch
#define TCFG_SPEED_PITCH_ENABLE             DISABLE//
//*********************************************************************************//
//                                  fm configuration //
//*********************************************************************************//
#define TCFG_FM_ENABLE							TCFG_APP_FM_EN // fm enable
#define TCFG_FM_INSIDE_ENABLE					DISABLE
#define TCFG_FM_RDA5807_ENABLE					DISABLE
#define TCFG_FM_BK1080_ENABLE					DISABLE
#define TCFG_FM_QN8035_ENABLE					DISABLE

#define TCFG_FMIN_LADC_IDX				1				// The ladc channel used by Linein corresponds to ladc list
#define TCFG_FMIN_LR_CH					AUDIO_LIN1_LR
#define TCFG_FM_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG



#if (TCFG_FM_INSIDE_ENABLE && TCFG_FM_ENABLE)
#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN) || (TCFG_MIC_EFFECT_ENABLE) || (TCFG_USER_TWS_ENABLE))
#define TCFG_CODE_RUN_RAM_FM_MODE 					ENABLE_THIS_MODULE  	//FM mode code running ram
#else
#define TCFG_CODE_RUN_RAM_FM_MODE 					ENABLE_THIS_MODULE  	//FM mode code running ram
#endif
#else
#define TCFG_CODE_RUN_RAM_FM_MODE 					DISABLE_THIS_MODULE 	//FM mode code running ram
#endif /*(TCFG_FM_INSIDE_ENABLE && TCFG_FM_ENABLE)*/

#if (TCFG_CODE_RUN_RAM_FM_MODE && TCFG_UI_ENABLE)
#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN))
#undef TCFG_LED7_RUN_RAM
#define TCFG_LED7_RUN_RAM 					        DISABLE_THIS_MODULE 	//LED7 runs ram without blocking interrupts (needs to occupy around 2k ram)
#else
#undef TCFG_LED7_RUN_RAM
#define TCFG_LED7_RUN_RAM 					        ENABLE_THIS_MODULE 	//LED7 runs ram without blocking interrupts (needs to occupy around 2k ram)
#endif
#endif /*(TCFG_CODE_RUN_RAM_FM_MODE && TCFG_UI_ENABLE)*/

#if TCFG_CODE_RUN_RAM_FM_MODE
#define TCFG_CODE_RUN_OVERLAY_FM_MODE               ENABLE_THIS_MODULE      //After enabling, the fm module code runs overlay ram, otherwise it runs malloc ram.
#else
#define TCFG_CODE_RUN_OVERLAY_FM_MODE               DISABLE_THIS_MODULE
#endif

//*********************************************************************************//
//                                  fm emitter configuration (not supported) //
//*********************************************************************************//
#define TCFG_APP_FM_EMITTER_EN                  DISABLE_THIS_MODULE
#define TCFG_FM_EMITTER_INSIDE_ENABLE			DISABLE
#define TCFG_FM_EMITTER_AC3433_ENABLE			DISABLE
#define TCFG_FM_EMITTER_QN8007_ENABLE			DISABLE
#define TCFG_FM_EMITTER_QN8027_ENABLE			DISABLE

//*********************************************************************************//
//                                  rtc configuration (not supported) //
//*********************************************************************************//
#define TCFG_RTC_ENABLE						TCFG_APP_RTC_EN

#if TCFG_RTC_ENABLE
#define TCFG_USE_VIRTUAL_RTC                   ENABLE
#else
#define TCFG_USE_VIRTUAL_RTC                   DISABLE
#endif


// 0 -Old alarm clock, only supports sound alarms
// 1 -New alarm clock, you can choose notification sound or device music as alarm clock
#define CUR_RTC_ALARM_MODE				1


//*********************************************************************************//
//                                  SPDIF & ARC configuration (not supported) //
//*********************************************************************************//
#define TCFG_SPDIF_ENABLE                       TCFG_APP_SPDIF_EN
#define TCFG_SPDIF_OUTPUT_ENABLE                ENABLE
#define TCFG_HDMI_ARC_ENABLE                    ENABLE
#define TCFG_HDMI_CEC_PORT                      IO_PORTA_02
//*************************************************************************************************//
//                                  IIS deployment //
//*************************************************************************************************//
#define TCFG_IIS_ENABLE                       DISABLE_THIS_MODULE
#define TCFG_IIS_OUTPUT_EN                    ENABLE //
#define TCFG_IIS_OUTPUT_PORT                  (0) // 0:portA  1:portB
#define TCFG_IIS_OUTPUT_CH_NUM                1 //0:mono,1:stereo
#define TCFG_IIS_OUTPUT_SR                    44100
#define TCFG_IIS_OUTPUT_DATAPORT_SEL          (BIT(0)|BIT(1))

#define TCFG_IIS_INPUT_EN                    DISABLE
#define TCFG_IIS_INPUT_PORT                  (0) // 0:portA  1:portB
#define TCFG_IIS_INPUT_CH_NUM                1 //0:mono,1:stereo
#define TCFG_IIS_INPUT_SR                    44100
#define TCFG_IIS_INPUT_DATAPORT_SEL          (BIT(0))
//*********************************************************************************//
//                                  fat file system configuration //
//*********************************************************************************//
#define CONFIG_FATFS_ENABLE					ENABLE



//*********************************************************************************//
//                                  REC configuration //
//*********************************************************************************//
#define TCFG_LINEIN_REC_EN					DISABLE
#define	 TCFG_MIXERCH_REC_EN				DISABLE
#define TCFG_MIC_REC_PITCH_EN               DISABLE
#define TCFG_MIC_REC_REVERB_EN              DISABLE


//*********************************************************************************//
//                                  encoder configuration //
//*********************************************************************************//
#define TCFG_ENC_CVSD_ENABLE                ENABLE
#define TCFG_ENC_MSBC_ENABLE                ENABLE
#define TCFG_ENC_MP3_ENABLE                 DISABLE
#define TCFG_ENC_ADPCM_ENABLE               DISABLE
#define TCFG_ENC_SBC_ENABLE                 DISABLE
#define TCFG_ENC_OPUS_ENABLE                ENABLE
#define TCFG_ENC_SPEEX_ENABLE               ENABLE

//*********************************************************************************//

//*********************************************************************************//
//                                 Power switching configuration //
//*********************************************************************************//

#define CONFIG_PHONE_CALL_USE_LDO15	    1

//*********************************************************************************//
//                                Vocal cancellation enabled
//*********************************************************************************//
#define AUDIO_VOCAL_REMOVE_EN       0

///*********************************************************************************//
//          After equal loudness is turned on, you need to fix the analog volume and adjust the software digital volume.
//          Equal loudness is implemented using eq. In the same data stream, if equal loudness is turned on, please enable eq and turn off other eq, such as Bluetooth mode eq.
//*********************************************************************************//
#define AUDIO_EQUALLOUDNESS_CONFIG  0  //Equal loudness, does not support four channels

///*********************************************************************************//
//          Surround sound enabled
//*********************************************************************************//
#define AUDIO_SURROUND_CONFIG     0//3d surround

#define AUDIO_VBASS_CONFIG        0//Virtual bass, virtual bass does not support four channels
#define AUDIO_SPECTRUM_CONFIG     0  //Frequency response energy value acquisition interface
#define AUDIO_MIDI_CTRL_CONFIG    0  //Midi electronic keyboard interface enable


#if AUDIO_VBASS_CONFIG
#undef AUDIO_EFFECTS_VBASS_AT_RAM
#define AUDIO_EFFECTS_VBASS_AT_RAM 1
#undef  AUDIO_EFFECTS_DRC_AT_RAM
#define AUDIO_EFFECTS_DRC_AT_RAM 1
#undef AUDIO_EFFECTS_EQ_AT_RAM
#define AUDIO_EFFECTS_EQ_AT_RAM 1
#endif
#if TCFG_AUDIO_OUT_EQ_ENABLE
#undef  AUDIO_EFFECTS_DRC_AT_RAM
#define AUDIO_EFFECTS_DRC_AT_RAM 1
#undef AUDIO_EFFECTS_EQ_AT_RAM
#define AUDIO_EFFECTS_EQ_AT_RAM 1
#endif

#if !TCFG_DRC_ENABLE
#undef  AUDIO_EFFECTS_DRC_AT_RAM
#define AUDIO_EFFECTS_DRC_AT_RAM 0
#endif
#if !TCFG_EQ_ENABLE
#undef AUDIO_EFFECTS_EQ_AT_RAM
#define AUDIO_EFFECTS_EQ_AT_RAM 0
#endif

//*********************************************************************************//
//                               Decoding independent task settings requires additional RAM, use with caution!
//*********************************************************************************//
#if (TCFG_MIC_EFFECT_ENABLE && (TCFG_DEC_APE_ENABLE || TCFG_DEC_FLAC_ENABLE || TCFG_DEC_DTS_ENABLE))
#define TCFG_AUDIO_DEC_OUT_TASK				1	// Decoding uses a separate task for output
#else
#define TCFG_AUDIO_DEC_OUT_TASK				0	// Decoding uses a separate task for output
#endif
#if TCFG_EFFECT_TOOL_ENABLE
#undef TCFG_MEDIA_LIB_USE_MALLOC
#define TCFG_MEDIA_LIB_USE_MALLOC			1
#endif

//*********************************************************************************//
//                                 Compilation warning //
//*********************************************************************************//
#if ((ANCS_CLIENT_EN || TRANS_DATA_EN || ((TCFG_ONLINE_TX_PORT == IO_PORT_DP) && (TCFG_COMM_TYPE == TCFG_UART_COMM) && TCFG_ONLINE_ENABLE) || ((TCFG_ONLINE_TX_PORT == IO_PORT_DP) && (TCFG_COMM_TYPE == TCFG_UART_COMM) && TCFG_SOUNDBOX_TOOL_ENABLE)) && (TCFG_PC_ENABLE || TCFG_UDISK_ENABLE || TCFG_SD0_PORTS == 'E'))
#error "eq online adjust enable, plaease close usb marco  and sdcard port not e!!!"
#endif// ((TRANS_DATA_EN || TCFG_ONLINE_ENABLE) && (TCFG_PC_ENABLE || TCFG_UDISK_ENABLE))

#if ((TCFG_COMM_TYPE == TCFG_UART_COMM) && TCFG_ONLINE_ENABLE) && (TCFG_PC_ENABLE || TCFG_UDISK_ENABLE)
#error "eq online adjust enable, plaease close usb marco"
#endif// ((TCFG_ONLINE_ENABLE) && (TCFG_PC_ENABLE || TCFG_UDISK_ENABLE))

#if ((TCFG_COMM_TYPE == TCFG_UART_COMM) && TCFG_SOUNDBOX_TOOL_ENABLE ) && TCFG_PC_ENABLE
#error "soundbox tool enable, plaease close pc marco"
#endif// (TCFG_SOUNDBOX_TOOL_ENABLE) && (TCFG_PC_ENABLE)

#if TCFG_UI_ENABLE
#if ((TCFG_SPI_LCD_ENABLE &&  TCFG_CODE_FLASH_ENABLE) && (TCFG_FLASH_DEV_SPI_HW_NUM == TCFG_TFT_LCD_DEV_SPI_HW_NUM))
#error "flash spi port == lcd spi port, please close one !!!"
#endif//((TCFG_SPI_LCD_ENABLE &&  TCFG_CODE_FLASH_ENABLE) && (TCFG_FLASH_DEV_SPI_HW_NUM == TCFG_TFT_LCD_DEV_SPI_HW_NUM))
#endif//TCFG_UI_ENABLE

#if((TRANS_DATA_EN + DUEROS_DMA_EN + ANCS_CLIENT_EN) > 1)
#error "they can not enable at the same time,just select one!!!"
#endif//(TRANS_DATA_EN && DUEROS_DMA_EN)

#if (TCFG_DEC2TWS_ENABLE && (TCFG_APP_RECORD_EN || TCFG_APP_RTC_EN ||TCFG_DRC_ENABLE))
#error "The pair supports audio source forwarding, please turn off recording and other functions!!!"
#endif// (TCFG_DEC2TWS_ENABLE && (TCFG_APP_RECORD_EN || TCFG_APP_RTC_EN ||TCFG_DRC_ENABLE))

#if (TCFG_DRC_ENABLE && TCFG_MIC_EFFECT_ENABLE && (TCFG_DEC_APE_ENABLE || TCFG_DEC_FLAC_ENABLE || TCFG_DEC_DTS_ENABLE))
#error "Lossless format + reverb does not support DRC!!!"
#endif//(TCFG_MIC_EFFECT_ENABLE && (TCFG_DEC_APE_ENABLE || TCFG_DEC_FLAC_ENABLE || TCFG_DEC_DTS_ENABLE))

#if (TCFG_REVERB_DODGE_EN && (USER_DIGITAL_VOLUME_ADJUST_ENABLE == 0))
#error "To use the dodge function, enable custom digital volume adjustment!!!"
#endif
#if ((TCFG_NORFLASH_DEV_ENABLE || TCFG_NOR_FS_ENABLE) &&  TCFG_UI_ENABLE)
#error "Pin multiplexing issue, using norflash requires turning off UI!!!"
#endif


#if ((TCFG_APP_RECORD_EN) && (TCFG_USER_TWS_ENABLE))
#error "TWS does not support recording function for now"
#endif

#include "app_config.h"
#if ((TCFG_SD0_ENABLE) && (TCFG_SD0_PORTS == 'D') && ((RECORDER_MIX_EN) || (TCFG_SD0_DET_MODE == SD_CMD_DECT)))
/*
 1. If there is a recording function in FM mode, that is, when FM and SD work at the same time, then the SD IO cannot use the PB0, PB2, and PB3 ports.
 2. If the FM mode does not have the recording function, that is, FM and SD will not work at the same time, then the SD IO can use the PB0, PB2, and PB3 ports.
   But SD cannot use CMD detection. To use CLK or IO detection, this requires hardware support, such as a 3.3K resistor or sacrificing another pin for IO detection*
 */
#error "SD IO uses group D ports, causing interference with FM!!!"
#endif

#if ((SMART_BOX_EN) && (TCFG_MIC_EFFECT_ENABLE) && (TCFG_AUDIO_OUT_EQ_ENABLE))
/*
 *If the SMART_BOX_EN macro is turned on and the reverb, treble and bass and DRC functions are turned on at the same time, there will be insufficient memory when running in music mode.
 *After TCFG_AUDIO_OUT_EQ_ENABLE is turned off, the treble, bass and DRC functions will be turned off.
 * */
#error "Treble and bass cannot be used at the same time as reverb"
#endif//((SMART_BOX_EN) && (TCFG_MIC_EFFECT_ENABLE) && (TCFG_AUDIO_OUT_EQ_ENABLE))

#if ((TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0) && (SMART_BOX_EN))
#error "USB and SD card multiplexing cannot be enabled at the same time as smartbox"
#endif



/* #if (TCFG_EQ_ONLINE_ENABLE && (!TCFG_EFFECT_TOOL_ENABLE) || (!TCFG_EQ_ONLINE_ENABLE && (TCFG_EFFECT_TOOL_ENABLE))) */
// #error "Online debugging of sound effects requires enabling the tuning tool macro TCFG_EFFECT_TOOL_ENABLE"
/* #endif */

#if TCFG_DYNAMIC_EQ_ENABLE && !TCFG_DRC_ENABLE //After dynamic eq is enabled, drc needs to be connected for amplitude control.
#error "After enabling dynamic EQ, TCFG_DRC_ENABLE must be enabled to connect DRC for amplitude control"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && !TCFG_AUDIO_MDRC_ENABLE
#error "After enabling dynamic EQ, TCFG_AUDIO_MDRC_ENABLE must be enabled to connect multi-band DRC for amplitude control"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && TCFG_EQ_DIVIDE_ENABLE
#error "High-end speaker tuning does not support four channels"
#endif
#if TCFG_EQ_DIVIDE_ENABLE && (TCFG_AUDIO_DAC_CONNECT_MODE != DAC_OUTPUT_FRONT_LR_REAR_LR)
#error "eq effect independent, need to enable four-channel macro DAC_OUTPUT_FRONT_LR_REAR_LR"
#endif
#if SOUND_TRACK_2_P_X_CH_CONFIG && !TCFG_EQ_DIVIDE_ENABLE
#error  "2.1/2.2 channel, macro TCFG_EQ_DIVIDE_ENABLE needs to be enabled"
#endif
/* #if SOUND_TRACK_2_P_X_CH_CONFIG && TCFG_AUDIO_MDRC_ENABLE */
// #error "2.1/2.2 channel, multi-band drc is not supported"
/* #endif */
#if TCFG_MIC_VOICE_CHANGER_ENABLE && (TCFG_MIC_EFFECT_SEL != MIC_EFFECT_ECHO)
#error  "Voice changer currently only supports loading ECHO effect"
#endif
#if TCFG_USER_TWS_ENABLE && TCFG_MIC_EFFECT_ENABLE &&((TCFG_MIC_EFFECT_SEL != MIC_EFFECT_ECHO) && (TCFG_MIC_EFFECT_SEL != MIC_EFFECT_MEGAPHONE))
#error "tws only supports echo reverb or megaphone"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && (!AUDIO_VBASS_CONFIG)
#error "High-end speaker tuning requires enabling virtual bass AUDIO_VBASS_CONFIG"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && SOUND_TRACK_2_P_X_CH_CONFIG
#error "High-end speaker tuning does not support 2.1/2.2 channels"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && TCFG_MIC_EFFECT_ENABLE
#error "High-end speaker tuning does not support reverb"
#endif

#if MUSIC_EXT_EQ_AFTER_DRC && TCFG_DYNAMIC_EQ_ENABLE
#error "After enabling dynamic EQ, do not enable extended EQ MUSIC_EXT_EQ_AFTER_DRC"
#endif


#if TCFG_USER_TWS_ENABLE && (AUDIO_VBASS_CONFIG && TCFG_DRC_ENABLE)
#error "The pair of speakers does not support virtual bass."
#endif

#if TCFG_USER_TWS_ENABLE && (TCFG_DRC_ENABLE && AUDIO_EFFECTS_DRC_AT_RAM)&& (!TCFG_MIC_EFFECT_ENABLE)
#error "The box does not support DRC code to put RAM, you need to turn off the macro AUDIO_EFFECTS_DRC_AT_RAM"
#endif

#if TCFG_USER_TWS_ENABLE && (TCFG_EQ_ENABLE && AUDIO_EFFECTS_EQ_AT_RAM)&&(!TCFG_MIC_EFFECT_ENABLE)
#error "The pair of speakers does not support eq code in ram, need to disable macro AUDIO_EFFECTS_EQ_AT_RAM"
#endif

#if (CONFIG_CPU_BR25) && TCFG_AUDIO_MDRC_ENABLE
#error "AC696N does not support multi-band DRC"
#endif

#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN) && (AUDIO_VBASS_CONFIG && TCFG_DRC_ENABLE))
#error "AC696N does not support virtual bass and mixed recording at the same time"
#endif
#if AUDIO_VBASS_CONFIG && TCFG_AUDIO_OUT_EQ_ENABLE
#error "AC696N does not support virtual bass and treble and bass at the same time"
#endif
#if TCFG_AUDIO_OUT_DRC_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
#error "AC696N does not support treble and bass EQ and post-treble and bass DRC at the same time"
#endif

#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN) && (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_EFFECT_TOOL_ENABLE) && (TCFG_LED7_RUN_RAM))
#error "AC696N does not support mixed recording, online debugging tools, and UI code in RAM at the same time"
#endif

///<<<<Do not define all macro definitions after compilation warnings! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! !
///<<<<Do not define all macro definitions after compilation warnings! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! !

//*********************************************************************************//
//                                 End of configuration //
//*********************************************************************************//


#endif //CONFIG_BOARD_AC693X_DEMO
#endif //CONFIG_BOARD_AC693X_DEMO_CFG_H
