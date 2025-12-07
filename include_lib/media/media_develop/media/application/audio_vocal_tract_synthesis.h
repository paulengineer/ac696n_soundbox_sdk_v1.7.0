
#ifndef _AUDIO_VOCAL_TRACT_API_H_
#define _AUDIO_VOCAL_TRACT_API_H_

#include "system/includes.h"
#include "media/includes.h"

#define FL_FR (BIT(0)|BIT(1))
#define RL_RR (BIT(2)|BIT(3))

struct audio_vocal_tract {
    struct list_head head;		// Linked list header
    s16 *output;				// output buf
    u16 points;			        // Output the total points of buf
    u16 remain_points;	        // Output remaining points
    u32 process_len;	        // How much is output
    u8  channel_num;	        // Number of channels
    u8  sample_sync;            //Record synchronization module handle
    u32 sample_rate;	        // Current sampling rate
    volatile u8 active;	        // Activity tag. 1 running

    struct audio_stream *stream;		// audio stream
    struct audio_stream_entry entry;	// Audio stream port, the rear stage is connected to the mixer
};

struct audio_vocal_tract_ch {
    u32 start : 1;		        // Start tag. 1 has been started. Mark once on output
    u32 open : 1;		        // Open the tag. 1 is already open. Output is marked as 1 and reset is marked as 0
    u32 pause : 1;		        // Pause mark. 1 pause
    u32 wait_resume : 1;
    u8  start_offset;
    u16 offset;			        // The offset position of the current channel in the output buf
    u32 synthesis_tar;          //Input target channel FL:bit0, FR:bit1, RL:bit2, RR:bit3

    struct list_head list_entry;
    struct audio_vocal_tract *vocal_tract;
    struct audio_stream_entry entry;	// Audio stream entrance. No other audio streams should be connected after the channel. Finally, the mixer will merge it and output it.
};

/*----------------------------------------------------------------------------*/
/**@brief Turn on channel merging
   @param *vocal_tract: handle
   @param len: channel merge buf length
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_vocal_tract_open(struct audio_vocal_tract *vocal_tract, u32 len);

/*----------------------------------------------------------------------------*/
/**@brief Turn off channel merging
   @param *vocal_tract: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_vocal_tract_close(struct audio_vocal_tract *vocal_tract);


/*----------------------------------------------------------------------------*/
/**@brief The number of channels for channel merging
   @param *vocal_tract: handle
   @param channel_num: Number of output channels, supported (four channels)
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_vocal_tract_set_channel_num(struct audio_vocal_tract *vocal_tract, u8 channel_num);

/*----------------------------------------------------------------------------*/
/**@brief channel merge data stream activation
   @param *priv: handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void audio_vocal_tract_stream_resume(void *priv);


/*----------------------------------------------------------------------------*/
/**@brief Channel merge input source channel is turned on
   @param *ch: source channel handle
   @param *vocal_tract: Vocal channel merging handle
   @param synthesis_tar: output target channels FL_FR, RL_RR
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_vocal_tract_synthesis_open(struct audio_vocal_tract_ch *ch, struct audio_vocal_tract *vocal_tract, u32 synthesis_tar);

/*----------------------------------------------------------------------------*/
/**@brief channel merging input source channel is closed
   @param *ch: channel input source handle
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int audio_vocal_tract_synthesis_close(struct audio_vocal_tract_ch *ch);
#endif

