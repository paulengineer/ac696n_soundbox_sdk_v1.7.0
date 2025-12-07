#ifndef _VM_H_
#define _VM_H_

#include "ioctl.h"
#include "device/device.h"

#define IOCTL_SET_VM_INFO               _IOW('V', 1, 1)
#define IOCTL_GET_VM_INFO               _IOW('V', 2, 1)
// enum {
//     #<{(|
//      *User-defined configuration items (0-64)
//      |)}>#
//     #<{(| ... |)}>#
// }

// VM define and api
typedef u16 vm_hdl;

struct vm_table {
    u16  index;
    u16 value_byte;
    int value;      //cache value which value_byte <= 4
};

typedef enum _vm_err {
    VM_ERR_NONE = 0,
    VM_INDEX_ERR = -0x100,
    VM_INDEX_EXIST,     //0xFF
    VM_DATA_LEN_ERR,    //0xFE
    VM_READ_NO_INDEX,   //0xFD
    VM_READ_DATA_ERR,   //0xFC
    VM_WRITE_OVERFLOW,  //0xFB
    VM_NOT_INIT,
    VM_INIT_ALREADY,
    VM_DEFRAG_ERR,
    VM_ERR_INIT,
    VM_ERR_PROTECT
} VM_ERR;

enum {
    LOAD_SPI_CODE_NO_NEED,
    LOAD_SPI_CODE2CACHE,
    LOAD_SPI_REGION_CODE2CACHE,
};

// vm api
/*----------------------------------------------------------------------------*/
/**@brief VM area erasure function
  @param void
  @note VM_ERR VM_ERR vm error code
 */
/*----------------------------------------------------------------------------*/
VM_ERR vm_eraser(void);

/* --------------------------------------------------------------------------*/
/**
 * @brief VM initialization function, all VM operations must be initialized before
 *
 * @param [in] dev_hdl NULL
 * @param [in] vm_addr VM starting address
 * @param [in] vm_len VM total size space
 * @param [in] vm_mode sets the minimum operating unit, currently supports writing by sector and page
 *
 * @return VM_ERR vm error code
 */
/* --------------------------------------------------------------------------*/
VM_ERR vm_init(void *dev_hdl, u32 vm_addr, u32 vm_len, u8 vm_mode);


/* --------------------------------------------------------------------------*/
/**
 * @brief Returns how much of the vm area has been used.
 *
 * @return size (unit: bit)
 */
/* --------------------------------------------------------------------------*/
u32 vm_get_usage(void);
/* --------------------------------------------------------------------------*/
/**
 * @brief Returns how much of the vm area has been used as a percentage. It is recommended to set it before the board_early_init function of the main function.
 *
 * @return percentage (0-99)
 */
/* --------------------------------------------------------------------------*/
u8 vm_get_usage_percent(void);

/* --------------------------------------------------------------------------*/
/**
 * @brief Sets the warning line height of the vm module triggering area consolidation in the form of a percentage. Note: This function should be called before vm_init is initialized, otherwise vm_init will default to the vm_warning_line_num default parameter (80%)
 *
 * @param [in] vm_warning_line_num warning line percentage (0-100)
 */
/* --------------------------------------------------------------------------*/
void vm_set_warning_line(u8 vm_warning_line_num);

/*----------------------------------------------------------------------------*/
/**@brief VM_WARNING_LINE detection function
  @param void: Default area used before detection sheet
  @return FALSE: the warning line is not reached, TRUE: the warning is reached
  @note is used to organize pre-VM detection
 */
/*----------------------------------------------------------------------------*/
bool vm_warning_line_check(void);

/*----------------------------------------------------------------------------*/
/**@brief VM detects whether it reaches the percentage warning line. If it reaches the percentage warning line, it will clean up the VM area. If it does not reach it, it will clear a flash minimum operation unit.
  @param level: 0: Query whether the VM needs to be tidied up, and perform an operation of erasing the unused areas of the vm. 1: Tidy up the entire VM area.
  @return NON
  @note When the cumulative content written by calling vm_write reaches the percentage warning line, the vm cleaning area mechanism will be triggered, and the flash will be operated for a long time, so the system will freeze. Although the vm write operation will erase the minimum flash operation unit once, it is not necessarily guaranteed that the unused area of ​​the vm can be completely erased when the vm's used area size reaches the warning line. Therefore, the external app should call the vm_check_all(0) parameter to query whether the VM needs to be tidied up and perform an erasure operation when the implementation process is not busy.
 */
/*----------------------------------------------------------------------------*/
void vm_check_all(u8 level);    //level : default 0


/* --------------------------------------------------------------------------*/
/**
 * @brief VM does not detect whether the warning line is reached, and immediately clears the used flash space and organizes the VM area
 *
 * @return VM_ERR vm error code
 */
/* --------------------------------------------------------------------------*/
VM_ERR vm_defrag_used(void);

/* --------------------------------------------------------------------------*/
/**
 * @brief VM does not detect whether the warning line is reached, immediately clears all used flash space and organizes the VM area. Note: This function will erase the entire flash area used by vm, which takes a long time. It is recommended to use vm_defrag_used
 *
 * @return VM_ERR vm error code
 */
/* --------------------------------------------------------------------------*/
VM_ERR vm_defrag_all(void);

/*----------------------------------------------------------------------------*/
/**@brief The VM module is reset and the contents of the flash occupied by the vm are erased, which takes a long time.
  @return VM_ERR vm error code
  @note is used to organize pre-VM detection
 */
/*----------------------------------------------------------------------------*/
VM_ERR vm_reset(void);

u8   get_vm_statu(void);
// io api
//s32 vm_read(vm_hdl hdl, void *data_buf, u16 len);
//s32 vm_write(vm_hdl hdl, const void *data_buf, u16 len);

void spi_port_hd(u8 level);

bool sfc_erase_zone(u32 addr, u32 len);

void vm_api_write_mult(u16 start_id, u16 end_id, void *buf, u16 len, u32 delay);
int vm_api_read_mult(u16 start_id, u16 end_id, void *buf, u16 len);


#endif  //_VM_H_

