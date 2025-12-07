#ifndef NOISEGATE_API_H
#define NOISEGATE_API_H

typedef struct _NoiseGateParam {
    int attackTime;
    int releaseTime;
    int threshold;
    int low_th_gain;
    int sampleRate;
    int channel;
    int IndataInc;
    int OutdataInc;
} NoiseGateParam;

typedef struct _NoiseGate_update_Param {
    int attackTime;  //Start time
    int releaseTime; //release time
    int threshold;	  //Threshold mdb, for example -65.5db, for example, the passed value should be -65500
    int low_th_gain;	//Below the threshold gain, amplify 30 bits, for example (int)(0.1 *(1 << 30))
} noisegate_update_param;

int noiseGate_buf();
void noiseGate_init(void *workbuf, NoiseGateParam *param);
void noiseGate_update(void *work_buf, NoiseGateParam *param);
int noiseGate_run(void *work_buf, short *in_buf, short *out_buf, int per_channel_npoint);

#endif // NOISEGATE_API_H

