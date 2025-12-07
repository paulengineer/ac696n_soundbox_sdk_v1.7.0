#ifndef _AUDIO_UTILS_H_
#define _AUDIO_UTILS_H_

#include "generic/typedef.h"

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
void digital_phase_inverter_s16(s16 *dat, int len);

#endif/*Audio useful h*/
