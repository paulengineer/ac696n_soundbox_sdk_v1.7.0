#ifndef effectSUR_api_h__
#define effectSUR_api_h__

/*For single-ear input, channel settings*/
enum {
    EFFECT_CH_L = 0x10,                 //Mono input, left channel output
    EFFECT_CH_R = 0x20,                 //Mono input, right channel output
    EFFECT_CH2_L = 0x30,                  //Two-channel input, output 2 left channels
    EFFECT_CH2_R = 0x40,                  //Two-channel input, output 2 right channels
};

enum {
    EFFECT_3D_TYPE0 = 0x01,
    EFFECT_3D_TYPE1 = 0x02,            //Choose 1 from these 2: If both are set, EFFECT_3D_TYPE1 will be used first.
    EFFECT_3D_LRDRIFT = 0x04,
    EFFECT_3D_ROTATE = 0x08,           //Choose 1 from these 2: If both are set, EFFECT_3D_ROTATE will be used first.
    EFFECT_3D_TYPE2 = 0x10,
    EFFECT_3D_LRDRIFT2 = 0x20,
};


typedef struct __SUR_FUNC_API_ {
    unsigned int (*need_buf)(int flag);
    unsigned int (*open)(unsigned int *ptr, int effectflag, int nch);
    unsigned int (*init)(unsigned int *ptr, int rotatestep, int damping, int feedback, int roomsize);
    unsigned int (*run)(unsigned int *ptr, short *inbuf, int len);             // Len is on point
    unsigned int (*switch_effect)(unsigned int *ptr, int effectflag, int rotatestep, int damping, int feedback, int roomsize);//Newly added interface for switching sound effect parameters
    unsigned int (*switch_nch)(unsigned int *ptr, int nch);//New audio channel modification interface
} SUR_FUNC_API;


extern SUR_FUNC_API *get_sur_func_api();



#if 0
Because the parameter interface of other sound effects is reused, 4 parameters are still used. The corresponding name of the specific parameter of EFFECT_3D_TYPE2 should be: {
    int rotatestep; //Invalid parameter
    int rot60_100ms; //Range 0 to 150
    int wetgain; //Range 0 to 100
    int delay; //Range 0 to 100
}

The default parameters can be FFECT_3D_TYPE2 {2, 90, 70, 100},

// Since some of the originally reserved parameters were not set aside, in order to be able to adjust multiple effects such as frequency response, the parameter list pointer was passed in as one of the parameters on the original basis.
// If rot60_100ms is less than 0 and wetgain=100, then the last parameter is the parameter list, which can support the configuration of more parameters.

The settings are as follows:

flag = EFFECT_3D_TYPE2;
{ {2, -1, 100, surmode_present[MODE_SUR_KTV]},
    {2, -1, 100, surmode_present[MODE_SUR_3DTHE]},
    {2, -1, 100, surmode_present[MODE_SUR_HALL]},
    {2, -1, 100, surmode_present[MODE_SUR_VOICE]},
    {2, -1, 100, surmode_present[MODE_SUR_SUR]}
}


//Examples of parameters:

enum {
    MODE_SUR_KTV = 0,       //ktv mode
    MODE_SUR_3DTHE,         //3D Cinema
    MODE_SUR_HALL,          //Concert Hall
    MODE_SUR_VOICE,         //clear vocals
    MODE_SUR_SUR,            //Panoramic surround
    MODE_SUR_MAX
};

//dry,wet,delay,rot60,Erwet,Erfactor,Ewidth,Ertolate,predelay,width,diffusion,dampinglpf,basslpf,bassB
const static  int  surmode_present[MODE_SUR_MAX][14] = {
    {80, 100, 35, 9000, 80, 80, 80, 80, 20, 100, 70, 6500, 4000, 18},
    {80, 100, 90, 10030, 90, 90, 90, 90, 18, 100, 75, 7000, 1000, 29},
    {80, 100, 100, 13000, 100, 100, 100, 100, 20, 100, 72, 9000, 50, 3},
    {80, 100, 20, 5010, 100, 70, 70, 100, 15, 100, 70, 5500, 3500, 60},
    {80, 100, 100, 10000, 80, 80, 80, 90, 10, 100, 72, 8000, 500, 15},
};


//dry, wet, delay, Erwet, Erfactor, Ewitdh, Ertolate, width, diffusion range from 0 to 100
//rot60 range is 0 to 15000, unit ms
//basslpf: low frequency enhancement frequency, range 0 to 10000
//dampinglpf: high frequency damping frequency, range 0 to 10000
//bassB: low frequency enhancement ratio


Reverb parameter description:
1.dry: dry gain
2.wet:
overall effect sound gain
3.delay: reflection time interval, affecting the overall space size
4.rot60:
The time required to attenuate 60dB, that is, the attenuation speed. If the objects in the space absorb sound strongly or it is relatively open, the attenuation will be faster.
5.Erwet: The gain of early reflection sound. The existence of early reflection sound will make the reverb sound more realistic. However, different gains will affect the sense of distance and spatial structure in listening.
6.Erfactor: A density of early reflected sound. When this value is large, the distance between early reflected sounds is relatively large. The spatial feeling of the structure will also be relatively large. If it is smaller, the reflection will be denser. The sense of space becomes smaller.
7.Ewidth: The sound difference that affects the left and right channels of early reflection sound
8.Ertolate:
Affects the size of diffuse sound feedback
9.predelay: the time interval between dry sound and effect sound. It will also affect the overall sense of space.
10.width: The difference between the left and right channels, the difference between the left and right channels, will produce a three-dimensional effect. (This parameter is invalid on some versions of sdk)
11.diffusion: The degree of divergence affects the degree of deformation of diffusely reflected sound.
12.dampinglpf: high frequency attenuation excessive frequency. A frequency attenuation of the reflected sound, which is a curve that drops diagonally downward, affects the high-frequency components of the reflected sound. The more high-frequency components there are, the brighter the overall sound will be, but there are too many components and the sound will be a bit messy.
13.basslpf: low-frequency enhancement component excessive frequency in reflected sound
14.bassB:
Low frequency enhancement ratio. The low-frequency enhancement here actually suppresses the high frequencies. In order to ensure that the overall frequency response does not exceed 1 and does not cause feedback divergence. So if you increase this value, the reverberation will feel weaker. You can increase the amount of rot60 or Ertolate appropriately
#endif
#endif // reverb_api_h__
