#ifndef __DEBUG_H__
#define __DEBUG_H__

#define DEBUG_WR_SFR_EN 	do{JL_DEBUG->WR_EN = 0xE7;}while(0)

#define _DSP_BF_CON				JL_DEBUG->DSP_BF_CON
#define _WR_EN					JL_DEBUG->WR_EN
#define _DEBUG_MSG				JL_DEBUG->MSG
#define _DEBUG_MSG_CLR			JL_DEBUG->MSG_CLR
#define _DSP_PC_LIML0			JL_DEBUG->CPU_PC_LIML0
#define _DSP_PC_LIMH0			JL_DEBUG->CPU_PC_LIMH0
#define _DSP_PC_LIML1			JL_DEBUG->CPU_PC_LIML1
#define _DSP_PC_LIMH1			JL_DEBUG->CPU_PC_LIMH1
#define _DSP_EX_LIML			JL_DEBUG->CPU_WR_LIML
#define _DSP_EX_LIMH			JL_DEBUG->CPU_WR_LIMH
#define _PRP_EX_LIML			JL_DEBUG->PRP_WR_LIML
#define _PRP_EX_LIMH			JL_DEBUG->PRP_WR_LIMH
#define _PRP_MMU_MSG			JL_DEBUG->PRP_MMU_MSG
#define _LSB_MMU_MSG_CH			JL_DEBUG->LSB_MMU_MSG_CH
#define _PRP_WR_LIMIT_MSG		JL_DEBUG->PRP_WR_LIMIT_MSG
#define _LSB_WR_LIMIT_CH		JL_DEBUG->LSB_WR_LIMIT_CH
#define _PRP_SRM_INV_MSG		JL_DEBUG->PRP_SRM_INV_MSG
#define _LSB_SRM_INV_CH        JL_DEBUG->LSB_SRM_INV_CH
#define _DSPCON					JL_DSP->CON
#define _EMU_CON				q32DSP(0)->EMU_CON
#define _EMU_MSG				q32DSP(0)->EMU_MSG
#define _EMU_SSP_H              q32DSP(0)->EMU_SSP_H
#define _EMU_SSP_L              q32DSP(0)->EMU_SSP_L
#define _EMU_USP_H              q32DSP(0)->EMU_USP_H
#define _EMU_USP_L              q32DSP(0)->EMU_USP_L
#define _ETM_CON                q32DSP(0)->ETM_CON


void ram_protect_close(void);
void debug_init();
void exception_analyze();

void emu_stack_limit_set(u8 mode, u32 limit_l, u32 limit_h);
/********************************** DUBUG SFR *****************************************/

//Peripheral write (store) exceeds the setting range; mode = 1: inside the frame; mode = 0: outside the frame
void prp_store_rang_limit_set(void *low_addr, void *high_addr, u8 mode);

//CPU write (store) exceeds the setting range; mode = 1: inside the frame; mode = 0: outside the frame
void dsp_store_rang_limit_set(void *low_addr, void *high_addr, u8 mode);

//Hit enable when the internal bus address is wrong. This is the master switch for ex, of, and if exceptions. 1: Enable; 0: Disable
void bus_inv_expt_enable(u8 enable);

//Hit enable when CPU writes bus address error, 1: Enable; 0: Disable
void dsp_ex_inv_enable(u8 enable);

//Hit enable when the operand address is wrong, 1: enable; 0: disable
void dsp_of_inv_enable(u8 enable);

//Hit enable when CPU fetching instruction address error, 1: enabled; 0: disabled
void dsp_if_inv_enable(u8 enable);

//Hit enable when the peripheral read and write bus address is wrong, 1: enabled; 0: closed
void peripheral_bus_inv_enable(u8 enable);


/********************************** EMU *****************************************/
//Non-aligned access exception, cannot be masked, enabled by default
void emu_misalign_enable(u8 enable);

//Illegal command exception, cannot be blocked, enabled by default
void emu_illeg_enable(u8 enable);

//Exception division by 0 is enabled, 1: enabled; 0: disabled
void emu_div0_enable(u8 enable);

//Floating point NaN exception enable, 1: enabled; 0: disabled
void emu_fpu_inv_enable(u8 enable);

//Floating point infinity exception enable, 1: enabled; 0: disabled
void emu_fpu_inf_enable(u8 enable);

//Floating point underflow exception enable, 1: enabled; 0: disabled
void emu_fpu_tiny_enable(u8 enable);

//Floating point overflow exception enable, 1: enabled; 0: disabled
void emu_fpu_huge_enable(u8 enable);

//Floating point inexact exception enable, 1: enabled; 0: disabled
void emu_fpu_ine_enable(u8 enable);

//Trigger related debug sfr and emu exceptions
void debug_sfr_test();


#endif


