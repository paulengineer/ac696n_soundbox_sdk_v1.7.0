#ifndef RMS_API_H
#define RMS_API_H

int get_rms_buf(int section, int time, int fs, int switch_1);
void rms_init(void *ptr, int section, int fs, int time, int switch_1, float attackFactor, float releaseFactor, int D_time, float alpha);
int rms(void *ptr, short *in_buf, int len);


typedef struct __spectrum_rms {
    int switch_1;
    float attackFactor;//smoothing factor
    float releaseFactor;
    float alpha;//The most valuable smoothing factor
    int section;
    int fs;
    short *index;//index
    short *cache;//Cache address
    float *DB;//record gain
    int time;//Cache time, unit is ms
    int T_num;//Points within cache time
    int  D_time;//Update time of db
    int counter;//counter
    int *max;//record maximum value
    int T;//cache length
    long long *add;//Sum and Accumulate
    int _T;
    int pool[0];
} spec_rms;

#if 0
rms.a library description:
This library calculates the db value of the filtered signal, including two modes: turning on rms to calculate db and turning off rms to calculate db;

Call instructions:
buf_size = get_rms_buf(section, time, fs, switch_1); //Get buf size:
section:
number of segments (configurable),
time: cache time (unit: milliseconds, integer input),
fs:
sampling frequency,
switch_1: mode switch (1 turns on rms, 0 turns off rms),


work_buf = malloc(buf_size); //Apply for memory


rms_init(work_buf, channel, section, fs, time, switch_1, attackFactor, releaseFactor);
Initialization:
channel: number of channels,
attackFactor, releaseFactor: falling factor and rising factor (range 0 -1, it is recommended that attackFactor take a larger value)
attackFactor 1 releaseFactor 1 cannot be set to 1. If set to 1, it will always be 0.
If the attackFactor is larger, the db value will decrease slowly. If the releaseFactor is larger, the db value will increase slowly.

rms(work_buf, in_buf, out_buf, len);//Run
in_buf input data, 16bit
out_buf output data, 16bit
len data length (the number of points in one section of the filter)
Data output is single channel parallel output
#endif


#endif
