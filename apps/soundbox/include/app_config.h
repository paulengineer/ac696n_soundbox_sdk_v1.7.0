#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/*
 *System printing master switch
 */


#ifdef CONFIG_RELEASE_ENABLE
#define LIB_DEBUG    0
#else
#define LIB_DEBUG    1
#endif

#define CONFIG_DEBUG_LIB(x)         (x & LIB_DEBUG)

#define CONFIG_DEBUG_ENABLE

#ifndef CONFIG_DEBUG_ENABLE
//#define CONFIG_DEBUG_LITE_ENABLE //Lightweight printing switch, closed by default
#endif

//*********************************************************************************//
//						APP application default configuration //
//Attention! ! ! Notice! ! ! Notice! ! !         	                                       //
//1. The following configures the default macro definitions for each app application direction //
//2. Direct modification of the configuration here is prohibited //
//3. If the application direction configuration is inconsistent with the following default configuration, it must be redefined in your own board //
//4. Configuration of the application direction. Only the broad functional direction is defined here. Please define the detailed macro definition in the board //
//*********************************************************************************//

// #define TCFG_MIXER_EXT_ENABLE											0

#define TCFG_PC_BACKMODE_ENABLE											0

#define TCFG_ENC_WRITE_FILE_ENABLE		                                1

#define TCFG_MEDIA_LIB_USE_MALLOC										1

#define TCFG_AEC_ENABLE													1

#define TCFG_DEV_UPDATE_IF_NOFILE_ENABLE								1

#define TCFG_DEV_MANAGER_ENABLE											1

#define SD_BAUD_RATE_CHANGE_WHEN_SCAN                                   (12000000L)

#define VM_SPI_CODE_SEC_AT_DATA_RAM                                     0

#if (!VM_SPI_CODE_SEC_AT_DATA_RAM)
#define TCFG_VM_SPI_CODE_AT_RAM_DYANMIC                                 1
#else
#define TCFG_VM_SPI_CODE_AT_RAM_DYANMIC                                 0
#endif

//*********************************************************************************//
//						Please define the default configuration of APP application before //
//						Please define the default configuration of APP application before //
//						Please define the default configuration of APP application before //
//*********************************************************************************//
#include "asm/clock_define.h"
#include "board_config.h"
#include "btcontroller_mode.h"
#include "user_cfg_id.h"


#define STYLE_JL_WTACH              (1)//Color screen demo
#define STYLE_JL_SOUNDBOX           (2)//Dot matrix screen demo
#define STYLE_JL_CHARGE             (3)//Dot matrix screen charging compartment
#define STYLE_JL_LED7               (4)//Led7
#define STYLE_UI_SIMPLE             (5)//no ui framework




#ifdef CONFIG_SDFILE_ENABLE

#define SDFILE_DEV				"sdfile"
#define SDFILE_MOUNT_PATH     	"mnt/sdfile"

#if (USE_SDFILE_NEW)
#define SDFILE_APP_ROOT_PATH       	SDFILE_MOUNT_PATH"/app/"  //App partition
#define SDFILE_RES_ROOT_PATH       	SDFILE_MOUNT_PATH"/res/"  //Resource file partition
#else
#define SDFILE_RES_ROOT_PATH       	SDFILE_MOUNT_PATH"/C/"
#endif

#endif

#define RTC_CLK_RES_SEL             CLK_SEL_32K     //Rtc clock source selection: clk sel 32 k/clk sel 12 m/clk sel 24 m

//*********************************************************************************//
//                                 Test mode configuration //
//*********************************************************************************//
#if (CONFIG_BT_MODE != BT_NORMAL)
#undef  TCFG_BD_NUM
#define TCFG_BD_NUM						          1

#undef  TCFG_USER_TWS_ENABLE
#define TCFG_USER_TWS_ENABLE                      0     //Tws function enabled

#undef  TCFG_USER_BLE_ENABLE
#define TCFG_USER_BLE_ENABLE                      1     //Ble function enabled

#undef  TCFG_AUTO_SHUT_DOWN_TIME
#define TCFG_AUTO_SHUT_DOWN_TIME		          0

#undef  TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN						      0

#undef  TCFG_LOWPOWER_LOWPOWER_SEL
#define TCFG_LOWPOWER_LOWPOWER_SEL                0

#undef TCFG_AUDIO_DAC_LDO_VOLT
#define TCFG_AUDIO_DAC_LDO_VOLT			    DUT_AUDIO_DAC_LDO_VOLT

#undef TCFG_LOWPOWER_POWER_SEL
#define TCFG_LOWPOWER_POWER_SEL				PWR_LDO15

#undef  TCFG_PWMLED_ENABLE
#define TCFG_PWMLED_ENABLE					DISABLE_THIS_MODULE

