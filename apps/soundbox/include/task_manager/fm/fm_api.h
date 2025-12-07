#ifndef _FM_SEVER__H_
#define _FM_SEVER__H_


void fm_volume_pp(void);//Play paused
void fm_scan_down();//Semi-automatic closing
void fm_scan_up();//Semi-automatic closing
void fm_scan_all();//Fully automatic radio
void fm_delete_freq();//Delete current frequency point
void fm_prev_station();//Going up and down the stage
void fm_next_station();//Going up and down the stage
void fm_volume_up();//sound adjustment
void fm_volume_down();//sound adjustment
void fm_next_freq();//Upper and lower frequency points
void fm_prev_freq();//Upper and lower frequency points
void fm_scan_stop(void);//Stop searching, it will automatically jump to the last station after stopping.


void fm_api_init();//Resource application, read vm
void fm_api_release();//release







#endif
