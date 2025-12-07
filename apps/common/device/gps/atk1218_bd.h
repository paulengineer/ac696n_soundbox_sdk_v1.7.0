#ifndef _ATK1218_BD_H_
#define _ATK1218_BD_H_

#include "typedef.h"
#include "os/os_api.h"

#define TCFG_GPS_DEV_ENABLE  1
#if defined(TCFG_GPS_DEV_ENABLE) && TCFG_GPS_DEV_ENABLE

#define GPS_SET_BAUD         6     //Set the GPS module baud rate to 0~8 (currently 0, 1, and 5 cannot be initialized)
#define GPS_SET_FREP         5     //Set gps module update rate (1,2,4,5,8,10,20hz)
#define GPS_SET_PPS_WIDTH    100000   //Set gps module pps pulse width 1~100000 (us)

#define _PACKED __attribute__((packed))
//GPS Beidou NMEA-0183 protocol
//satellite information
typedef struct {
    u8 num;		//Satellite number
    u8 eledeg;	//Satellite elevation angle
    u16 azideg;	//satellite azimuth
    u8 sn;		//signal-to-noise ratio
} _PACKED nmea_slmsg_t;
//Utc time information
typedef struct {
    u16 year;	//years
    u8 month;	//month
    u8 date;	//date
    u8 hour; 	//Hour
    u8 min; 	//minute
    u8 sec; 	//seconds
} _PACKED nmea_utc_time_t;
//NMEA 0183 data storage structure after protocol parsing
typedef struct {
    u8 svnum;					//Number of visible gps satellites
    u8 beidou_svnum;					//Number of visible gps satellites
    nmea_slmsg_t slmsg[12];		//Up to 12 gps satellites
    nmea_slmsg_t beidou_slmsg[12];		//Up to 12 Beidou satellites
    nmea_utc_time_t utc;			//Utc time
    u32 latitude;				//The latitude minute is expanded by 100,000 times, which actually needs to be divided by 100,000
    u8 nshemi;					//North latitude/south latitude, n: north latitude; s: south latitude
    u32 longitude;			    //Longitude minutes are expanded by 100,000 times, and actually divided by 100,000
    u8 ewhemi;					//East longitude/West longitude, e: east longitude; w: west longitude
    u8 gpssta;					//Gps status: 0, not positioned; 1, non-differential positioning; 2, differential positioning; 6, estimating.
    u8 posslnum;				//Number of gps satellites used for positioning, 0~12.
    u8 possl[12];				//Satellite number used for positioning
    u8 fixmode;					//Positioning type: 1, no positioning; 2, 2 d positioning; 3, 3 d positioning
    u16 pdop;					//Position accuracy factor 0~500, corresponding to actual value 0~50.0
    u16 hdop;					//Horizontal accuracy factor 0~500, corresponding to actual value 0~50.0
    u16 vdop;					//Vertical accuracy factor 0~500, corresponding to actual value 0~50.0

    int altitude;			 	//Altitude, magnified 10 times, actually divided by 10. Unit: 0.1m
    u32 speed;					//Ground speed, magnified 1000 times, actually divided by 10. Unit: 0.001 km/h
} _PACKED nmea_msg_t;

//SkyTra S1216F8 configuration baud rate structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0004;
    u8 id;             //Id, fixed to 0x05
    u8 com_port;       //Com port, fixed to 0x00, which is co m1
    u8 baud_id;       //Baud rate (0~8,4800,9600,19200,38400,57600,115200,230400,460800,921600)
    u8 attributes;     //Configuration data storage location, 0 is saved to SRAM, 1 is saved to SRAM&FLASH
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_baudrate_t;

//SkyTra S1216F8 configuration output information structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0009;
    u8 id;             //Id, fixed to 0x08
    u8 gga;            //1~255（s）,0:disable
    u8 gsa;            //1~255（s）,0:disable
    u8 gsv;            //1~255（s）,0:disable
    u8 gll;            //1~255（s）,0:disable
    u8 rmc;            //1~255（s）,0:disable
    u8 vtg;            //1~255（s）,0:disable
    u8 zda;            //1~255（s）,0:disable
    u8 attributes;     //Configuration data storage location, 0 is saved to SRAM, 1 is saved to SRAM&FLASH
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_outmsg_t;

