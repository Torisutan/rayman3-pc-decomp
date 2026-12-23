#include "GLI.h"

long  a3_lSinEffectFreq[3];
#include "SHW.h"

void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq)
{
    a3_lSinEffectFreq[0] = _lXFreq;
    a3_lSinEffectFreq[1] = _lYFreq;
    a3_lSinEffectFreq[2] = _lZFreq;
}

void __cdecl GLI_fn_SinusEffect_vSetAmplitude(struct MTH3D_tdstVector_ *_p_stAmpVector)
{
    MTH3D_M_vCopyVector(&stSinEffectAmp, _p_stAmpVector);
}
