#ifndef CONFIG_BOARD_AC6965A_MH_M18_CFG_H
#define CONFIG_BOARD_AC6965A_MH_M18_CFG_H

#ifdef CONFIG_BOARD_AC6965A_MH_M18

#define CONFIG_SDFILE_ENABLE
#define CONFIG_FLASH_SIZE       (512 * 1024)

//*********************************************************************************//
//                              Configuration Start                                //
//*********************************************************************************//
#define ENABLE_THIS_MOUDLE					1
#define DISABLE_THIS_MOUDLE					0

#define ENABLE								1
#define DISABLE								0

#define LINEIN_INPUT_WAY_ANALOG      0
#define LINEIN_INPUT_WAY_ADC         1
#define LINEIN_INPUT_WAY_DAC         2

#define NO_CONFIG_PORT						(-1)

//*********************************************************************************//
//                             app configuration                                   //
//*********************************************************************************//
#define TCFG_APP_BT_EN			            1
#define TCFG_APP_MUSIC_EN			        0
#define TCFG_APP_LINEIN_EN					0
#define TCFG_APP_FM_EN					    0
#define TCFG_APP_PC_EN					    0
#define TCFG_APP_RTC_EN					    0
#define TCFG_APP_RECORD_EN				    0
#define TCFG_APP_SPDIF_EN                   0
//*********************************************************************************//
//                            PCM_DEBUG configuration                              //
//*********************************************************************************//

//#define AUDIO_PCM_DEBUG					  	//PCM UART debug, write card call data

//*********************************************************************************//
//                                 UART configuration                                        //
//*********************************************************************************//
#define TCFG_UART0_ENABLE					ENABLE_THIS_MOUDLE                     //UART print module enable
#define TCFG_UART0_RX_PORT					NO_CONFIG_PORT                         //UART receive pin (NO_CONFIG_PORT can be selected for printing)
#define TCFG_UART0_TX_PORT  				IO_PORTA_00                            //UART transmit pin 
#define TCFG_UART0_BAUDRATE  				1000000                                //UART baud rate 

//*********************************************************************************//
//                                 I2C configuration                               //
//*********************************************************************************//
/* Software I2C settings */
#define TCHFG_SOFT_I2C_ENABLE               DISABLE_THIS_MOUDLE                     //Software I2C enable
#define TCFG_SW_I2C0_CLK_PORT               IO_PORTB_00                             //Software I2C CLK pin
#define TCFG_SW_I2C0_DAT_PORT               IO_PORTB_03                             //Software I2C DAT pin
#define TCFG_SW_I2C0_DELAY_CNT              50                                      //I2C delay parameter, affects communication clock frequency

/*Hardware IIC port selection
  SCL SDA
  'A': IO_PORT_DP IO_PORT_DM
  'B': IO_PORTC_04 IO_PORTC_05
  'C': IO_PORTB_06 IO_PORTB_07
  'D': IO_PORTA_05 IO_PORTA_06
 */
#define TCHFG_HW_I2C_ENABLE                 DISABLE_THIS_MOUDLE                     //Hardware I2C enable
#define TCFG_HW_I2C0_PORTS                  'B'
#define TCFG_HW_I2C0_CLK                    100000                                  //Hardware I2C baud rate

//*********************************************************************************//
//                            Hardware SPI configuration                           //
//*********************************************************************************//
#define	TCFG_HW_SPI1_ENABLE		DISABLE_THIS_MOUDLE
//A group IO: DI: PB2 DO: PB1 CLK: PB0
//B group IO: DI: PC3 DO: PC5 CLK: PC4
#define TCFG_HW_SPI1_PORT		'A'
#define TCFG_HW_SPI1_BAUD		4000000L
#define TCFG_HW_SPI1_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI1_ROLE		SPI_ROLE_MASTER

#define	TCFG_HW_SPI2_ENABLE		DISABLE_THIS_MOUDLE
//Group A I: DI: PB8 C: PB10 CLK: PB9
//Group B I: DI: PA13 C: DM CLK: DP
#define TCFG_HW_SPI2_PORT		'A'
#define TCFG_HW_SPI2_BAUD		2000000L
#define TCFG_HW_SPI2_MODE		SPI_MODE_BIDIR_1BIT
#define TCFG_HW_SPI2_ROLE		SPI_ROLE_MASTER

//*********************************************************************************//
//                                 FLASH configuration                             //
//*********************************************************************************//
#define TCFG_NORFLASH_DEV_ENABLE		    DISABLE_THIS_MOUDLE //Need to disable SD0
#define TCFG_FLASH_DEV_SPI_HW_NUM			1// 1: SPI1    2: SPI2
#define TCFG_FLASH_DEV_SPI_CS_PORT	    	IO_PORTA_03


//*********************************************************************************//
//                          Charge parameter configuration                         //
//*********************************************************************************//
//Whether to support built-in chip charging
#define TCFG_CHARGE_ENABLE					DISABLE_THIS_MOUDLE
//Whether to support power-on charging
#define TCFG_CHARGE_POWERON_ENABLE			ENABLE
//Whether to support auto power-on when charging plug is removed
#define TCFG_CHARGE_OFF_POWERON_NE			ENABLE

#define TCFG_CHARGE_FULL_V					CHARGE_FULL_V_4202

#define TCFG_CHARGE_FULL_MA					CHARGE_FULL_mA_10

#define TCFG_CHARGE_MA						CHARGE_mA_60



//*********************************************************************************//
//                               SD configuration                                  //
//*********************************************************************************//
#define     SD_CMD_DECT 	0
#define     SD_CLK_DECT  	1
#define     SD_IO_DECT 		2

//Group A IO: CMD:PC4    CLK:PC5    DAT0:PC3 // Group D IO: CMD:PB2    CLK:PB0    DAT0:PB3
//Group B IO: CMD:PB6    CLK:PB7    DAT0:PB5 // Group E IO: CMD:PA4    CLK:PC5    DAT0:DM
//Group C IO: CMD:PA4    CLK:PA2    DAT0:PA3 // Group F IO: CMD:PB6    CLK:PB7    DAT0:PB4
#define TCFG_SD0_ENABLE						DISABLE_THIS_MOUDLE
#define TCFG_SD0_PORTS						'F'
#define TCFG_SD0_DAT_MODE					1//AC696x does not support 4-wire mode
#define TCFG_SD0_DET_MODE                   SD_CLK_DECT
#define TCFG_SD0_DET_IO 					IO_PORT_DM//Effective when SD_DET_MODE is 2
#define TCFG_SD0_DET_IO_LEVEL				0//IO check, 0: card detected at low level. 1: card detected at high level (external power). 2: card detected at high level (SD card power).
#define TCFG_SD0_CLK						(3000000*2L)

#define TCFG_SD0_SD1_USE_THE_SAME_HW	    DISABLE_THIS_MOUDLE
#if TCFG_SD0_SD1_USE_THE_SAME_HW
#define TCFG_SD1_ENABLE						1
#else
#define TCFG_SD1_ENABLE						0
#endif
#define TCFG_SD1_PORTS						'F'
#define TCFG_SD1_DAT_MODE					1//AC696x does not support 4-wire mode
#define TCFG_SD1_DET_MODE					SD_CLK_DECT
#define TCFG_SD1_DET_IO 					IO_PORT_DM//Effective when SD_DET_MODE is 2
#define TCFG_SD1_DET_IO_LEVEL				0//IO check, 0: card detected at low level. 1: card detected at high level (external power). 2: card detected at high level (SD card power).
#define TCFG_SD1_CLK						(3000000*2L)




