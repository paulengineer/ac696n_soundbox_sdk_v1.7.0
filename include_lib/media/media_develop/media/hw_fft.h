#ifndef HW_FFT_H
#define HW_FFT_H

typedef struct {
    unsigned int fft_config;
    const int *in;
    int *out;
} pi32v2_hw_fft_ctx;

/*********************************************************************
*Make_FFT_Config
*Description: Generate FFTconfig based on configuration
*Arguments: N The amount of operation data (min: 64); log2N The logarithmic value of the amount of operation data
			  same_addr Whether the input and output have the same address, if so, write 1, otherwise write 0
			  is_ifft writes 1 for IFFT operation and 0 for FFT operation.
			  is_real writes 1 for real number operations and 0 for complex number operations.
*Return:FFTN_CON Write to FFT register
*Note(s): None.
*********************************************************************/
unsigned int make_fft_config(int N, int log2N, int same_addr, int is_forward, int is_real);
/*********************************************************************
*_fixfft_wrap
*Description: fft/ifft operation function
*Arguments: ctx fft data structure;
			  in enter address
			  out output address
*Return: void
*Note(s): None.
*********************************************************************/
void _fixfft_wrap(pi32v2_hw_fft_ctx *ctx, const int *in, int *out);


/*********************************************************************
*hw_fft_config
*Description: Generate FFT_config based on configuration
*Arguments: N the amount of operation data;
			  log2N logarithmic value of the operation data amount
			  is_same_addr Whether input and output have the same address, 0: No, 1: Yes
			  is_ifft operation type 0:FFT operation, 1:IFFT operation
			  is_real operation data type 1: real number, 0: complex number
*Return: ConfgPars writes to FFT register
*Note(s): None.
*********************************************************************/
extern unsigned int hw_fft_config(int N, int log2N, int same_addr, int is_ifft, int is_real);

/*********************************************************************
*hw_fft_run
*Description: fft/ifft operation function
*Arguments:fft_config FFT operation configuration register value
			  in input data address
			  out output data address
*Return: void
*Note(s): None.
*********************************************************************/
extern void hw_fft_run(unsigned int cfg, const int *in, int *out);

#endif/*HW_FFT_H*/
