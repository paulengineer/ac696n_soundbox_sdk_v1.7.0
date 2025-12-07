#ifndef _RDA_5807_H_
#define _RDA_5807_H_


#if(TCFG_FM_RDA5807_ENABLE == ENABLE)


u8 rda5807_init(void *priv);
u8 rda5807_set_fre(void *priv, u16 fre);
u8 rda5807_powerdown(void *priv);
u8 rda5807_mute(void *priv, u8 dir);
u8 rda5807_read_id(void *priv);
void rda5807_setch(u8 db);

//external u8 rda5807_dat[12];
//extern u8 read_dat[10];
//extern u8 fm_type;

#define RDA5807_WR_ADDRESS  0x20       ///<RDA5807 write address
#define RDA5807_RD_ADDRESS  0x21       ///<RDA5807 read address

#define RDA5807_RSSI  0x4

#define rda5807_stc() (read_dat[0] & (1 << 6))       ///<End of frequency locking
#define rda5807_true() (read_dat[2] & (1 << 0))      ///<Is there a station
#define rda5807_rssi() ((read_dat[2] >> 1))          ///<Received signal strength


#endif
#endif
