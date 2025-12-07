#ifndef COEFF_CALCULATE_API_H
#define COEFF_CALCULATE_API_H


int get_coeff_calculate_buf(int section);
void coeff_calculate_init(void *ptr,  int section, int fs);
void bpf_filts(void *ptr, int *in_buf_fc, int *qf);

typedef struct spectrum {
    int section;
    int fs;
    int *SOSMatrix;
    int pool[0];
} spec;

#if 0
coeff_calculate.a library description:
This library calculates the coefficients of a bandpass filter based on the given parameters;

Calling process:
bufsize = int get_coeff_calculate_buf(section); //Get buf size
section: number of sections (can be configured according to parallel connection needs)

workbuf = malloc(bufsize); //Apply for memory

coeff_calculate_init(workbuf, section, fs); //Initialization
fs:
Sampling frequency

bpf_filts(workbuf, in_buf, qf); //Run
in_buf: input fc data (fixed-point 24bit), matching the number of segments
qf: Input q factor data (fixed-point 24bit), matching the number of segments

Output: Each segment has 5 coefficients (fixed-point 22bit) corresponding to the br23 model, and the coefficients are stored in the cache SOSMatrix;
#endif

#endif