#define TCFG_KEEP_CARD_AT_ACTIVE_STATUS      1 //Keep card in active state
#define TCFG_SD_ACTIVE_STATUS_CTL_EN         0

//*********************************************************************************//
//                    Device asynchronous read configuration                       //
//*********************************************************************************//
#define TCFG_DEVICE_BULK_READ_ASYNC_ENABLE

//*********************************************************************************//
//                            USB configuration                                    //
//*********************************************************************************//
#define TCFG_PC_ENABLE						TCFG_APP_PC_EN//PC module enable
#define TCFG_UDISK_ENABLE					DISABLE_THIS_MOUDLE//USB disk module enable
#define TCFG_HOST_AUDIO_ENABLE				DISABLE_THIS_MOUDLE
#define TCFG_HID_HOST_ENABLE				DISABLE_THIS_MOUDLE
#define TCFG_OTG_USB_DEV_EN                 BIT(0)//USB0 = BIT(0)  USB1 = BIT(1)

#undef USB_MEM_NO_USE_OVERLAY_EN
#define USB_MEM_NO_USE_OVERLAY_EN           0//Must be 0, otherwise insufficient RAM

#define TCFG_USB_PORT_CHARGE            DISABLE

#define TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0       DISABLE


#if TCFG_USB_DM_MULTIPLEX_WITH_SD_DAT0
//In multiplexing case, if using this USB port for charging (i.e., LDO5V_IN connected to this USB port),
//TCFG_OTG_MODE needs to OR with TCFG_OTG_MODE_CHARGE to separate charge from host
//Otherwise not needed; if LDO5V_IN is bound to other IO, cannot OR
#define TCFG_DM_MULTIPLEX_WITH_SD_PORT      0//0: sd0  1: sd1 //dm SD configuration for multiplexing
#undef TCFG_OTG_MODE
#define TCFG_OTG_MODE                       (TCFG_OTG_MODE_HOST|TCFG_OTG_MODE_SLAVE|TCFG_OTG_MODE_CHARGE|OTG_DET_DP_ONLY)

#undef USB_DEVICE_CLASS_CONFIG
#if TCFG_SD0_SD1_USE_THE_SAME_HW //With dual card enabled, can enable card reader persistence device
#define     USB_DEVICE_CLASS_CONFIG (MASSSTORAGE_CLASS|SPEAKER_CLASS|MIC_CLASS|HID_CLASS)
#else
#define     USB_DEVICE_CLASS_CONFIG (SPEAKER_CLASS|MIC_CLASS|HID_CLASS)
#endif

#undef TCFG_SD0_DET_MODE
#define TCFG_SD0_DET_MODE					SD_CLK_DECT
#define TCFG_USB_SD_MULTIPLEX_IO            IO_PORTB_03

#endif

//*********************************************************************************//
//                                 fat_FLASH configuration                                      //
//*********************************************************************************//
#define TCFG_CODE_FLASH_ENABLE				DISABLE_THIS_MOUDLE

#define FLASH_INSIDE_REC_ENABLE             0

#if  TCFG_NORFLASH_DEV_ENABLE
#define TCFG_NOR_FAT                    0//ENABLE
#define TCFG_NOR_FS                     1//ENABLE
#define TCFG_NOR_REC                    0//ENABLE
#else
#define TCFG_NOR_FAT                    0//ENABLE
#define TCFG_NOR_FS                     0//ENABLE
#define TCFG_NOR_REC                    0//ENABLE
#endif

#define TCFG_VIRFAT_FLASH_ENABLE  0
#if TCFG_VIRFAT_FLASH_ENABLE
#undef TCFG_NOR_FS
#define TCFG_NOR_FS               1
#endif
// #define TCFG_VIRFAT_FLASH_SIMPLE


//*********************************************************************************//
//                                 key  configuration                                        //
//*********************************************************************************//
//#define KEY_NUM_MAX                        	10
//#define KEY_NUM                            	3
#define KEY_IO_NUM_MAX						6
#define KEY_AD_NUM_MAX						10
#define KEY_IR_NUM_MAX						21
#define KEY_TOUCH_NUM_MAX					6
#define KEY_RDEC_NUM_MAX                    6
#define KEY_CTMU_TOUCH_NUM_MAX				6

#define MULT_KEY_ENABLE						DISABLE 		//Whether to enable combination key message, mapping table configuration needed after enabled

#define TCFG_KEY_TONE_EN					0//ENABLE		// Key tone. Recommend audio output use fixed sampling rate

//*********************************************************************************//
//                                 iokey  configuration                                      //
//*********************************************************************************//
#define TCFG_IOKEY_ENABLE					DISABLE_THIS_MOUDLE //Whether to enable IO key

#define TCFG_IOKEY_POWER_CONNECT_WAY		ONE_PORT_TO_LOW    //Key one end connected to low level one end connected to IO
#define TCFG_IOKEY_POWER_ONE_PORT			IO_PORTB_01        //IO key port
#define TCFG_IOKEY_PREV_CONNECT_WAY			ONE_PORT_TO_LOW  //Key one end connected to low level one end connected to IO
#define TCFG_IOKEY_PREV_ONE_PORT			IO_PORTB_00
#define TCFG_IOKEY_NEXT_CONNECT_WAY 		ONE_PORT_TO_LOW  //Key one end connected to low level one end connected to IO
#define TCFG_IOKEY_NEXT_ONE_PORT			IO_PORTB_02

//*********************************************************************************//
//                                 adkey  configuration                                      //
//*********************************************************************************//
#define TCFG_ADKEY_ENABLE                   ENABLE_THIS_MOUDLE//Whether to enable AD key
#define TCFG_ADKEY_LED_IO_REUSE				DISABLE_THIS_MOUDLE	//ADKEY and LED IO reuse, LED can only display blue light
#define TCFG_ADKEY_IR_IO_REUSE				DISABLE_THIS_MOUDLE	//ADKEY and infrared IO reuse
#define TCFG_ADKEY_LED_SPI_IO_REUSE			DISABLE_THIS_MOUDLE	//ADKEY and LED SPI IO reuse
#define TCFG_ADKEY_PORT                     IO_PORTB_01         //AD key port (need to ATTENTION check if selected IO supports AD function)
#define TCFG_ADKEY_AD_CHANNEL               AD_CH_PB1
#define TCFG_ADKEY_EXTERN_UP_ENABLE         ENABLE_THIS_MOUDLE //Whether to use external pull-up

#if TCFG_ADKEY_EXTERN_UP_ENABLE
#define R_UP    220                 //22K, external pull-up resistance can be set here
#else
#define R_UP    100                 //10K, internal pull-up default 10K
#endif

//Resistors must be filled from small to large, if none then same as VDDIO, fill 0x3ffL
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
//                                 irkey  configuration                                      //
//*********************************************************************************//
#define TCFG_IRKEY_ENABLE                   DISABLE_THIS_MOUDLE//Whether to enable IR key
#define TCFG_IRKEY_PORT                     IO_PORTB_05        //IR key port