#undef  TCFG_ADKEY_ENABLE
#define TCFG_ADKEY_ENABLE                   DISABLE_THIS_MODULE

#undef  TCFG_IOKEY_ENABLE
#define TCFG_IOKEY_ENABLE					DISABLE_THIS_MODULE

#undef TCFG_TEST_BOX_ENABLE
#define TCFG_TEST_BOX_ENABLE			    0

#undef TCFG_AUTO_SHUT_DOWN_TIME
#define TCFG_AUTO_SHUT_DOWN_TIME		          0

#undef TCFG_POWER_ON_NEED_KEY
#define TCFG_POWER_ON_NEED_KEY				      0

#undef TCFG_SD0_ENABLE
#define TCFG_SD0_ENABLE				0

#undef TCFG_SD1_ENABLE
#define TCFG_SD1_ENABLE				0

#undef TCFG_APP_PC_EN
#define TCFG_APP_PC_EN					    0

#undef TCFG_PC_ENABLE
#define TCFG_PC_ENABLE                     0

#undef TCFG_UDISK_ENABLE
#define TCFG_UDISK_ENABLE				0

/* #undef TCFG_UART0_ENABLE
#define TCFG_UART0_ENABLE					DISABLE_THIS_MODULE */

#endif //(CONFIG_BT_MODE != BT_NORMAL)

/////Make sure to include usb after undef above
#include "usb_common_def.h"


#if TCFG_USER_TWS_ENABLE


#define CONFIG_TWS_COMMON_ADDR_AUTO             0       /* Automatically generate the mac address after tws pairing */
#define CONFIG_TWS_COMMON_ADDR_USED_LEFT        1       /* Use the MAC address of the left ear as the address after TWS pairing
                                                           Can be used with the programmer MAC address auto-increment function
                                                           Multiple units cross-matching will cause the same MAC address */
#ifdef CONFIG_APP_BT_ENABLE
#define CONFIG_TWS_USE_COMMMON_ADDR             1      /* tws uses public address */
#define CONFIG_TWS_COMMON_ADDR_SELECT           CONFIG_TWS_COMMON_ADDR_USED_LEFT
#else
#define CONFIG_TWS_USE_COMMMON_ADDR             1      /* tws uses public address */
#define CONFIG_TWS_COMMON_ADDR_SELECT           CONFIG_TWS_COMMON_ADDR_AUTO
#endif
//*********************************************************************************//
//                                 On-ear configuration configuration //
//*********************************************************************************//
#define CONFIG_TWS_CONNECT_SIBLING_TIMEOUT    4    /* The timeout time for pair-to-ear interconnection after power on or timeout disconnection, unit s */
#define CONFIG_TWS_REMOVE_PAIR_ENABLE              /* Double-click the button to delete pairing information without connecting to the phone. */
#define CONFIG_TWS_POWEROFF_SAME_TIME         1    /*When the button is turned off, both earphones are turned off at the same time.*/

#define ONE_KEY_CTL_DIFF_FUNC                 1    /*Control two functions with one button through the left and right ears*/
#define CONFIG_TWS_SCO_ONLY_MASTER			  0	   /*During a call, only the host makes sound*/

/* Pairing method selection */
#define CONFIG_TWS_PAIR_BY_CLICK            0      /* Press button to initiate pairing */
#define CONFIG_TWS_PAIR_BY_AUTO             1      /* Automatic pairing at power on */
#define CONFIG_TWS_PAIR_BY_FAST_CONN        2      /* Quick connection at startup, the connection speed is faster than automatic pairing, and the cancellation of pairing operation is not supported */
#define CONFIG_TWS_PAIR_MODE                CONFIG_TWS_PAIR_BY_CLICK

#define CONFIG_TWS_PAIR_ALL_WAY             0      /* tws anytime link search  */

#define CONFIG_TWS_PAIR_BY_BOTH_SIDES       0      /* tws needs to be pressed on both sides at the same time to pair. */
#define CONFIG_TWS_DISCONN_NO_RECONN        0      /* Pressing the button to disconnect tws will not reconnect. Call tws_api_detach(TWS_DETACH_BY_REMOVE_NO_RECONN);*/


/* Channel determination method selection */
#define CONFIG_TWS_MASTER_AS_LEFT             0 //Host as left ear
#define CONFIG_TWS_AS_LEFT_CHANNEL            1 //Fix left ear
#define CONFIG_TWS_AS_RIGHT_CHANNEL           2 //Fix right ear
#define CONFIG_TWS_LEFT_START_PAIR            3 //Double-click to initiate pairing of the headset as the left ear
#define CONFIG_TWS_RIGHT_START_PAIR           4 //Double-click the earphone to initiate pairing as the right ear
#define CONFIG_TWS_EXTERN_UP_AS_LEFT          5 //There is an external pull-up resistor as the left ear
#define CONFIG_TWS_EXTERN_DOWN_AS_LEFT        6 //There is an external pull-down resistor as the left ear
#define CONFIG_TWS_SECECT_BY_CHARGESTORE      7 //The charging compartment determines the left and right ears
#define CONFIG_TWS_CHANNEL_SELECT             CONFIG_TWS_LEFT_START_PAIR //Pairing method selection

