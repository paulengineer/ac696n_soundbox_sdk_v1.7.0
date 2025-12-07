#ifndef _AUDIO_LINK_H_
#define _AUDIO_LINK_H_

//ch_num
#define ALINK_CH0    	0
#define ALINK_CH1    	1
#define ALINK_CH2    	2
#define ALINK_CH3    	3

#define ALNK_BUF_POINTS_NUM 		128

typedef enum {
    ALINK0_PORTA,            //MCLK:PA2  SCLK:PA3  lRCK:PA4  CH0:PA0  CH1:PA1  CH2:PA5  CH3:PA6
    ALINK0_PORTB,            //MCLK:PC2  SCLK:PA5  LRCK:PA6  CH0:PA0  CH1:PA2  CH2:PA3  CH3:PA4
} ALINK_PORT;

//ch_dir
typedef enum {
    ALINK_DIR_TX	= 0u,
    ALINK_DIR_RX		,
} ALINK_DIR;

typedef enum {
    ALINK_LEN_16BIT = 0u,
    ALINK_LEN_24BIT		, //ALINK_FRAME_MODE needs to select: ALINK_FRAME_64SCLK
} ALINK_DATA_WIDTH;

//ch_mode
typedef enum {
    ALINK_MD_NONE	= 0u,
    ALINK_MD_IIS		,
    ALINK_MD_IIS_LALIGN	,
    ALINK_MD_IIS_RALIGN	,
    ALINK_MD_DSP0		,
    ALINK_MD_DSP1		,
} ALINK_MODE;

//ch_mode
typedef enum {
    ALINK_ROLE_MASTER, //Host
    ALINK_ROLE_SLAVE,  //Slave machine
} ALINK_ROLE;

typedef enum {
    ALINK_CLK_FALL_UPDATE_RAISE_SAMPLE, //Data is updated on the falling edge and sampled on the rising edge.
    ALINK_CLK_RAISE_UPDATE_FALL_SAMPLE, //Data is updated on the rising and falling edges, and data is sampled on the rising and falling edges.
} ALINK_CLK_MODE;

typedef enum {
    ALINK_FRAME_32SCLK, 	//32 sclk/frame
    ALINK_FRAME_64SCLK, 	//64 sclk/frame
} ALINK_FRAME_MODE;

typedef enum {
    ALINK_SR_48000 = 48000,
    ALINK_SR_44100 = 44100,
    ALINK_SR_32000 = 32000,
    ALINK_SR_24000 = 24000,
    ALINK_SR_22050 = 22050,
    ALINK_SR_16000 = 16000,
    ALINK_SR_12000 = 12000,
    ALINK_SR_11025 = 11025,
    ALINK_SR_8000  = 8000,
} ALINK_SR;

struct alnk_ch_cfg {
    u8 enable;
    ALINK_DIR dir; 				//Channel transmission data direction: Tx, Rx
    void *buf;					//dma buf address
    void (*isr_cb)(u8 ch, s16 *buf, u32 len);
};

//===================================//
//Things to note when using multiple channels:
//1. The data bit width needs to be consistent
//2.buf lengths are the same
//===================================//
typedef struct _ALINK_PARM {
    u8 port_select;
    struct alnk_ch_cfg ch_cfg[4];		//Channel internal configuration
    ALINK_MODE mode; 					//IIS, left, right, dsp0, dsp1
    ALINK_ROLE role; 			//master/slave
    ALINK_CLK_MODE clk_mode; 			//Update and sample edges
    ALINK_DATA_WIDTH  bitwide;   //Data bit width 16/32bit
    ALINK_FRAME_MODE sclk_per_frame;  	//32/64 sclk/frame
    u16 dma_len; 						//buf length: byte
    ALINK_SR sample_rate;					//Sampling rate
} ALINK_PARM;

int alink_init(ALINK_PARM *parm);  //iis initialization
int	alink_start(ALINK_PORT port);             //iis open
void alink_uninit(ALINK_PORT port); 			//iis exit
void alink_channel_init(ALINK_PORT port, u8 ch_idx, u8 dir, void (*handle)(u8 ch, s16 *buf, u32 len));   //iis open channel
void alink_channel_close(ALINK_PORT port, u8 ch_idx); //iis close channel
int alink_sr_set(ALINK_PORT port, u16 sr); 			//iis set sampling rate

void audio_link_init(ALINK_PORT port);
void audio_link_uninit(ALINK_PORT port);

#endif
