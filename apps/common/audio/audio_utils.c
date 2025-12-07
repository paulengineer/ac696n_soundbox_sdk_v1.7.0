/*
 ************************************************************
 *Audio Utils
 *Collection of commonly used modules for digital signal processing
 *
 ************************************************************
 */

#include "audio_utils.h"

/*
*********************************************************************
*Audio Digital Phase Inverter
*Description: Digital inverter, used to invert the phase of digital audio signals
*Arguments: dat data buf address
*len data length (unit:byte)
*Return: None.
*Note(s): None.
*********************************************************************
*/
void digital_phase_inverter_s16(s16 *dat, int len)
{
    for (int i = 0; i < len / 2; i++) {
        dat[i] = (dat[i] == -32768) ? 32767 : -dat[i];
        /* that[is] = -1 -that[i]; */
    }
}
