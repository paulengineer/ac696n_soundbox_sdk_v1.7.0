#ifndef __BROWSER_H__
#define __BROWSER_H__

#include "typedef.h"
#include "app_config.h"

///Device ID enumeration corresponding to smartbox
enum {
    BS_UDISK = 0,
    BS_SD0,
    BS_SD1,
    BS_FLASH,
    BS_AUX,
    BS_DEV_MAX,
};

//Smartbox browse device mapping
char *smartbox_browser_dev_remap(u32 index);
//Smartbox obtains file browsing suffix configuration
char *smartbox_browser_file_ext(void);
//Smartbox gets file browsing suffix configuration data length
u16 smartbox_browser_file_ext_size(void);
//smartbox limits the length of file names (including folders, such as: xxx~~~, if omitted, it is represented by "~~~")
u16 file_name_cut(u8 *name, u16 len, u16 len_limit);
//Smartbox file browsing starts
void smartbox_browser_start(u8 *data, u16 len);
//Smartbox file browsing stopped
void smartbox_browser_stop(void);
//Smartbox file browsing busy query
bool smartbox_browser_busy(void);

#endif//Smartbox h

