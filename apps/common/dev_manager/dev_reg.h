#ifndef __DEV_REG_H__
#define __DEV_REG_H__

#include "system/includes.h"
#include "typedef.h"

///Device parameter control handle
struct __dev_reg {
    char *logo;//The logical drive letter used by the device selection
    char *name;//Device name, used by underlying matching device nodes
    char *storage_path;//Device path, used when mounting the file system
    char *root_path;//Device file system root directory
    char *fs_type;//File system type, such as: fat, sdfile
};


extern const struct __dev_reg dev_reg[];

#endif//Dev reg h


