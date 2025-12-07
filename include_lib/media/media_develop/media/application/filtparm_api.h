#ifndef FILTPARM_CAL_api_h__
#define FILTPARM_CAL_api_h__


enum {
    TYPE_LOWPASS = 0x01,
    TYPE_HIGHPASS,
    TYPE_BANDPASS,
    TYPE_NORTCH,
    TYPE_LOWPASS_A,
    TYPE_HIGHPASS_A,
    TYPE_NULL
};





typedef struct __BFILT_FUNC_API_ {
    int (*needbuf)();           //Opened 3 spaces
    int (*open)(void *ptr);
    int (*init)(void *ptr, int freq, int bw, int filt_type, int samplerate, int filtNUM); //Filter center frequency, bandwidth, filter type, filter number
    int (*cal_coef)(void *ptr, int *filtTab, int gain, int filtNUM);   //Pass in the gain and calculate the filter table
    void (*run)(void *ptr, short *data, int len);
} BFILT_FUNC_API;


extern BFILT_FUNC_API   *get_bfiltTAB_func_api();

#endif // reverb_api_h__
