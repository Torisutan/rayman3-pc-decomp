#ifndef __SND_SNDREAL_H__
#define __SND_SNDREAL_H__

typedef long SndReal;
#define C_SNDREAL_0 0
#define C_SNDREAL_1 0x10000
#define M_DoubleToRealSnd(d) ((SndReal)((d)*0x10000))
#define M_Fixed1616ToRealSnd(r) (r)
#define M_RealToIntSnd(r) ((r)>>16)

#endif
