#ifndef DRC_API_H
#define DRC_API_H

#ifdef WIN32

#define AT_DRC(x)
#define AT_DRC_CODE
#define AT_DRC_CONST
#define AT_DRC_SPARSE_CODE
#define AT_DRC_SPARSE_CONST

#else
#define AT_DRC(x)           __attribute((section(#x)))
#define AT_DRC_CODE         AT_DRC(.drc_code)
#define AT_DRC_CONST        AT_DRC(.drc_const)
#define AT_DRC_SPARSE_CODE  AT_DRC(.drc_sparse_code)
#define AT_DRC_SPARSE_CONST AT_DRC(.drc_sparse_const)
#endif


enum {
    DATA_IN_SHORT = 0,    //Input data type. When inputting short, the output cannot be int.
    DATA_IN_INT,
};
enum {
    DATA_OUT_SHORT = 0, //Output data type. When inputting short, the output cannot be int.
    DATA_OUT_INT
};

enum {
    PEAK = 0,	 //Algorithm type
    RMS
};

enum {
    PERPOINT = 0, //mode mode
    TWOPOINT
};

typedef struct _DrcParam {
    /*
        int *attackTime; //Startup time
        int *releaseTime; //release time
        float *threshold; //Threshold {x1, y1, x2, y2} up to 5 groups of ten data
        int *ThresholdNum; //The number of threshold groups
        int *rmsTime; //rms time algorithm is valid for RMS
        float *InputGain; //Input gain (db)
        float *OutputGain; //Output data gain (db)
        unsigned char algorithm;		   //PEAK or RMS
        unsigned char mode;			   //mode
        unsigned char intype;			  //Input data type
        unsigned char outtype;		  //Output data type
    	*/
    int channel;
    int sampleRate;
    int attackTime;       //Start time
    int releaseTime;	   //release time
    float *threshold;	   //Threshold {x1, y1, x2, y2} up to 5 groups of ten data
    int ThresholdNum;	   //Number of threshold groups
    int rmsTime;		   // rms time algorithm is valid for RMS
    float InputGain;	   // Input gain (db)
    float OutputGain;	   // Output data gain (db)
    unsigned char algorithm;		   //  Peak or rms
    unsigned char mode;			   //  model
    unsigned char intype;			  //  input data type
    unsigned char outtype;		  //  Output data type
    int  IndataInc;				  // Enter the step of the next point of the same channel in the input data. For example, the step of left, right, left, and right is 2.
    int  OutdataInc;			  // The step of the next point in the same channel of the output data, for example, left, right, left, right, step is 2
} DrcParam;

//int GetDrcBuf(int algorithm, int *rmsTime, int channel, int sampleRate);
int GetDrcBuf(DrcParam *param); // bufsize and algorithm，rmsTime channel、 sampleRate related
//void DrcInit(void *WorkBuf, DrcParam *param, int channel, int sampleRate);
void DrcInit(void *WorkBuf, DrcParam *param);
void DrcUpdate(void *WorkBuf, DrcParam *param);
int DrcRun(void *WorkBuf, void *indata, void *outdata, int per_channel_npoint);
/* InputGain enters the db number to enlarge or reduce the data (positive numbers amplify, negative numbers reduce) */
// inputgain is matched with 2, which means the overall increase is 2dB.
/* OutputGain is the number of db by which the output data is enlarged or reduced (positive numbers are enlarged, negative numbers are reduced) */
#if 0
int GetDrcBuf(int algorithm, int *rmsTime, int channel, int sampleRate);
Get buf size
Parameter description:
algorithm: algorithm type, PEAK or RMS
rmsTime:
rms time ms, valid when the algorithm type is RMS
channel: number of channels
sampleRate:
Sampling rate

void DrcInit(void *WorkBuf, int *attackTime, int *releaseTime, float *threshold, int *ThresholdNum, int *rmsTime, int channel, int sampleRate, int algorithm, int mode, int intype, int outtype);
initialization
Parameter description:
WorkBuf:
run buf
attackTime:
Start time ms
releaseTime:
Release time ms
threshold:
Signal input and corresponding output [in1, out1, in2, out2 ***arrangement] Up to 5 groups of data, 3 thresholds, 4 segments
ThresholdNum:
Signal input and corresponding output group number
rmsTime:
rms time ms
channel:
channel
sampleRate: sampling rate
algorithm: algorithm type
mode: mode
intype: input data type, DATA_IN_SHORT or DATA_IN_INT
outtype:
Output data type, DATA_OUT_SHOR or DATA_OUT_INT; if the input data type is DATA_IN_SHORT, the output type can only be set to DATA_OUT_SHOR

void DrcUpdate(void *WorkBuf, int *attackTime, int *releaseTime, float *threshold, int *ThresholdNum, int channel, int sampleRate);
Update parameters: When using the rms algorithm, when rmsTime fs changes because buf will change, the update can only be initialized.
Parameter description:
WorkBuf:
run buf
attackTime:
Start time ms
releaseTime:
Release time ms
threshold:
Signal input and corresponding output [in1, out1, in2, out2 ***arrangement] Up to 5 groups of data, 3 thresholds, 4 segments
ThresholdNum:
Signal input and corresponding output group number

int DrcRun(void *WorkBuf, void *indata, void *outdata, int per_channel_npoint);
Run: Input and output data types must correspond to the data types of the initial configuration
WorkBuf:
run buf
indata: input data
outdata: output data
per_channel_npoint: Number of samples per channel
#endif

#endif // !DRC_API_H

