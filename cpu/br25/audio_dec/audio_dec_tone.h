

#ifndef _AUDIO_DEC_TONE_H_
#define _AUDIO_DEC_TONE_H_

#include "asm/includes.h"
#include "media/includes.h"
#include "media/file_decoder.h"
#include "system/includes.h"
#include "media/audio_decoder.h"
#include "application/audio_dec_app.h"
#include "tone_player.h"

// Reason for end of prompt tone decoding
#define TONE_DEC_STOP_NOR				0 // normal playback off
#define TONE_DEC_STOP_BY_OTHER_PLAY		1 // Closed when interrupted by other playback

/*
 *Used to protect file_list playback
 *The principle is to start an empty decoding to occupy res after the current playback ends.
 *Avoid inserting other decoding when playing the next file_list
 */
#define TONE_DEC_PROTECT_LIST_PLAY		1

#define AUDUO_DEC_TONE_HIGH_BASS_ENABLE  0//Prompt pitch and bass processing 0: Disable 1: Enable

/*
 *Prompt file_list decoding structure
 *Play the files defined in the "char **file_list" variable in sequence until file_list[n] is NULL
 *Such as file_list[0]=123.*; file_list[1]=456.*; file_list[2]=NULL;
 *Supports file name decoding and sine wave array parameter decoding (need to implement the get_sine() interface to obtain parameters)
 *Sine wave array playback format example: file_list[n]=DEFAULT_SINE_TONE(SINE_WTONE_NORAML);
 *Supports loop playback. Loop playback requires specifying the start and end of playback (the parameter represents the number of loops).
 *For example: file_list[n]=TONE_REPEAT_BEGIN(-1); file_list[n+1]=456.*; file_list[n+2]=TONE_REPEAT_END();
 *When you need to use an external custom data stream, you can handle it by implementing the *stream_handler interface
 */
struct tone_dec_list_handle {
    struct list_head list_entry;	// linked list
    u8 preemption : 1;		// interrupt
    u8 idx;					// Loop play sequence number
    u8 repeat_begin;		// Loop play starting sequence number
    u8 dec_ok_cnt;			// Normal play count
    u16 loop;				// Number of loops
    int sync_confirm_time;
    char **file_list;		// file name
    const char *evt_owner;				// event accept task
    void (*evt_handler)(void *priv, int flag);	// event callback
    void *evt_priv;						// Event callback private handle
    void (*stream_handler)(void *priv, int event, struct audio_dec_app_hdl *);	// Data flow setting callback
    void *stream_priv;						// Data flow settings callback private handle
#if TONE_DEC_PROTECT_LIST_PLAY
    void *list_protect;
#endif
};

/*
 *Prompt sound decoding structure
 *Multiple tone_dec_list_handle playback can be realized and connected through the linked list in the structure
 *When there is a sine wave array being played during decoding, the *get_sine interface must be implemented
 */
struct tone_dec_handle {
    struct list_head head;	// Linked list header
    struct audio_dec_sine_app_hdl *dec_sin;		// File playback handle
    struct audio_dec_file_app_hdl *dec_file;	// Sine play handle
    struct tone_dec_list_handle *cur_list;		// Current playlist
    struct sin_param *(*get_sine)(u8 id, u8 *num);	// Get sine array by serial number
    OS_MUTEX mutex;		// mutually exclusive
#if AUDUO_DEC_TONE_HIGH_BASS_ENABLE
    struct audio_eq  *high_bass;
    struct audio_drc *hb_drc;//drc after treble and bass
    struct convert_data *hb_convert;
#endif

};

/*----------------------------------------------------------------------------*/
/**@brief Create a prompt playback handle
   @param
   @return prompt handle
   @note
*/
/*----------------------------------------------------------------------------*/
struct tone_dec_handle *tone_dec_create(void);

/*----------------------------------------------------------------------------*/
/**@brief Set the sine array to get the callback
   @param *dec: prompt tone handle
   @param *get_sine: sine array acquisition
   @return
   @note When there is a sine wave array being played during decoding, this interface must be set.
*/
/*----------------------------------------------------------------------------*/
void tone_dec_set_sin_get_hdl(struct tone_dec_handle *dec, struct sin_param * (*get_sine)(u8 id, u8 *num));

/*----------------------------------------------------------------------------*/
/**@brief Create prompt sound playback list handle
   @param *dec: prompt tone handle
   @param **file_list: file name
   @param preemption: break mark
   @param *evt_handler: event callback interface
   @param *evt_priv: event callback private handle
   @param *stream_handler: tone data stream setting callback
   @param *stream_priv: tone data stream setting callback private handle
   @return list handle
   @note
*/
/*----------------------------------------------------------------------------*/
struct tone_dec_list_handle *tone_dec_list_create(struct tone_dec_handle *dec,
        const char **file_list,
        u8 preemption,
        void (*evt_handler)(void *priv, int flag),
        void *evt_priv,
        void (*stream_handler)(void *priv, int event, struct audio_dec_app_hdl *app_dec),
        void *stream_priv);

/*----------------------------------------------------------------------------*/
/**@brief The prompt list starts to play
   @param *dec: prompt tone handle
   @param *dec_list: list handle
   @return true: success
   @return false: success
   @note There is no playback at the moment. It will start playing now. Currently playing, mount it to the back of the linked list and wait for playback.
*/
/*----------------------------------------------------------------------------*/
int tone_dec_list_add_play(struct tone_dec_handle *dec, struct tone_dec_list_handle *dec_list);

/*----------------------------------------------------------------------------*/
/**@brief Prompt tone playback stops
   @param **ppdec: prompt tone handle
   @param push_event: Whether to push messages with normal prompt sound
   @param end_flag: end type
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void tone_dec_stop(struct tone_dec_handle **ppdec,
                   u8 push_event,
                   u8 end_flag);

/*----------------------------------------------------------------------------*/
/**@brief Specifies that the prompt sound playback stops
   @param **ppdec: prompt tone handle
   @param push_event: Whether to push messages with normal prompt sound
   @param end_flag: end type
   @return
   @note If the prompt is playing, stop playing and play the next one. If it is not playing, just delete it from the linked list
*/
/*----------------------------------------------------------------------------*/
void tone_dec_stop_spec_file(struct tone_dec_handle **ppdec,
                             char *file_name,
                             u8 push_event,
                             u8 end_flag);


#endif /*_AUDIO_DEC_TONE_H_*/