#define CONFIG_TWS_CHANNEL_CHECK_IO           IO_PORTA_07					//Pull up and down resistor detection pin


#if CONFIG_TWS_PAIR_MODE != CONFIG_TWS_PAIR_BY_CLICK
#if (CONFIG_TWS_CHANNEL_SELECT == CONFIG_TWS_LEFT_START_PAIR) ||\
    (CONFIG_TWS_CHANNEL_SELECT == CONFIG_TWS_RIGHT_START_PAIR)
#undef CONFIG_TWS_CHANNEL_SELECT
#define CONFIG_TWS_CHANNEL_SELECT             CONFIG_TWS_MASTER_AS_LEFT
#endif

#if CONFIG_TWS_PAIR_MODE == CONFIG_TWS_PAIR_BY_AUTO
#define CONFIG_TWS_AUTO_PAIR_WITHOUT_UNPAIR     /* You can pair new headphones without unpairing them */
#endif

#if CONFIG_TWS_PAIR_MODE == CONFIG_TWS_PAIR_BY_FAST_CONN
#undef CONFIG_TWS_REMOVE_PAIR_ENABLE
#endif

#endif




#if TCFG_CHARGESTORE_ENABLE
#undef CONFIG_TWS_CHANNEL_SELECT
#define CONFIG_TWS_CHANNEL_SELECT             CONFIG_TWS_SECECT_BY_CHARGESTORE	//The charging compartment is divided into left and right
#endif //Tcfg chargestore enable


#if TCFG_TEST_BOX_ENABLE && (!TCFG_CHARGESTORE_ENABLE)
#define CONFIG_TWS_SECECT_CHARGESTORE_PRIO    1 //The test box is configured to give priority to left and right ears.
#else
#define CONFIG_TWS_SECECT_CHARGESTORE_PRIO    0
#endif //Tcfg test box enable

//*********************************************************************************//
//                                 In-ear battery display method //
//*********************************************************************************//

#if BT_SUPPORT_DISPLAY_BAT
#define CONFIG_DISPLAY_TWS_BAT_LOWER          1 //Battery display on the earphone mobile phone shows the battery level of the low-battery earphones.
#define CONFIG_DISPLAY_TWS_BAT_HIGHER         2 //The power display on the mobile phone of the pair of earphones shows the power of the high-power earphones.
#define CONFIG_DISPLAY_TWS_BAT_LEFT           3 //Battery display on the mobile phone of the pair of earphones, showing the battery level of the left ear
#define CONFIG_DISPLAY_TWS_BAT_RIGHT          4 //The power display on the mobile phone of the right ear shows the power of the right ear.

#define CONFIG_DISPLAY_TWS_BAT_TYPE           CONFIG_DISPLAY_TWS_BAT_LOWER
#endif //Bt support display bat

#define CONFIG_DISPLAY_DETAIL_BAT             0 //Ble broadcast shows specific battery level
#define CONFIG_NO_DISPLAY_BUTTON_ICON         1 //Ble broadcast does not display the button interface, and the smart charging compartment is set to 1

#endif //Tcfg user tws enable

#if(CONFIG_CPU_BR25)
#if TCFG_USER_TWS_ENABLE
#define CONFIG_BT_RX_BUFF_SIZE  (12 * 1024)

#else
#if (TCFG_USER_BLE_ENABLE || RECORDER_MIX_EN)
#define CONFIG_BT_RX_BUFF_SIZE  (10 * 1024 + 512)
#else
#if (TCFG_BD_NUM == 2)
#define CONFIG_BT_RX_BUFF_SIZE  (14 * 1024)
#else
#define CONFIG_BT_RX_BUFF_SIZE  (12 * 1024)
#endif
#endif
#endif

#else
#define CONFIG_BT_RX_BUFF_SIZE  (12 * 1024)
#endif


#if(CONFIG_CPU_BR25)