//*********************************************************************************//
//                             tocuh key configuration (not supported) //
//*********************************************************************************//
#define TCFG_TOUCH_KEY_ENABLE 				DISABLE_THIS_MOUDLE 		//Whether to enable touch key


/* Touch key counting reference clock selection, the higher the frequency, the higher the accuracy
**Optional parameters:
	1.TOUCH_KEY_OSC_CLK,
    2.TOUCH_KEY_MUX_IN_CLK, //External input, generally not used, reserved
    3.TOUCH_KEY_PLL_192M_CLK,
    4.TOUCH_KEY_PLL_240M_CLK,
*/
#define TCFG_TOUCH_KEY_CLK 					TOUCH_KEY_PLL_192M_CLK 	//Touch key clock configuration
#define TCFG_TOUCH_KEY_CHANGE_GAIN 			4 	//Change amplification factor, generally fixed
#define TCFG_TOUCH_KEY_PRESS_CFG 			-100//Touch press sensitivity, type: s16, larger value means higher sensitivity
#define TCFG_TOUCH_KEY_RELEASE_CFG0 		-50 //Touch release sensitivity 0, type: s16, larger value means higher sensitivity
#define TCFG_TOUCH_KEY_RELEASE_CFG1 		-80 //Touch release sensitivity 1, type: s16, larger value means higher sensitivity

//key0 configuration
#define TCFG_TOUCH_KEY0_PORT 				IO_PORTB_06  //Touch key IO configuration
#define TCFG_TOUCH_KEY0_VALUE 				1 		 	 //Touch key0 key value

//key1 configuration
#define TCFG_TOUCH_KEY1_PORT 				IO_PORTB_07  //Touch key1 IO configuration
#define TCFG_TOUCH_KEY1_VALUE 				2 		 	 //Touch key1 key value

//*********************************************************************************//
//                            ctmu tocuh key configuration (not supported) //
//*********************************************************************************//
#define TCFG_CTMU_TOUCH_KEY_ENABLE              DISABLE_THIS_MOUDLE             //Whether to enable CTMU touch key
//key0 configuration
#define TCFG_CTMU_TOUCH_KEY0_PORT 				IO_PORTB_06  //Touch key0 IO configuration
#define TCFG_CTMU_TOUCH_KEY0_VALUE 				0 		 	 //Touch key0 key value

//key1 configuration
#define TCFG_CTMU_TOUCH_KEY1_PORT 				IO_PORTB_07  //Touch key1 IO configuration
#define TCFG_CTMU_TOUCH_KEY1_VALUE 				1 		 	 //Touch key1 key value

//*********************************************************************************//
//                                 rdec_key  configuration                                      //
//*********************************************************************************//
#define TCFG_RDEC_KEY_ENABLE					DISABLE_THIS_MOUDLE //Whether to enable RDEC key
//RDEC0 configuration
#define TCFG_RDEC0_ECODE1_PORT					IO_PORTA_03
#define TCFG_RDEC0_ECODE2_PORT					IO_PORTA_04
#define TCFG_RDEC0_KEY0_VALUE 				 	0
#define TCFG_RDEC0_KEY1_VALUE 				 	1

//RDEC1 configuration
#define TCFG_RDEC1_ECODE1_PORT					IO_PORTB_02
#define TCFG_RDEC1_ECODE2_PORT					IO_PORTB_03
#define TCFG_RDEC1_KEY0_VALUE 				 	2
#define TCFG_RDEC1_KEY1_VALUE 				 	3

//RDEC2 configuration
#define TCFG_RDEC2_ECODE1_PORT					IO_PORTB_04
#define TCFG_RDEC2_ECODE2_PORT					IO_PORTB_05
#define TCFG_RDEC2_KEY0_VALUE 				 	4
#define TCFG_RDEC2_KEY1_VALUE 				 	5

//*********************************************************************************//
//                                 Audio configuration                                       //
//*********************************************************************************//
#define TCFG_AUDIO_ADC_ENABLE				ENABLE_THIS_MOUDLE
//MIC has only one channel, fixed to right channel
#define TCFG_AUDIO_ADC_MIC_CHA				LADC_CH_MIC_R
/*MIC LDO current level setting:
    0:0.625ua    1:1.25ua    2:1.875ua    3:2.5ua*/
#define TCFG_AUDIO_ADC_LDO_SEL				2

// LADC channel
#define TCFG_AUDIO_ADC_LINE_CHA0			LADC_LINE1_MASK
#define TCFG_AUDIO_ADC_LINE_CHA1			LADC_CH_LINE0_L

#define TCFG_AUDIO_DAC_ENABLE				ENABLE_THIS_MOUDLE
#define TCFG_AUDIO_DAC_LDO_SEL				1
/*
DACVDD voltage setting (must be determined according to specific hardware connection):
    DACVDD_LDO_1_20V        DACVDD_LDO_1_30V        DACVDD_LDO_2_35V        DACVDD_LDO_2_50V
    DACVDD_LDO_2_65V        DACVDD_LDO_2_80V        DACVDD_LDO_2_95V        DACVDD_LDO_3_10V*/
#define TCFG_AUDIO_DAC_LDO_VOLT				DACVDD_LDO_2_90V
/*Reserved interface, not used*/
#define TCFG_AUDIO_DAC_PA_PORT				NO_CONFIG_PORT
/*
DAC hardware connection method, optional configurations:
    DAC_OUTPUT_MONO_L               Left channel
    DAC_OUTPUT_MONO_R               Right channel
    DAC_OUTPUT_LR                   Stereo
    DAC_OUTPUT_MONO_LR_DIFF         Mono differential output
*/
#define TCFG_AUDIO_DAC_CONNECT_MODE    DAC_OUTPUT_LR



#define AUDIO_OUTPUT_WAY_DAC        0
#define AUDIO_OUTPUT_WAY_IIS        1
#define AUDIO_OUTPUT_WAY_FM         2
#define AUDIO_OUTPUT_WAY_HDMI       3
#define AUDIO_OUTPUT_WAY_SPDIF      4
#define AUDIO_OUTPUT_WAY_BT      	5	// bt emitter
#define AUDIO_OUTPUT_WAY_DAC_IIS    6
#define AUDIO_OUTPUT_WAY_DONGLE		7
#define AUDIO_OUTPUT_WAY            AUDIO_OUTPUT_WAY_DAC
#define LINEIN_INPUT_WAY            LINEIN_INPUT_WAY_ANALOG

#define AUDIO_OUTPUT_AUTOMUTE       0//ENABLE


/*
 *System volume type selection
 *Software digital volume refers to sound obtained after pure software calculation
 *Hardware digital volume refers to output after DAC internal digital module calculation
 */
#define VOL_TYPE_DIGITAL		0	//Software digital volume
#define VOL_TYPE_ANALOG			1	//Hardware analog volume
#define VOL_TYPE_AD				2	//Combined volume (analog and digital mixed adjustment)
#define VOL_TYPE_DIGITAL_HW		3  	//Hardware digital volume
#define VOL_TYPE_DIGGROUP       4   //Independent channel digital volume

//Enable digital volume management for each decoding channel when volume type is VOL_TYPE_DIGGROUP
#define SYS_DIGVOL_GROUP_EN     DISABLE

#define SYS_VOL_TYPE            VOL_TYPE_ANALOG

