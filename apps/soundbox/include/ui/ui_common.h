#ifndef _UI_COMMON_H_
#define _UI_COMMON_H_

#include "typedef.h"
/*=================== Convert decimal value (1 digit) to ASCII value =================== */
void itoa1(u8 i, u8 *buf);
/*=================== Convert decimal value (2 digits) to ASCII value =================== */
void itoa2(u8 i, u8 *buf);
/*=================== Convert decimal value (3 digits) to ASCII value =================== */
void itoa3(u16 i, u8 *buf);
/*=================== Convert decimal value (4 digits) to ASCII value =================== */
void itoa4(u16 i, u8 *buf);


#endif
