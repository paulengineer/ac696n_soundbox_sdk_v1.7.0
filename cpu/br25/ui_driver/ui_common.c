/*--------------------------------------------------------------------------*/
/**@file UI_common.c
   @brief UI displays public functions
   @details
   @author bingquan Cai
   @date 2012-8-30
   @note AC319N
*/
/*----------------------------------------------------------------------------*/
#include "includes.h"

static const u8 asc_number[] = "0123456789";    ///<0~9 ascii code table

/*----------------------------------------------------------------------------*/
/**@brief Get the ones digit of a decimal number
   @param i: A one-digit decimal number entered
   @return None
   @note void itoa1(u8 i, u8 *buf)
*/
/*----------------------------------------------------------------------------*/
void itoa1(u8 i, u8 *buf)
{
    buf[0] = asc_number[i % 10];
}

/*----------------------------------------------------------------------------*/
/**@brief Gets each digit of a 2-digit decimal number
   @param i: A 2-digit decimal number entered
   @return None
   @note void itoa2(u8 i)
*/
/*----------------------------------------------------------------------------*/
void itoa2(u8 i, u8 *buf)
{
    buf[0] = asc_number[(i % 100) / 10];
    buf[1] = asc_number[(i % 10)];
}
/*----------------------------------------------------------------------------*/
/**@brief Gets each digit of a 3-digit decimal number
   @param i: A 3-digit decimal number entered
   @return None
   @note void itoa3(u8 i, u8 *buf)
*/
/*----------------------------------------------------------------------------*/
void itoa3(u16 i, u8 *buf)
{
    buf[0] = asc_number[(i % 1000) / 100];
    buf[1] = asc_number[(i % 100) / 10];
    buf[2] = asc_number[i % 10];
}
/*----------------------------------------------------------------------------*/
/**@brief Gets each digit of a 4-digit decimal number
   @param i: A 4-digit decimal number entered
   @return None
   @note void itoa4(u8 i, u8 *buf)
*/
/*----------------------------------------------------------------------------*/
void itoa4(u16 i, u8 *buf)
{
    buf[0] = asc_number[(i % 10000) / 1000]; //thousand
    buf[1] = asc_number[(i % 1000) / 100]; //Hundred
    buf[2] = asc_number[(i % 100) / 10]; //ten
    buf[3] = asc_number[i % 10]; //indivual
}


