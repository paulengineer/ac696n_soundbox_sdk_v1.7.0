
#ifndef __HW_EQ_H
#define __HW_EQ_H

#include "generic/typedef.h"
#include "generic/list.h"
#include "os/os_api.h"
#include "media/eq_func_define.h"


/*eq IIR type*/
typedef enum {
    EQ_IIR_TYPE_HIGH_PASS = 0x00,
    EQ_IIR_TYPE_LOW_PASS,
    EQ_IIR_TYPE_BAND_PASS,
    EQ_IIR_TYPE_HIGH_SHELF,
    EQ_IIR_TYPE_LOW_SHELF,
} EQ_IIR_TYPE;

struct eq_seg_info_hw {
    u16 index;            //Eq segment serial number
    u16 iir_type;         //filter type eq iir type
    int freq;             //center cutoff frequency
    int gain;             //Gain (-12 ~12 db)*(1<<20)
    int q;                //Q value (0.3~30)*(1<<24)
};

struct eq_seg_info {
    u16 index;            //Eq segment serial number
    u16 iir_type;         //filter type eq iir type
    int freq;             //center cutoff frequency
    float gain;           //Gain
    float q;              //Q value
};


struct eq_coeff_info {
    u8 nsection;     //Eq number of segments
    u8 no_coeff;	  //Not a filter coefficient
#ifdef CONFIG_EQ_NO_USE_COEFF_TABLE
    u32 sr;               //Sampling rate
#endif
    int *L_coeff;         //Left channel filter coefficient address
    int *R_coeff;         //Right channel filter coefficient address
    float L_gain;         //Total gain of left channel (20~20db)
    float R_gain;         //Right channel total gain (20~20db)
};

struct hw_eq_ch;

struct hw_eq {
    struct list_head head;            //Linked list head (there will be an add del operation in the middle of the linked list, which is not used to traverse and find the eq that needs to be activated)
    struct list_head head2;           //Linked list head (traverse to find the eq that needs to be activated)
    OS_MUTEX mutex;                   //mutex lock
    volatile struct hw_eq_ch *cur_ch; //The eq channel that currently needs to be processed
};

enum {
    HW_EQ_CMD_CLEAR_MEM = 0xffffff00,
    HW_EQ_CMD_CLEAR_MEM_L,
    HW_EQ_CMD_CLEAR_MEM_R,
};

struct hw_eq_handler {
    int (*eq_probe)(struct hw_eq_ch *);                   //Preprocessing within Eq driver
    int (*eq_output)(struct hw_eq_ch *, s16 *, u16);      //Output processing callback in Eq driver
    int (*eq_post)(struct hw_eq_ch *);                    //Callback after processing in Eq driver
    int (*eq_input)(struct hw_eq_ch *, void **, void **); //Input processing callback in Eq driver
};

struct hw_eq_ch {
    unsigned char out_32bit;          //Whether to output 32-bit width data 0: 16bit 1: 32bit
    unsigned char updata;             //Update parameters and intermediate data
    unsigned char updata_coeff_only;	 //Only update parameters, not intermediate data
    unsigned char no_wait;            //Whether it is asynchronous eq processing 0: synchronous eq 1: asynchronous eq
    unsigned char channels;           //Number of channels (1 or 2)
    unsigned char SHI;                //Eq operation output data left shift number control, record
    unsigned char countL;             //Eq operation output data left shift number to control temporary recording
    unsigned short stage;              //Eq operation start position identifier
    unsigned char nsection;           //Eq number of segments
    unsigned char no_coeff;	         // non-filter coefficients
    volatile unsigned char active;    //eq processing started 1: busy 0: processing completed
    volatile unsigned char need_run;  //When multiple eqs are used at the same time, if the eq has not been started successfully, whether it needs to be re-awakened 1: Required 0: No
#ifdef CONFIG_EQ_NO_USE_COEFF_TABLE
    u32 sr;                          //Sampling rate
#endif
    int *L_coeff;                    //Input to left channel coefficient address
    int *R_coeff;                    //Input to right channel coefficient address
    int L_gain;                      //Input to the total gain of the left channel (20~20)
    int R_gain;                      //Input to the total gain of the right channel (20~20)
    int *eq_LRmem;                   //Eq coefficient address (contains intermediate data of the operation)
    s16 *out_buf;                    //Output buf address
    s16 *in_buf;                     //Enter buf address
    int in_len;                      //Input data length
    void *priv;                      //Save the handle of the eq management layer
    volatile OS_SEM sem;             //Semaphore, used to notify the driver that the current processing is completed
    struct list_head entry;          //The node of the current eq channel
    struct list_head entry2;          //The node of the current eq channel
    struct hw_eq *eq;                //The underlying eq operation handle
    const struct hw_eq_handler *eq_handler;//Related callback function handle of Eq operation
    void *irq_priv;                  //Eq private pointer passed in by management
    void (*irq_callback)(void *priv);//A callback function that requires eq to interrupt execution
};

