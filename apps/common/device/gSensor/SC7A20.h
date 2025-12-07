/*
Copyright (c) 2019 Silan MEMS. All Rights Reserved.
*/
#ifndef SC7A20_H
#define SC7A20_H

/********Add IIC header file*******************/
//#include "i2c.h"
/***************************************/


/***Please configure the (7bit) IIC address according to the actual wiring conditions before using the driver******/
/**SC7A20’s SDO pin is grounded: 0x18*******************/
/**The SDO pin of SC7A20 is connected to the power supply: 0x19*******************/
#define SC7A20_W_ADDR          (0x19U << 1 | 0x0)
#define SC7A20_R_ADDR          (0x19U << 1 | 0x1)
/*******************************************************/

#define SC7A20_CLICK_TH          0x38                //Click trigger threshold. If a single tap cannot trigger an interrupt, please adjust the following parameter to a smaller value. If a single tap is too sensitive, please adjust the following parameter to a larger value.
#define SC7A20_CLICK_WINDOWS     0x05                //Click effective window
#define SC7A20_CLICK_LATENCY     0x10                //Click interrupt duration, when odr = 0x10, time = 16 *2.5ms
#define SC7A20_INT_LEVEL         0x02                //0x02 is low level during interrupt, 0x0 is high level
//If the interrupt can be triggered but cannot be recognized as a click, please adjust the parameter TH1 in the following function.
//If single click can trigger, shaking will trigger multiple clicks. Please reduce the parameter TH2 in the following function.
//If a single click can trigger, the multi-click function is difficult to implement. Please increase the parameter TH2 in the following function.
#define SC7A20_TH1               40
#define SC7A20_TH2               50

#define click_pp_num    (unsigned short)10*25  //10 corresponds to 0.5s (you don’t need to worry about the *25 at the end)
#define click_max_num   (unsigned short)60*25  // 60 corresponds to 3 seconds



/*************Driver initialization function*******************/
unsigned char  SC7A20_Config(void);
/*In *SC7A20_Config function, ODR defaults to 0x7f 400HZ/6f 200HZ **************/
/**In the SC7A20_Config function, HP defaults to 0xOC to enable high-pass filtering **************/
/*In the *SC7A20_Config function, click_int defaults to 0x80 and maps the Click interrupt to INT1*************/
/**In the SC7A20_Config function, range defaults to 0x90 4g range*****************/
/*In the *SC7A20_Config function, fifo_en defaults to 0x40 to enable fifo************/
/**In the SC7A20_Config function, fifo_mode defaults to 0x80 Stream mode*****************/
/**In the SC7A20_Config function, click_mode defaults to 0x15 and clicks on the 3rd axis to trigger ****************/
/**In the SC7A20_Config function, click_th defaults to 0x38 Click trigger threshold*******************/
/**In the SC7A20_Config function, click_window defaults to 0x05 Click effective window*******************/
/**In the SC7A20_Config function, click_latency defaults to 0x10 Click interrupt duration*******************/

/*************The returned data is as follows*****************/
/**return: 1 IIC communication is normal, IC is online***************/
/**return: 0; IIC communication abnormality or IC not online***************/

/*************Click status detection*******************/
char SC7A20_Click_Read(int TH1, int TH2);
/*************TH1 Adjust click sensitivity, default 9000*****************/
/*************TH2 Default 6000*****************/
/*************TH3 default 7000*******************/
/*************The returned data is as follows*****************/
/**return: 1 Single tap is valid*******************/
/**return: 0; Single tap is invalid***************/


/*************External interrupt calls the click function*****************/
char SC7A20_Click_Alog(void);
/*************The returned data is as follows*****************/
/**return: 1 Single tap is valid*******************/
/**return: 0; Single tap is invalid***************/


/*************The timer interrupt calls the click status function*************/
char SC7A20_click_status(void);
/*************The returned data is as follows*******************/
/**return: N N taps are valid*******************/


/**reg map***************/
#define SC7A20_OUT_TEMP_L       0x0C
#define SC7A20_OUT_TEMP_H       0x0D
#define SC7A20_WHO_AM_I         0x0F
#define SC7A20_USER_CAL_START   0x13
#define SC7A20_USER_CAL_END     0x1A
#define SC7A20_NVM_WR           0x1E
#define SC7A20_TEMP_CFG         0x1F
#define SC7A20_CTRL_REG1        0x20
#define SC7A20_CTRL_REG2        0x21
#define SC7A20_CTRL_REG3        0x22
#define SC7A20_CTRL_REG4        0x23
#define SC7A20_CTRL_REG5        0x24
#define SC7A20_CTRL_REG6        0x25
#define SC7A20_REFERENCE        0x26
#define SC7A20_STATUS_REG       0x27
#define SC7A20_OUT_X_L          0x28
#define SC7A20_OUT_X_H          0x29
#define SC7A20_OUT_Y_L          0x2A
#define SC7A20_OUT_Y_H          0x2B
#define SC7A20_OUT_Z_L          0x2C
#define SC7A20_OUT_Z_H          0x2D
#define SC7A20_FIFO_CTRL_REG    0x2E
#define SC7A20_SRC_REG          0x2F
#define SC7A20_INT1_CFG         0x30
#define SC7A20_INT1_SOURCE      0x31
#define SC7A20_INT1_THS         0x32
#define SC7A20_INT1_DURATION    0x33
#define SC7A20_INT2_CFG         0x34
#define SC7A20_INT2_SOURCE      0x35
#define SC7A20_INT2_THS         0x36
#define SC7A20_INT2_DURATION    0x37
#define SC7A20_CLICK_CFG        0x38
#define SC7A20_CLICK_SRC        0x39
#define SC7A20_CLICK_THS        0x3A
#define SC7A20_TIME_LIMIT       0x3B
#define SC7A20_TIME_LATENCY     0x3C
#define SC7A20_TIME_WINDOW      0x3D
#define SC7A20_ACT_THS          0x3E
#define SC7A20_ACT_DURATION     0x3F

#endif // S c7 a20 h