//SkyTra S1216F8 configuration position update rate structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0003;
    u8 id;             //Id, fixed to 0x0e
    u8 rate;           //Value range: 1, 2, 4, 5, 8, 10, 20, 25, 40, 50
    u8 attributes;     //Configuration data storage location, 0 is saved to SRAM, 1 is saved to SRAM&FLASH
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_posrate_t;

//SkyTra S1216F8 configures the output pulse (PPS) width structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0007;
    u8 id;             //Id, fixed to 0x65
    u8 sub_id;         //0 x01
    u32 width;        //1~100000(us)
    u8 attributes;     //Configuration data storage location, 0 is saved to SRAM, 1 is saved to SRAM&FLASH
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_pps_width_t;

//SkyTra S1216F8 ACK structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0002;
    u8 id;             //Id, fixed to 0x83
    u8 ack_id;         //ACK ID may further consist of message ID and message sub-ID which will become 3 bytes of ACK message
    u8 cs;             //Check value
    u16 end;            //terminator
} _PACKED skytra_ack_t;

//SkyTra S1216F8 NACK structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0002;
    u8 id;             //Id, fixed to 0x84
    u8 nack_id;         //ACK ID may further consist of message ID and message sub-ID which will become 3 bytes of ACK message
    u8 cs;             //Check value
    u16 end;            //terminator
} _PACKED skytra_nack_t;

//SkyTra S1216F8 restart structure
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x000f;
    u8 id;             //Id, fixed to 0x01
    u8 start_mode;             //0~4.  0:no change 1:hot start 2:warm start 3:cold start 4:test mode
    u16 utc_year;             //Year, needs to be greater than 1980
    u8 utc_month;             //Month, 1~12
    u8 utc_day;             //Sun, 1~31
    u8 utc_hour;             //time, 0~23
    u8 utc_minu;             //Points, 0~59
    u8 utc_sec;             //Seconds, 0~59
    u16 gps_latitude;             //Dimensions: -9000~9000 >0: North Hemisphere; <0: South Hemisphere
    u16 gps_longitude;             //Longitude: -18000~18000 >0: East Hemisphere; <0: West Hemisphere
    u16 gps_altitude;             //Height: 1000~18300
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_restart_t;

//SkyTra S1216F8 configures the NMEA message output interval structure (600us ack)
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x000f;
    u8 id;              //Id, fixed to 0x64
    u8 sub_id;          //Id, fixed to 0x02
    u8 gga_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 gsa_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 gsv_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 gll_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 rmc_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 vtg_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 zda_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 gns_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 gbs_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 grs_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 dtm_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 gst_interval;    //0~255. 0:disable 1~255:Output interval (unit: s)
    u8 attributes;     //Configuration data storage location, 0 is saved to SRAM, 1 is saved to SRAM&FLASH
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_message_interval_t;

//SkyTra S1216F8 Query NMEA message output interval structure (400us ack)
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0002
    u8 id;              //Id, fixed to 0x64
    u8 sub_id;          //Id, fixed to 0x03
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_get_message_interval_t;

//SkyTra S1216F8 configuration message type structure (65ms ack)
typedef struct {
    u16 sos;            //Startup sequence, fixed at 0 x a0 a1
    u16 pl;             //Valid data length 0x0003
    u8 id;              //Id, fixed to 0x09
    u8 type;          //00:no output; 01:NMEA message; 02:binary message
    u8 attributes;     //Configuration data storage location, 0 is saved to SRAM, 1 is saved to SRAM&FLASH
    u8 cs;             //Check value
    u16 end;            //Terminator: 0 x0 d0 a
} _PACKED skytra_message_type_t;






u8 skytra_cfg_message_interval();//Configure nmea message output interval
u8 skytra_cfg_message_type(u8 type);//Configure output message type

void uart_gps_init();
void get_gps_message();

// void uart1_readgps_test();
#endif

#endif