//Coefficient calculation sub-function
/*
fc: low-pass filter-3dB attenuation frequency point
fs: sampling rate
nSOS: Generate nSOS order IIR
coeff: output coefficient address (the size is ((nSOS & 1) + (nSOS >> 1))*5, the order is placed according to the hardware EQ)
Number of stages:((nSOS & 1) + (nSOS >> 1))*/
/*
 *Multi-level low-pass filter
fc: low-pass filter-3dB attenuation frequency point
fs: sampling rate
nSOS: How many 2nd order IIR are generated?
coeff: Output coefficient address (size is nSOS*5, the order is placed according to the hardware EQ)*/
extern void  butterworth_lp_design(int fc, int fs, int nSOS, int *coeff);

/*
fc: pass filter -3dB attenuation frequency point
fs: sampling rate
nSOS: Generate nSOS order IIR
coeff: output coefficient address (the size is ((nSOS & 1) + (nSOS >> 1))*5, the order is placed according to the hardware EQ)
Number of stages:((nSOS & 1) + (nSOS >> 1))*/
extern void butterworth_hp_design(int fc, int fs, int nSOS, int *coeff);
//
/*----------------------------------------------------------------------------*/
/**@brief low pass filter
   @param fc: center cutoff frequency
   @param fs: sampling rate
   @param quality_factor:q value
   @param coeff: After calculation, the coefficient output address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void design_lp(int fc, int fs, int quality_factor, int *coeff);
/*----------------------------------------------------------------------------*/
/**@brief high pass filter
   @param fc: center cutoff frequency
   @param fs: sampling rate
   @param quality_factor:q value
   @param coeff: After calculation, the coefficient output address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void design_hp(int fc, int fs, int quality_factor, int *coeff);
/*----------------------------------------------------------------------------*/
/**@brief bandpass filter
   @param fc: center cutoff frequency
   @param fs: sampling rate
   @param gain: gain
   @param quality_factor:q value
   @param coeff: After calculation, the coefficient output address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void design_pe(int fc, int fs, int gain, int quality_factor, int *coeff);
/*----------------------------------------------------------------------------*/
/**@brief low frequency shelving filter
   @param fc: center cutoff frequency
   @param fs: sampling rate
   @param gain: gain
   @param quality_factor:q value
   @param coeff: After calculation, the coefficient output address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void design_ls(int fc, int fs, int gain, int quality_factor, int *coeff);
/*----------------------------------------------------------------------------*/
/**@brief high frequency shelving filter
   @param fc: center cutoff frequency
   @param fs: sampling rate
   @param gain: gain
   @param quality_factor:q value
   @param coeff: After calculation, the coefficient output address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void design_hs(int fc, int fs, int gain, int quality_factor, int *coeff);
/*----------------------------------------------------------------------------*/
/**@brief filter coefficient check
   @param coeff: filter coefficient
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern int eq_stable_check(int *coeff);
/*----------------------------------------------------------------------------*/
/**@brief Get the pass-through filter coefficients
   @param coeff: filter coefficient
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
extern void eq_get_AllpassCoeff(void *Coeff);

/*----------------------------------------------------------------------------*/
/**@brief filter calculation management function
   @param *seg: Basic information provided to the filter
   @param sample_rate: sampling rate
   @param *coeff: After calculation, the coefficient output address
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int eq_seg_design(struct eq_seg_info *seg_tmp, int sample_rate, int *coeff);


/*----------------------------------------------------------------------------*/
/**@brief Called in EQ interrupt
   @param *eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_hw_eq_irq_handler(struct hw_eq *eq);

/*----------------------------------------------------------------------------*/
/**@brief EQ initialization
   @param *eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_init(struct hw_eq *eq);

/*----------------------------------------------------------------------------*/
/**@brief Open a channel
   @param *ch: channel handle
   @param *eq: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_ch_open(struct hw_eq_ch *ch, struct hw_eq *eq);
/*----------------------------------------------------------------------------*/
/**@brief Set callback interface
   @param *ch: channel handle
   @param *handler: callback handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_ch_set_handler(struct hw_eq_ch *ch, struct hw_eq_handler *handler);
//
/*----------------------------------------------------------------------------*/
/**@brief Set channel basic information
   @param *ch: channel handle
   @param channels: number of channels
   @param out_32bit: Whether to output 32bit width data 1: Yes 0: 16bit width
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_ch_set_info(struct hw_eq_ch *ch, u8 channels, u8 out_32bit);

/*----------------------------------------------------------------------------*/
/**@brief Set hardware conversion coefficient
   @param *ch: channel handle
   @param *info: coefficient, gain and other information
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_ch_set_coeff(struct hw_eq_ch *ch, struct eq_coeff_info *info);

/*----------------------------------------------------------------------------*/
/**@brief starts a conversion
   @param *ch:eq handle
   @param *input: input data address
   @param *output: output data address
   @param len: input data length
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_ch_start(struct hw_eq_ch *ch, void *input, void *output, int len);

/*----------------------------------------------------------------------------*/
/**@brief Close a channel
   @param *ch:eq handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_ch_close(struct hw_eq_ch *ch);

/*----------------------------------------------------------------------------*/
/**@brief Get whether eq is running
   @param *ch:eq handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_hw_eq_is_running(struct hw_eq *eq);


#endif /*__HW_EQ_H*/