#if TCFG_USER_TWS_ENABLE
#if TCFG_BT_SUPPORT_AAC
#define CONFIG_BT_TX_BUFF_SIZE  (4 * 1024)
#else
#define CONFIG_BT_TX_BUFF_SIZE  (3 * 1024)
#endif
#else
#if TCFG_BT_SUPPORT_AAC
#define CONFIG_BT_TX_BUFF_SIZE  (3 * 1024)
#else
#if (RECORDER_MIX_EN)
#define CONFIG_BT_TX_BUFF_SIZE  (2 * 1024 - 512)
#else
#if TCFG_USER_EMITTER_ENABLE
#if (TCFG_BD_NUM == 2)
#define CONFIG_BT_TX_BUFF_SIZE  (12 * 1024)
#else
#define CONFIG_BT_TX_BUFF_SIZE  (8 * 1024)
#endif
#else
#if (TCFG_BD_NUM == 2)
#define CONFIG_BT_TX_BUFF_SIZE  (4 * 1024)
#else
#define CONFIG_BT_TX_BUFF_SIZE  (2 * 1024)
#endif
#endif
#endif

#endif
#endif

#else

#if TCFG_BT_SUPPORT_AAC
#define CONFIG_BT_TX_BUFF_SIZE  (4 * 1024)
#else
#define CONFIG_BT_TX_BUFF_SIZE  (3 * 1024)
#endif

#endif

#ifndef CONFIG_NEW_BREDR_ENABLE

#if TCFG_USER_TWS_ENABLE

#if CONFIG_LOCAL_TWS_ENABLE
#define CONFIG_TWS_BULK_POOL_SIZE  (4 * 1024)
#else
#define CONFIG_TWS_BULK_POOL_SIZE  (2 * 1024)
#endif
#endif
#endif

#if TCFG_APP_BT_EN

#else

#undef CONFIG_BT_RX_BUFF_SIZE
#define CONFIG_BT_RX_BUFF_SIZE  (0)

#undef CONFIG_BT_TX_BUFF_SIZE
#define CONFIG_BT_TX_BUFF_SIZE  (0)

#undef CONFIG_TWS_BULK_POOL_SIZE
#define CONFIG_TWS_BULK_POOL_SIZE  (0)

#endif

#if (CONFIG_BT_MODE != BT_NORMAL)
////bqb If you test 3M tx buf, it is best to increase the size
#undef  CONFIG_BT_TX_BUFF_SIZE
#define CONFIG_BT_TX_BUFF_SIZE  (6 * 1024)

#endif

#define CONFIG_FM_MOVABLE_CODE_SIZE     (0x3330 + 0x100)
//*********************************************************************************//
//                                 Power switching configuration //
//*********************************************************************************//

#define PHONE_CALL_USE_LDO15	CONFIG_PHONE_CALL_USE_LDO15


#ifdef CONFIG_FPGA_ENABLE

#undef TCFG_CLOCK_OSC_HZ
#define TCFG_CLOCK_OSC_HZ		12000000

#endif

#if TCFG_APP_MUSIC_EN
#define CONFIG_SD_UPDATE_ENABLE
#define CONFIG_USB_UPDATE_ENABLE
#endif

//*********************************************************************************//
//                                  Low power configuration //
//*********************************************************************************//
#if TCFG_IRKEY_ENABLE
#undef  TCFG_LOWPOWER_LOWPOWER_SEL
#define TCFG_LOWPOWER_LOWPOWER_SEL			0                     //Turning on infrared does not enter low power consumption
#endif  /* #if TCFG_IRKEY_ENABLE */

//*********************************************************************************//
//                                 Upgrade configuration //
//*********************************************************************************//
#if (defined(CONFIG_CPU_BR30)) || defined(CONFIG_CPU_BR25) || defined(CONFIG_CPU_BR23)
//Upgrade LED display enable
#define UPDATE_LED_REMIND
//Upgrade prompt sound enable
#define UPDATE_VOICE_REMIND
#endif

#if (defined(CONFIG_CPU_BR23) || defined(CONFIG_CPU_BR25))
//Upgrade IO to remain enabled
//#define DEV_UPDATE_SUPPORT_JUMP //Currently only supported by br23\br25
#endif

#if (defined(CONFIG_CPU_BR23) || defined(CONFIG_CPU_BR25))
#define USER_UART_UPDATE_ENABLE           0//Used for customers to develop host computers or multi-mcu serial port upgrade solutions

#define UART_UPDATE_SLAVE	0
#define UART_UPDATE_MASTER	1

//Configure the role of serial port upgrade
#define UART_UPDATE_ROLE	UART_UPDATE_SLAVE

#if USER_UART_UPDATE_ENABLE
#undef TCFG_CHARGESTORE_ENABLE
#undef TCFG_TEST_BOX_ENABLE
#define TCFG_CHARGESTORE_ENABLE				DISABLE_THIS_MODULE       //User serial port upgrade also uses uar t1
#endif

#endif  //User uart update enable


#define DEV_BEFORE_UPDATE_PROMPT		0

//*********************************************************************************//
//                                 Recording configuration //
//*********************************************************************************//
//Recording folder name definition, you can modify the recording folder name by modifying here
#define REC_FOLDER_NAME				"JL_REC"

#endif

