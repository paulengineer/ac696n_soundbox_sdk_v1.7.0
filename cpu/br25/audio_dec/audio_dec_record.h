#ifndef _AUDIO_DEC_RECORD_H_
#define _AUDIO_DEC_RECORD_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "media/audio_decoder.h"

// Recording file playback
int record_file_play(void);
// Play recording files at specified path
int record_file_play_by_path(char *path);
// Close recording file playback
void record_file_close(void);
// Get total recording playback events
int record_file_get_total_time(void);
// Get the current time of recording playback
int record_file_dec_get_cur_time(void);

#endif /*_AUDIO_DEC_RECORD_H_*/