#if  (SYS_VOL_TYPE == VOL_TYPE_DIGGROUP)
#undef SYS_DIGVOL_GROUP_EN
#define SYS_DIGVOL_GROUP_EN     ENABLE
#endif



/*
 *Use digital volume during calls
 *0：Call uses same volume adjustment type as SYS_VOL_TYPE
 *1：Call uses digital volume adjustment, smoother
 */
#define TCFG_CALL_USE_DIGITAL_VOLUME		0

// Enable this macro, prompt tone volume uses music volume
#define APP_AUDIO_STATE_WTONE_BY_MUSIC      (1)
// 0:Prompt tone does not use default volume; 1: default prompt tone volume value
#define TONE_MODE_DEFAULE_VOLUME            (0)

/*
 *Support capacitor-free MIC module
 *(1)To enable capacitor-free mic, first must support this module: TCFG_SUPPORT_MIC_CAPLESS
 *(2)Only after supporting this module can it be enabled: TCFG_MIC_CAPLESS_ENABLE
 */
#define TCFG_SUPPORT_MIC_CAPLESS			ENABLE_THIS_MOUDLE
//Capacitor-free MIC enable
#define TCFG_MIC_CAPLESS_ENABLE				DISABLE_THIS_MOUDLE
//AudioEffects code linking management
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
#define AUDIO_EFFECTS_VBASS_AT_RAM          0
#define AUDIO_EFFECTS_DVOL_AT_RAM           0

//*********************************************************************************//
//                                  Charging compartment configuration (not supported) //
//*********************************************************************************//
#define TCFG_CHARGESTORE_ENABLE				DISABLE_THIS_MOUDLE       //Whether to support smart charging case
#define TCFG_TEST_BOX_ENABLE			    0
#define TCFG_CHARGESTORE_PORT				IO_PORTA_02               //IO port for communication between earphones and charging case
#define TCFG_CHARGESTORE_UART_ID			IRQ_UART1_IDX             //UART number used for communication

#ifdef AUDIO_PCM_DEBUG
#ifdef	TCFG_TEST_BOX_ENABLE
#undef 	TCFG_TEST_BOX_ENABLE
#define TCFG_TEST_BOX_ENABLE				0		//Because PCM uses UART1
#endif
#endif/*AUDIO_PCM_DEBUG*/

//*********************************************************************************//
//                                  LED configuration                                       //
//******************************************************************************
#if TCFG_ADKEY_LED_IO_REUSE
//Enable ADKEY and LED IO reuse function, LED uses ADKEY_IO
#define TCFG_PWMLED_ENABLE					ENABLE_THIS_MOUDLE			//Whether to support PMW LED push module
#define TCFG_PWMLED_IOMODE					LED_ONE_IO_MODE				//LED mode, single IO or two IO push light
#define TCFG_PWMLED_PIN						TCFG_ADKEY_PORT						//LED uses IO port

#else

#define TCFG_PWMLED_ENABLE					DISABLE_THIS_MOUDLE			//Whether to support PMW LED push module
#define TCFG_PWMLED_IOMODE					LED_ONE_IO_MODE				//LED mode, single IO or two IO push light
#define TCFG_PWMLED_PIN						IO_PORTB_06					//Is there any io conflict between LED uses IO port ATTENTION and led7?

#endif
//*********************************************************************************//
//                                  UI configuration                                        //
//*********************************************************************************//
#define TCFG_UI_ENABLE 						DISABLE_THIS_MOUDLE 	//UI master switch
#define CONFIG_UI_STYLE                     STYLE_JL_LED7
#define TCFG_UI_LED7_ENABLE 			 	DISABLE_THIS_MOUDLE 	//UI uses LED7 display
// #define TCFG_UI_LCD_SEG3X9_ENABLE 		ENABLE_THIS_MOUDLE 	//UI uses LCD segment screen display
// #define TCFG_LCD_ST7735S_ENABLE	        ENABLE_THIS_MOUDLE
// #define TCFG_LCD_ST7789VW_ENABLE	        ENABLE_THIS_MOUDLE
#define TCFG_SPI_LCD_ENABLE                 DISABLE_THIS_MOUDLE //spi lcd switch
#define TCFG_TFT_LCD_DEV_SPI_HW_NUM			 1// 1: SPI1    2: SPI2 Configure spi port selected for lcd
#define TCFG_LED7_RUN_RAM 					DISABLE_THIS_MOUDLE 	//led7 runs in ram without interrupts masked (needs to occupy ~2k ram)
//*********************************************************************************//
//                                  Clock configuration                                       //
//*********************************************************************************//
#define TCFG_CLOCK_SYS_SRC					SYS_CLOCK_INPUT_PLL_BT_OSC   //System clock source selection
#define TCFG_CLOCK_SYS_HZ					24000000                     //System clock setting
#define TCFG_CLOCK_OSC_HZ					24000000                     //External crystal frequency setting
#define TCFG_CLOCK_MODE                     CLOCK_MODE_ADAPTIVE

//*********************************************************************************//
//                                  Low power configuration                                     //
//*********************************************************************************//
#define TCFG_LOWPOWER_POWER_SEL				PWR_LDO15                    //Power mode setting, optional DCDC and LDO
#define TCFG_LOWPOWER_BTOSC_DISABLE			0                            //Whether to keep BTOSC in low power mode
#define TCFG_LOWPOWER_LOWPOWER_SEL			0//SLEEP_EN                     //Whether chip enters powerdown in SNIFF state

//VDDIO dynamic setting level
#define TCFG_VDDIO_SET_DYNAMIC_EN           DISABLE //After enabled, switching process may have slight noise
#define TCFG_VDDIO_DEV_MOUNT_LEVEL          VDDIOM_VOL_34V
#define TCFG_VDDIO_DEV_ACCESS_LEVEL         VDDIOM_VOL_34V

/*Strong VDDIO level configuration, optional:
    VDDIOM_VOL_20V VDDIOM_VOL_22V VDDIOM_VOL_24V VDDIOM_VOL_26V
    VDDIOM_VOL_30V VDDIOM_VOL_30V VDDIOM_VOL_32V VDDIOM_VOL_34V*/
#if TCFG_VDDIO_SET_DYNAMIC_EN
//VDDIO setting value voltage difference with vbat should be greater than ~300mv, otherwise DAC noise will appear,
//VDDIO dynamic loading on TCFG_VDDIO_DEV_MOUNT_LEVEL, TCFG_VDDIO_DEV_ACCESS_LEVEL,
//TCFG_LOWPOWER_VDDIOM_LEVEL direct switching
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
    VDDIOW_VOL_21V    VDDIOW_VOL_24V    VDDIOW_VOL_28V    VDDIOW_VOL_32V*/
#define TCFG_LOWPOWER_VDDIOW_LEVEL			VDDIOW_VOL_28V               //Weak VDDIO level configuration

