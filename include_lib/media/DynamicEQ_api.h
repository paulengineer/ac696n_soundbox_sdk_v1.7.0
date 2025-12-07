#ifndef DYNAMICEQ_API_H
#define DYNAMICEQ_API_H

#include "asm/hw_eq.h"
#ifdef WIN32

#define AT_DYNAMICEQ(x)
#define AT_DYNAMICEQ_CODE
#define AT_DYNAMICEQ_CONST
#define AT_DYNAMICEQ_SPARSE_CODE
#define AT_DYNAMICEQ_SPARSE_CONST

#else

#define AT_DYNAMICEQ(x)				__attribute((section(#x)))
#define AT_DYNAMICEQ_CODE			AT_DYNAMICEQ(.dynamic_eq_code)
#define AT_DYNAMICEQ_CONST			AT_DYNAMICEQ(.dynamic_eq_const)
#define AT_DYNAMICEQ_SPARSE_CODE	AT_DYNAMICEQ(.dynamic_eq_sparse_code)
#define AT_DYNAMICEQ_SPARSE_CONST	AT_DYNAMICEQ(.dynamic_eq_sparse_const)

#endif
typedef enum {
    DYNAMIC_EQ_IIR_TYPE_BAND_PASS = EQ_IIR_TYPE_BAND_PASS,
    //DYNAMIC_EQ_IIR_TYPE_HIGH_SHELF,
//	DYNAMIC_EQ_IIR_TYPE_LOW_SHELF
} DYNAMIC_EQ_IIR_TYPE;



/* enum { */
// PEAK = 0,
// RMS
// };

// enum {
// PERPOINT = 0,
// TWOPOINT
// };

enum {
    SHORT = 0,
    INT
};

typedef struct _DynamicEQEffectParam {
    int fc;							//center frequency
    float Q;						// Q value
    float gain;					//Attenuate the maximum gain or enhance the maximum gain. When gain < 0, it is in attenuation mode. When gain > 0, it is in enhancement mode.
    int type;						//Type only supports EQ_IIR_TYPE_BAND_PASS
    int attackTime;			//Start time
    int releaseTime;		//release time
    int rmsTime;				// Valid when rmsTime algorithm is RMS
    float threshold;		// Start threshold: Attenuation mode starts when the value is greater than the threshold; Enhanced mode starts when the value is less than the threshold
    float ratio;				// Ratio Attenuation mode ratio > 1[1,30] Enhancement mode ratio < 1 [0.1,1]
    float noisegate_threshold;  //Noise threshold. If the value is lower than the noise threshold, it will not start.
    float fixGain;					// Fixed gain at center frequency fc
    unsigned char algorithm;	//Algorithm PEAK or RMS

} DynamicEQEffectParam;

typedef struct _DynamicEQParam {
    int nSection;			//Number of stages
    int channel;			//aisle
    int SampleRate;		//Sampling rate
    int detect_mode;	//Detection mode PERPOINT or TWOPOINT corresponds to Precision+ and Precision of the tool
    int DetectdataInc; //Detect the step of the next point in the same channel of the data. For example, left and right is 2
    int IndataInc;		//Step of the next point in the same channel of input data
    int OutdataInc;		// The step of the next point in the same channel of output data
} DynamicEQParam;


int getDynamicEQBuf(DynamicEQEffectParam *effectParam, DynamicEQParam *param); //bufsize is related to nSection rmsTime algorithm channel SampleRate
void DynamicEQInit(void *WorkBuf, DynamicEQEffectParam *effectParam, DynamicEQParam *param);
void DynamicEQUpdate(void *WorkBuf, DynamicEQEffectParam *effectParam, DynamicEQParam *param);
int DynamicEQRun(void *WorkBuf, int *detectdata, int *indata, int *outdata, int per_channel_npoint);

#endif // !DYNAMICEQ_API_H

