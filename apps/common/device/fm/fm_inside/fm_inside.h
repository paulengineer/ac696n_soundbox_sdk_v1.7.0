#ifndef _FM_INSIDE_H_
#define _FM_INSIDE_H_

#if(TCFG_FM_INSIDE_ENABLE == ENABLE)

#if DAC2IIS_EN
#define FM_DAC_OUT_SAMPLERATE  44100L
#else
#define FM_DAC_OUT_SAMPLERATE  44100L
#endif

/************************************************************
*FM debugging instructions
*Fewer real platforms: More fake platforms: More stacked platforms:
*Decrease FMSCAN_CNR(main) Increase FMSCAN_CNR(main) Decrease: FMSCAN_AGC
*Decrease FMSCAN_P_DIFFER(main) Increase FMSCAN_P_DIFFER(main)
*Increase FMSCAN_N_DIFFER(times) Decrease FMSCAN_N_DIFFER(times)
*
*Note: Do not insert the serial port to test the number of stations to be searched
*************************************************************/

#define FMSCAN_SEEK_CNT_MIN  400 //The minimum number of zero-crossing points is about 400
#define FMSCAN_SEEK_CNT_MAX  600 //The maximum number of zero-crossing points is about 600
#define FMSCAN_960_CNR       34  //Harmonic 96M basic cnr 30~40
#define FMSCAN_1080_CNR      34  //Harmonic 108M basic cnr 30~40
#define FMSCAN_AGC 			 -1  //AGC threshold -55 or so, default maximum gain
#define FMSCAN_ADD_DIFFER 	 -67 //Below this value, the noise differs, about -67

#define FMSCAN_CNR           2   //cnr 1 or more
#define FMSCAN_P_DIFFER		 2   //power difference 1 or more
#define FMSCAN_N_DIFFER   	 8   //noise differs around 8

#define FM_IF                3   //0,1.875; 1,2.143; 2,1.5; 3, medium frequency listening station with low cnr



void fm_inside_init(void *priv);
bool fm_inside_set_fre(void *priv, u16 fre);
bool fm_inside_read_id(void *priv);
void fm_inside_powerdown(void *priv);
void fm_inside_mute(void *priv, u8 flag);

#endif
#endif // Fm inside h