//*********************************************************************************//
//                                  EQ configuration                                         //
//*********************************************************************************//
#define TCFG_EQ_ENABLE                      	0     //Support EQ function, EQ master enable
#if TCFG_EQ_ENABLE
#define TCFG_BT_MUSIC_EQ_ENABLE             	1     //Support Bluetooth music EQ
#define TCFG_PHONE_EQ_ENABLE                	1     //Support call near-end EQ
#define TCFG_AEC_DCCS_EQ_ENABLE           	    1     // AEC DCCS
#define TCFG_AEC_UL_EQ_ENABLE           	    1     // AEC UL
#define TCFG_MUSIC_MODE_EQ_ENABLE           	1     //Support music mode EQ
#define TCFG_LINEIN_MODE_EQ_ENABLE          	1     //Support linein near-end EQ
#define TCFG_FM_MODE_EQ_ENABLE              	0     //Support FM mode EQ
#define TCFG_SPDIF_MODE_EQ_ENABLE           	1     //Support SPDIF mode EQ
#define TCFG_PC_MODE_EQ_ENABLE              	1     //Support PC mode EQ
#define TCFG_AUDIO_OUT_EQ_ENABLE				0 	  //Bass and treble EQ
#define TCFG_AUDIO_MIC_EFFECT_POST_EQ_ENABLE	0	  //MIC effect post EQ enable (includes DRC)


#define EQ_SECTION_MAX                      20//EQ sections
#define TCFG_DYNAMIC_EQ_ENABLE              0     //Dynamic EQ enable, connected after EQ, requires 32-bit width data input
#endif//TCFG_EQ_ENABLE

#define TCFG_DRC_ENABLE						0 	  //DRC master enable
#define TCFG_AUDIO_MDRC_ENABLE              0     //Multi-band DRC enable 0: disable multi-band DRC, 1: enable multi-band DRC 2: enable multi-band DRC and then do another full-band DRC after multi-band DRC
#if TCFG_DRC_ENABLE
#define TCFG_BT_MUSIC_DRC_ENABLE            1     //Support Bluetooth music DRC
#define TCFG_MUSIC_MODE_DRC_ENABLE          1     //Support music mode DRC
#define TCFG_LINEIN_MODE_DRC_ENABLE         1     //Support LINEIN mode DRC
#define TCFG_FM_MODE_DRC_ENABLE             0     //Support FM mode DRC
#define TCFG_SPDIF_MODE_DRC_ENABLE          1     //Support SPDIF mode DRC
#define TCFG_PC_MODE_DRC_ENABLE             1     //Support PC mode DRC
#define TCFG_AUDIO_OUT_DRC_ENABLE			0 	  //drc after bass and treble EQ
#define TCFG_PHONE_DRC_ENABLE               0     //Support call near-end DRC (downlink DRC)
#endif//TCFG_DRC_ENABLE

#define LINEIN_MODE_SOLE_EQ_EN              0  //Whether linein mode needs independent EQ and DRC

//*********************************************************************************//
//                          New speaker configuration tool && tuning tool                             //
//*********************************************************************************//
#define TCFG_SOUNDBOX_TOOL_ENABLE			DISABLE		  	//Whether to support speaker online configuration tool
#define TCFG_EFFECT_TOOL_ENABLE				DISABLE		  	//Whether to support online audio effect debugging, enabling this also requires enabling EQ master enable TCFG_EQ_ENABLE,
#define TCFG_NULL_COMM						0				//Communication not supported
#define TCFG_UART_COMM						1				//UART communication
#define TCFG_USB_COMM						2				//USB communication
#if (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_EFFECT_TOOL_ENABLE)
#define TCFG_COMM_TYPE						TCFG_USB_COMM	//Communication method selection
#else
#define TCFG_COMM_TYPE						TCFG_NULL_COMM
#endif
#define TCFG_ONLINE_TX_PORT					IO_PORT_DP      //UART mode debug TX port selection
#define TCFG_ONLINE_RX_PORT					IO_PORT_DM      //UART mode debug RX port selection
#define TCFG_ONLINE_ENABLE                  (TCFG_EFFECT_TOOL_ENABLE)    //Whether to support online audio effect debugging function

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
//                                  Reverb configuration                                   //
//*********************************************************************************//
#define TCFG_MIC_EFFECT_ENABLE       0//DISABLE
#define TCFG_MIC_EFFECT_START_DIR    0//Start reverb directly on boot

#define MIC_EFFECT_REVERB             1//Reverb
#define MIC_EFFECT_ECHO               2//Echo
#define MIC_EFFECT_REVERB_ECHO        3//Reverb+Echo
#define MIC_EFFECT_MEGAPHONE          4//Megaphone
// #define TCFG_MIC_EFFECT_SEL           MIC_EFFECT_REVERB
#define TCFG_MIC_EFFECT_SEL           MIC_EFFECT_ECHO


#define CALLING_MIC_EFFECT_DISABLE            DISABLE //Whether to turn off Reverb during the call 1 turns off 0 does not turn off; //After setting to 1, the default TCFG_AEC_ENABLE setting will be used
#define TCFG_MIC_VOICE_CHANGER_ENABLE         DISABLE  //Voice changer module enable
#define TCFG_MIC_AUTOTUNE_ENABLE              DISABLE//Pitch shifting module enable
#define TCFG_MIC_TUNNING_EQ_ENABLE            DISABLE//Reverb treble and bass enable
/*************************************Non-user configuration area*************************************/
#if TCFG_MIC_EFFECT_ENABLE
#undef EQ_SECTION_MAX
#define EQ_SECTION_MAX 25

#undef AUDIO_EFFECTS_DRC_AT_RAM
#define AUDIO_EFFECTS_DRC_AT_RAM 1  //Turn on reverb drc and put in ram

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
#define TCFG_EQ_ENABLE 1//Reverb must open eq
#endif
#if !TCFG_DRC_ENABLE
#undef TCFG_DRC_ENABLE
#define TCFG_DRC_ENABLE 1//Reverb must open drc
#endif

#endif
/**********************************************************************************/

#define TCFG_MIC_DODGE_EN  0//Whether to enable dodging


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




/*********The loudspeaker function uses the mic_effect.cReverb process, and the function selection is in effect_reg.c ***********/
/********* Just define the configurationMIC_EFFECT_CONFIG macro***********************************/
#define TCFG_LOUDSPEAKER_ENABLE            DISABLE //Megaphone function enable
#define TCFG_USB_MIC_ECHO_ENABLE           DISABLE //Cannot be enabled at same time as TCFG_MIC_EFFECT_ENABLE
#define TCFG_USB_MIC_DATA_FROM_MICEFFECT   DISABLE //Make sure reverb is turned on before opening usbmic
#define TCFG_KARAOKE_EARPHONE              DISABLE

//*********************************************************************************//
//                                  g-sensor configuration                                   //
//*********************************************************************************//
#define TCFG_GSENSOR_ENABLE                       0     //gSensor enable
#define TCFG_DA230_EN                             0
#define TCFG_SC7A20_EN                            0
#define TCFG_STK8321_EN                           0
#define TCFG_GSENOR_USER_IIC_TYPE                 0     //0: software I2C  1: hardware I2C

//*********************************************************************************//
//                                  System configuration //
//*********************************************************************************//
#define TCFG_AUTO_SHUT_DOWN_TIME		    0   //Auto shutdown time without Bluetooth connection
#define TCFG_SYS_LVD_EN						0   //Power detection enable
#define TCFG_POWER_ON_NEED_KEY				0	  //Do I need to press a button to power on and configure?
#define TWFG_APP_POWERON_IGNORE_DEV         4000//Power-on ignores mounted devices; if the value is 0, it is not ignored; otherwise, it is ignored for n milliseconds.

