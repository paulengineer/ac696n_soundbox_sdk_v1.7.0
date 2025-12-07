#ifndef _EQ_CONFIG_H_
#define _EQ_CONFIG_H_

#include "media/audio_eq.h"
#include "media/audio_drc.h"
#include "spinlock.h"
#include "math.h"

/*----------------------------------------------------------------------------*/
/**@brief Use the eq effect mode setting of the default eq coefficient table (set mode, update coefficient)
  @param mode:EQ_MODE_NORMAL, EQ_MODE_ROCK,EQ_MODE_POP,EQ_MODE_CLASSIC,EQ_MODE_JAZZ,EQ_MODE_COUNTRY, EQ_MODE_CUSTOM
  @return
  @note external use
  */
/*----------------------------------------------------------------------------*/

int eq_mode_set(EQ_MODE mode);
/*----------------------------------------------------------------------------*/
/**@brief eq mode switching
  @param
  @return
  @note external use
  */
/*----------------------------------------------------------------------------*/
int eq_mode_sw(void);
/*----------------------------------------------------------------------------*/
/**@brief Get eq effect mode
  @param
  @return
  @note external use
  */
/*----------------------------------------------------------------------------*/
EQ_MODE eq_mode_get_cur(void);
/*----------------------------------------------------------------------------*/
/**@brief Set a certain coefficient of the custom coefficient table
  @param seg->index: Which segment (starting from 0)
  @param seg->iir_type: filter type (EQ_IIR_TYPE_HIGH_PASS, EQ_IIR_TYPE_LOW_PASS, EQ_IIR_TYPE_BAND_PASS, EQ_IIR_TYPE_HIGH_SHELF,EQ_IIR_TYPE_LOW_SHELF)
  @param seg->freq: center cutoff frequency (20~22kHz)
  @param seg->gain: total gain (-18~18)
  @param seg->q: q value (0.3~30)
  @return
  @note external use
  */
/*----------------------------------------------------------------------------*/
int eq_mode_set_custom_seg(struct eq_seg_info *seg);
/*----------------------------------------------------------------------------*/
/**@brief Get the gain and frequency of the custom coefficient table
  @param index:which paragraph
  @param freq: center cutoff frequency
  @param gain: gain
  @return
  @note external use
  */
/*----------------------------------------------------------------------------*/
int eq_mode_set_custom_info(u16 index, int freq, float gain);
/*----------------------------------------------------------------------------*/
/**@brief Get the gain of a section of eq in an eq coefficient table
  @param mode: which mode
  @param index:which paragraph
  @return gain
  @note external use
  */
/*----------------------------------------------------------------------------*/
s8 eq_mode_get_gain(EQ_MODE mode, u16 index);
/*----------------------------------------------------------------------------*/
/**@brief Get the center cutoff frequency of a section of eq in an eq coefficient table
  @param mode:EQ_MODE_NORMAL, EQ_MODE_ROCK,EQ_MODE_POP,EQ_MODE_CLASSIC,EQ_MODE_JAZZ,EQ_MODE_COUNTRY, EQ_MODE_CUSTOM
  @param index:which paragraph
  @return center cutoff frequency
  @note external use
  */
/*----------------------------------------------------------------------------*/
int eq_mode_get_freq(EQ_MODE mode, u16 index);

/*----------------------------------------------------------------------------*/
/**@brief Set the gain of a segment of eq using custom coefficients
  @param index:which paragraph
  @param gain: gain
  @return
  @note external use
  */
/*----------------------------------------------------------------------------*/
int eq_mode_set_custom_param(u16 index, int gain);

/*----------------------------------------------------------------------------*/
/**@brief Set the total gain of the eq coefficient table for playing songs
   @param global_gain: total gain
   @param mode: enumeration type EQ_MODE
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void set_global_gain(EQ_MODE mode, float global_gain);
/*
 *mode: enum type EQ_MODE
 *return returns the number of segments corresponding to the coefficient table
 * */
u8 eq_get_table_nsection(EQ_MODE mode);

#endif
