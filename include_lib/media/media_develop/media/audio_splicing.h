/*
 ****************************************************************
 *File: audio_splicing.h
 *note: l-dual channel 0 left
 *r-dual channel 1 right
 *fl/q0-four channel 0 left
 *fr/q1-Four channel 1 right
 *rl/q2-four channel 2 left
 *rr/q3-four channel 3 right
 *N-data unchanged
 *
 ****************************************************************
 */

#ifndef _AUDIO_SPLICING_H_
#define _AUDIO_SPLICING_H_

#include "generic/typedef.h"

// Mono to dual channel
void pcm_single_to_dual(void *out, void *in, u16 len);
// Mono to quadraphonic
void pcm_single_to_qual(void *out, void *in, u16 len);
// Two-channel to four-channel (l,r,l,r)
void pcm_dual_to_qual(void *out, void *in, u16 len);
// Two-channel merge (l+r,l+r)
void pcm_dual_mix_to_dual(void *out, void *in, u16 len);
// Dual channel to mono (l+r)
void pcm_dual_to_single(void *out, void *in, u16 len);
// Four-channel to mono (q0+q1+q2+q3)
void pcm_qual_to_single(void *out, void *in, u16 len);
// Four-channel to two-channel (q0+q2, q1+q3)
void pcm_qual_to_dual(void *out, void *in, u16 len);
// Two mono channels merged into two channels
void pcm_single_l_r_2_dual(void *out, void *in_l, void *in_r, u16 in_len);
// Four mono channels combined into four channels
void pcm_fl_fr_rl_rr_2_qual(void *out, void *in_fl, void *in_fr, void *in_rl, void *in_rr, u16 in_len);
// Two two-channel channels are combined into four channels (fl, fr, rl, rr)
void pcm_flfr_rlrr_2_qual(void *out, void *in_flfr, void *in_rlrr, u16 in_len);
// Fill the two channels to 01 of the four channels (fl, fr, n, n)
void pcm_fill_flfr_2_qual(void *out, void *in_flfr, u16 in_len);
// Fill the two-channel to four-channel 23 (n,n,rl,rr)
void pcm_fill_rlrr_2_qual(void *out, void *in_rlrr, u16 in_len);
// Input data merged into output
void pcm_mix_buf(s32 *obuf, s16 *ibuf, u16 len);
// Audio data overflow processing
void pcm_mix_buf_limit(s16 *obuf, s32 *ibuf, u16 len);
// Convert binaural data to mono or other binaural
void pcm_dual_to_dual_or_single(u8 ch_type, u8 half_lr, s16 *odata, s16 *idata, int len);

#endif/*_AUDIO_SPLICING_H_*/