#define TCFG_AUDIO_DEC_OUT_TASK				0	// Decoding uses a separate task for output.

//*********************************************************************************//
//                          Bluetooth configuration                                //
//*********************************************************************************//
#define TCFG_USER_TWS_ENABLE                0   //tws function enable
#define TCFG_USER_BLE_ENABLE                0   //BLE function enable
#define TCFG_USER_BT_CLASSIC_ENABLE         1   //Classic Bluetooth Function Enable
#define TCFG_BT_SUPPORT_AAC                 0   //AAC format support
#define TCFG_USER_EMITTER_ENABLE            0   //(Currently not supported) Emitter feature enabled
#define TCFG_BT_SNIFF_ENABLE                0   //Enable BT Sniff function

#define USER_SUPPORT_PROFILE_SPP    0
#define USER_SUPPORT_PROFILE_HFP    0
#define USER_SUPPORT_PROFILE_A2DP   1
#define USER_SUPPORT_PROFILE_AVCTP  1
#define USER_SUPPORT_PROFILE_HID    0
#define USER_SUPPORT_PROFILE_PNP    0
#define USER_SUPPORT_PROFILE_PBAP   0


#define TCFG_VIRTUAL_FAST_CONNECT_FOR_EMITTER      0

#if TCFG_USER_TWS_ENABLE
#define TCFG_BD_NUM						    1   //Configuration of the number of connected devices
#define TCFG_AUTO_STOP_PAGE_SCAN_TIME       0   //Configure the time for automatically closing PAGE SCAN after the first one-to-two device is connected (unit: minutes)
#define TCFG_USER_ESCO_SLAVE_MUTE           1   //The slave makes a sound when talking to the box
#else
#define TCFG_BD_NUM						    1   //Configuration of the number of connected devices
#define TCFG_AUTO_STOP_PAGE_SCAN_TIME       0   //Configure the time for automatically closing PAGE SCAN after the first one-to-two device is connected (unit: minutes)
#define TCFG_USER_ESCO_SLAVE_MUTE           0   //The slave makes a sound when talking to the box
#endif

#define BT_INBAND_RINGTONE                  0   //Whether to play the phone’s own ringtone
#define BT_PHONE_NUMBER                     0   //Whether to play the incoming call number
#define BT_SYNC_PHONE_RING                  0   //Whether TWS plays incoming call ringtones simultaneously
#define BT_SUPPORT_DISPLAY_BAT              0   //Whether to enable power detection
#define BT_SUPPORT_MUSIC_VOL_SYNC           1   //Whether to enable volume synchronization

#define TCFG_BLUETOOTH_BACK_MODE			0	//Background mode is not supported

#if(TCFG_BLUETOOTH_BACK_MODE)
#error "ont support background mode!!!!"
#endif

#if (TCFG_BLUETOOTH_BACK_MODE == 0)
//696 non-background decoding library space uses overlay
#ifdef TCFG_MEDIA_LIB_USE_MALLOC
#undef TCFG_MEDIA_LIB_USE_MALLOC
#define TCFG_MEDIA_LIB_USE_MALLOC			0
#endif//TCFG_MEDIA_LIB_USE_MALLOC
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

//#define TWS_PHONE_LONG_TIME_DISCONNECTED

#if (APP_ONLINE_DEBUG && !USER_SUPPORT_PROFILE_SPP)
#error "NEED ENABLE USER_SUPPORT_PROFILE_SPP!!!"
#endif


//*********************************************************************************//
//                                  REC  configuration                                       //
//*********************************************************************************//
#define RECORDER_MIX_EN						DISABLE//Mixed recording is enabled. It needs to be recorded such as Bluetooth, FM, and LINEIN to enable it.
#define TCFG_RECORD_FOLDER_DEV_ENABLE       DISABLE//Music playback and recording distinction enable
#define RECORDER_MIX_BT_PHONE_EN			ENABLE//Phone recording enabled

#if RECORDER_MIX_EN
#undef TCFG_DRC_ENABLE
#define TCFG_DRC_ENABLE    0//DRC cannot be turned on when turning on mixed recording
#endif

//*********************************************************************************//
//                                  linein configuration                                     //
//*********************************************************************************//
#define TCFG_LINEIN_ENABLE					TCFG_APP_LINEIN_EN	// linein enable
// #define TCFG_LINEIN_LADC_IDX 0 //ladc channel used by linein, corresponding to ladc_list
#if (RECORDER_MIX_EN)
#define TCFG_LINEIN_LR_CH					AUDIO_LIN0L_CH//AUDIO_LIN0_LR
#else
#define TCFG_LINEIN_LR_CH					AUDIO_LIN0_LR
#endif/*RECORDER_MIX_EN*/
#define TCFG_LINEIN_CHECK_PORT				IO_PORTB_01			// Linein detectionio
#define TCFG_LINEIN_PORT_UP_ENABLE        	1					// Detect IO pull-up enable
#define TCFG_LINEIN_PORT_DOWN_ENABLE       	0					// Detect IO pull-down enable
#define TCFG_LINEIN_AD_CHANNEL             	NO_CONFIG_PORT		// Detect whether io uses ad detection
#define TCFG_LINEIN_VOLTAGE                	0					// Threshold during Ad detection
#if(TCFG_MIC_EFFECT_ENABLE)
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG
#else
#if (RECORDER_MIX_EN)
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ADC//LINEIN_INPUT_WAY_ANALOG
#else
#define TCFG_LINEIN_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG
#endif/*RECORDER_MIX_EN*/
#endif
#define TCFG_LINEIN_MULTIPLEX_WITH_FM		DISABLE 				// Linein foot and FM foot are reused
#define TCFG_LINEIN_MULTIPLEX_WITH_SD		DISABLE 				// Linein detection and SD cmd reuse
#define TCFG_LINEIN_SD_PORT		            0// 0:sd0 1:sd1 //Select the reused sd

//*********************************************************************************//
//                                  music  configuration                                     //
//*********************************************************************************//
#define TCFG_DEC_G729_ENABLE                ENABLE
#define TCFG_DEC_MP3_ENABLE					ENABLE
#define TCFG_DEC_WMA_ENABLE					ENABLE
#define TCFG_DEC_WAV_ENABLE					ENABLE
#define TCFG_DEC_FLAC_ENABLE				ENABLE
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

//variable speed and pitch
#define TCFG_SPEED_PITCH_ENABLE             DISABLE//
//*********************************************************************************//
//                                  fm  configuration                                     //
//*********************************************************************************//
#define TCFG_FM_ENABLE							TCFG_APP_FM_EN // fm  enable
#define TCFG_FM_INSIDE_ENABLE					ENABLE
#define TCFG_FM_RDA5807_ENABLE					DISABLE //Need to enable software I2C module
#define TCFG_FM_BK1080_ENABLE					DISABLE //Need to enable software I2C module
#define TCFG_FM_QN8035_ENABLE					DISABLE //Need to enable software I2C module

#define TCFG_FMIN_LADC_IDX				1				// The ladc channel used by linein corresponds to ladc_list
#define TCFG_FMIN_LR_CH					AUDIO_LIN1_LR
#define TCFG_FM_INPUT_WAY               LINEIN_INPUT_WAY_ANALOG

#if (TCFG_FM_INSIDE_ENABLE && TCFG_FM_ENABLE)
#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN) || (TCFG_MIC_EFFECT_ENABLE) || (TCFG_USER_TWS_ENABLE))
#define TCFG_CODE_RUN_RAM_FM_MODE 					ENABLE_THIS_MOUDLE  	//FM mode code running ram
#else
#define TCFG_CODE_RUN_RAM_FM_MODE 					ENABLE_THIS_MOUDLE  	//FM mode code running ram
#endif
#else
#define TCFG_CODE_RUN_RAM_FM_MODE 					DISABLE_THIS_MOUDLE 	//FM mode code running ram
#endif /*(TCFG_FM_INSIDE_ENABLE && TCFG_FM_ENABLE)*/

#if (TCFG_CODE_RUN_RAM_FM_MODE && TCFG_UI_ENABLE)
#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN))
#undef TCFG_LED7_RUN_RAM
#define TCFG_LED7_RUN_RAM 					        DISABLE_THIS_MOUDLE 	//LED7 runs ram without blocking interrupts (needs to occupy around 2k ram)
#else
#undef TCFG_LED7_RUN_RAM
#define TCFG_LED7_RUN_RAM 					        ENABLE_THIS_MOUDLE 	//LED7 runs ram without blocking interrupts (needs to occupy around 2k ram)
#endif
#endif /*(TCFG_CODE_RUN_RAM_FM_MODE && TCFG_UI_ENABLE)*/

#if TCFG_CODE_RUN_RAM_FM_MODE
#define TCFG_CODE_RUN_OVERLAY_FM_MODE               ENABLE_THIS_MOUDLE      //After enabling, the FM module code runs overlay_ram, otherwise it runs malloc_ram.
#else
#define TCFG_CODE_RUN_OVERLAY_FM_MODE               DISABLE_THIS_MOUDLE
#endif

//*********************************************************************************//
//                                  fm emitter Configuration (not supported)                                    //
//*********************************************************************************//
#define TCFG_APP_FM_EMITTER_EN                  DISABLE_THIS_MOUDLE
#define TCFG_FM_EMITTER_INSIDE_ENABLE			DISABLE
#define TCFG_FM_EMITTER_AC3433_ENABLE			DISABLE
#define TCFG_FM_EMITTER_QN8007_ENABLE			DISABLE
#define TCFG_FM_EMITTER_QN8027_ENABLE			DISABLE

//*********************************************************************************//
//                                  rtc configuration (not supported)                               //
//*********************************************************************************//
#define TCFG_RTC_ENABLE						TCFG_APP_RTC_EN

#if TCFG_RTC_ENABLE
#define TCFG_USE_VIRTUAL_RTC                   ENABLE
#else
#define TCFG_USE_VIRTUAL_RTC                   DISABLE
#endif

//*********************************************************************************//
//                                  SPDIF & ARC Configuration (not supported)                                     //
//*********************************************************************************//
#define TCFG_SPDIF_ENABLE                       TCFG_APP_SPDIF_EN
#define TCFG_SPDIF_OUTPUT_ENABLE                ENABLE
#define TCFG_HDMI_ARC_ENABLE                    ENABLE
#define TCFG_HDMI_CEC_PORT                      IO_PORTA_02

//*********************************************************************************//
//                                  IIS Configuration                              //
//  Note that iis is mutually exclusive with io of other modules，                 //
//  For example with mic bias, aux0_L, aux0_R etc.                                 //
//  In addition, due to some bugs, PA1 io should not be used as iis function.      //
//  ALINK0_PORTA //MCLK:PA2 SCLK:PA3  LRCK:PA4 CH0:PA0 CH1:PA1 CH2:PA5 CH3:PA6     //
//  ALINK0_PORTB //MCLK:PC2 SCLK:PA5  LRCK:PA6 CH0:PA0 CH1:PA2 CH2:PA3 CH3:PA4     //
//*********************************************************************************//
#if (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_IIS) || (AUDIO_OUTPUT_WAY == AUDIO_OUTPUT_WAY_DAC_IIS)
#define TCFG_IIS_ENABLE                       ENABLE_THIS_MOUDLE
#else
#define TCFG_IIS_ENABLE                       DISABLE_THIS_MOUDLE
#endif

#define TCFG_IIS_MODE                         (0)   //  0:master  1:slave

#define TCFG_IIS_OUTPUT_EN                    (ENABLE && TCFG_IIS_ENABLE)   // Output enable
#define TCFG_IIS_OUTPUT_PORT                  (0) // 0:portA  1:portB                  // Port selection
#define TCFG_IIS_OUTPUT_CH_NUM                1 //0:mono,1:stereo           // Only supports stereo
#define TCFG_IIS_OUTPUT_SR                    44100                         // Sampling rate (if the output and input are the same port, the same sampling rate is required)
#define TCFG_IIS_OUTPUT_DATAPORT_SEL          0                             // Select channel 0

#define TCFG_IIS_INPUT_EN                    (DISABLE && TCFG_IIS_ENABLE)   // Input enable
#define TCFG_IIS_INPUT_PORT                  (0) // 0:portA  1:portB                   // Port selection
#define TCFG_IIS_INPUT_CH_NUM                1 //0:mono,1:stereo            // Only supports stereo
#define TCFG_IIS_INPUT_SR                    44100                          // Sampling rate (if the output and input are the same port, the same sampling rate is required)
#define TCFG_IIS_INPUT_DATAPORT_SEL          2                              // Select channel 2

//*********************************************************************************//
//                                  fat File system configuration                                       //
//*********************************************************************************//
#define CONFIG_FATFS_ENABLE					DISABLE




//*********************************************************************************//
//                                  encoder  configuration                                   //
//*********************************************************************************//
#define TCFG_ENC_CVSD_ENABLE                DISABLE
#define TCFG_ENC_MSBC_ENABLE                DISABLE
#define TCFG_ENC_MP3_ENABLE                 DISABLE
#define TCFG_ENC_ADPCM_ENABLE               DISABLE
#define TCFG_ENC_SBC_ENABLE                 DISABLE
#define TCFG_ENC_OPUS_ENABLE                DISABLE
#define TCFG_ENC_SPEEX_ENABLE               DISABLE

//*********************************************************************************//
//ali ai profile
#define DUEROS_DMA_EN              0  //not surport
#define TRANS_DATA_EN              0  //not surport
#define	ANCS_CLIENT_EN			   0

#if (DUEROS_DMA_EN || TRANS_DATA_EN || ANCS_CLIENT_EN)
#define BT_FOR_APP_EN			   1
#else
#define BT_FOR_APP_EN			   0
#endif

//*********************************************************************************//
//                                 Power switching configuration                                    //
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
#define AUDIO_SURROUND_CONFIG     0  //3d surround

#define AUDIO_VBASS_CONFIG        0  //Virtual bass, virtual bass does not support four channels
#define AUDIO_SPECTRUM_CONFIG     0  //Frequency response energy value acquisition interface
#define AUDIO_MIDI_CTRL_CONFIG    0  //midi electronic keyboard interface enable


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
//                                 compile warning                                         //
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
#error "Use ducking function and turn on custom digital volume adjustment!!!"
#endif

#if ((TCFG_NORFLASH_DEV_ENABLE || TCFG_NOR_FS_ENABLE) &&  TCFG_UI_ENABLE)
#error "Pin multiplexing problem, you need to close the UI to use norflash! ! !"
#endif


#if ((TCFG_APP_RECORD_EN) && (TCFG_USER_TWS_ENABLE))
#error "TWS does not currently support the recording function"
#endif

#include "app_config.h"
#if ((TCFG_SD0_ENABLE) && (TCFG_SD0_PORTS == 'D') && ((RECORDER_MIX_EN) || (TCFG_SD0_DET_MODE == SD_CMD_DECT)))
/*
 1.If there is a recording function in FM mode, that is, when FM and SD work at the same time, then the SD IO cannot use the PB0, PB2, and PB3 ports.
 2.If the FM mode does not have the recording function, that is, FM and SD will not work at the same time, then the SD IO can use the PB0, PB2, and PB3 ports.
   But SD cannot use CMD detection. To use CLK or IO detection, this requires hardware support, such as a 3.3K resistor or sacrificing another pin for IO detection*
 */
#error "SD IO uses group D port pins to interfere with FM! ! !"
#endif


#if (RECORDER_MIX_BT_PHONE_EN && TCFG_RECORD_FOLDER_DEV_ENABLE)
#error "Due to insufficient resources, AC696 cannot turn on these two functions at the same time! ! !"
#endif


#if ((TCFG_BD_NUM == 2)&&((TCFG_DEC_M4A_ENABLE)||(TCFG_DEC_ALAC_ENABLE)))
#error "1to2 does not support ma4 and alac formats! ! !"
#endif

/* #if (TCFG_EQ_ONLINE_ENABLE && (!TCFG_EFFECT_TOOL_ENABLE) || (!TCFG_EQ_ONLINE_ENABLE && (TCFG_EFFECT_TOOL_ENABLE))) */
// #error "Online debugging of sound effects requires enabling the tuning tool macro TCFG_EFFECT_TOOL_ENABLE"
/* #endif */

#if TCFG_DYNAMIC_EQ_ENABLE && !TCFG_DRC_ENABLE //After dynamic eq is enabled, drc needs to be connected for amplitude control.
#error "After dynamic eq is enabled, TCFG_DRC_ENABLE needs to be enabled to access drc for amplitude control."
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && !TCFG_AUDIO_MDRC_ENABLE
#error "After dynamic eq is enabled, TCFG_AUDIO_MDRC_ENABLE needs to be enabled to access multi-band drc for amplitude control."
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && TCFG_EQ_DIVIDE_ENABLE
#error "High-end speaker tuning does not support four channels"
#endif
#if TCFG_EQ_DIVIDE_ENABLE && (TCFG_AUDIO_DAC_CONNECT_MODE != DAC_OUTPUT_FRONT_LR_REAR_LR)
#error "The eq effect is independent and the four-channel macro DAC_OUTPUT_FRONT_LR_REAR_LR needs to be enabled."
#endif
#if SOUND_TRACK_2_P_X_CH_CONFIG && !TCFG_EQ_DIVIDE_ENABLE
#error  "2.1/2.2 channel, macro TCFG_EQ_DIVIDE_ENABLE needs to be enabled"
#endif
/* #if SOUND_TRACK_2_P_X_CH_CONFIG && TCFG_AUDIO_MDRC_ENABLE */
// #error  "2.1/2.2 channels, multi-band DRC is not supported"
/* #endif */
#if TCFG_MIC_VOICE_CHANGER_ENABLE && (TCFG_MIC_EFFECT_SEL != MIC_EFFECT_ECHO)
#error  "Voice change currently supports loading ECHO sound effects"
#endif
#if TCFG_USER_TWS_ENABLE && TCFG_MIC_EFFECT_ENABLE &&((TCFG_MIC_EFFECT_SEL != MIC_EFFECT_ECHO) && (TCFG_MIC_EFFECT_SEL != MIC_EFFECT_MEGAPHONE))
#error "When using tws, only ehco reverb or megaphone is supported."
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && (!AUDIO_VBASS_CONFIG)
#error "High-end speaker tuning requires enabling virtual bass AUDIO_VBASS_CONFIG"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && SOUND_TRACK_2_P_X_CH_CONFIG
#error "High-end speaker tuning does not support 2.1/2.2 channels"
#endif
#if TCFG_DYNAMIC_EQ_ENABLE && TCFG_MIC_EFFECT_ENABLE
#error "High-end speaker tuning does not support reverberation"
#endif
#if AUDIO_VBASS_CONFIG && TCFG_MIC_EFFECT_ENABLE
#error "Reverb and virtual bass do not support simultaneous opening"
#endif

#if MUSIC_EXT_EQ_AFTER_DRC && TCFG_DYNAMIC_EQ_ENABLE
#error "When dynamic eq is enabled, there is no need to enable extended eq MUSIC_EXT_EQ_AFTER_DRC"
#endif


#if TCFG_USER_TWS_ENABLE && (AUDIO_VBASS_CONFIG && TCFG_DRC_ENABLE)
#error "The pair of speakers does not support virtual bass."
#endif

#if TCFG_USER_TWS_ENABLE && (TCFG_DRC_ENABLE && AUDIO_EFFECTS_DRC_AT_RAM) && (!TCFG_MIC_EFFECT_ENABLE)
#error "The box does not support DRC code to put RAM, you need to turn off the macro AUDIO_EFFECTS_DRC_AT_RAM"
#endif

#if TCFG_USER_TWS_ENABLE && (TCFG_EQ_ENABLE && AUDIO_EFFECTS_EQ_AT_RAM) && (!TCFG_MIC_EFFECT_ENABLE)
#error "The box does not support eq code to put RAM, you need to turn off the macro AUDIO_EFFECTS_EQ_AT_RAM"
#endif

#if (CONFIG_CPU_BR25) && TCFG_AUDIO_MDRC_ENABLE
#error "AC696N does not support multi-band drc"
#endif

#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN) && (AUDIO_VBASS_CONFIG && TCFG_DRC_ENABLE))
#error "AC696N does not support simultaneous use of virtual bass and mixed recording"
#endif
#if AUDIO_VBASS_CONFIG && TCFG_AUDIO_OUT_EQ_ENABLE
#error "AC696N does not support the simultaneous use of virtual bass and treble bass"
#endif
#if TCFG_AUDIO_OUT_DRC_ENABLE && TCFG_AUDIO_OUT_EQ_ENABLE
#error "AC696N does not support the simultaneous use of high and low eq and high and low drc"
#endif

#if ((RECORDER_MIX_EN && RECORDER_MIX_BT_PHONE_EN) && (TCFG_SOUNDBOX_TOOL_ENABLE || TCFG_EFFECT_TOOL_ENABLE) && (TCFG_LED7_RUN_RAM))
#error "AC696N does not support the simultaneous use of mixed recording, online debugging tools, UI code and RAM"
#endif


///<<<<Do not define all macro definitions after compilation warnings! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! !
///<<<<Do not define all macro definitions after compilation warnings! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! ! !


//*********************************************************************************//
//                                 Configuration completed                                         //
//*********************************************************************************//


#endif //CONFIG_BOARD_AC6965A_MH_M18
#endif //CONFIG_BOARD_AC6965A_MH_M18_CFG_H
