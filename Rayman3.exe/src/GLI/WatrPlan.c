#include "GLI.h"
#include "SHW.h"

char g_cSinusEffectFlag;

long  a3_lSinEffectFreq[3];

extern int a3_lSinEffectFreqRLI[3];

void GLI_fn_SinusEffect_vSetState(char _cState)
{
    g_cSinusEffectState = _cState;
}

char GLI_fn_SinusEffect_vGetFlag(void)
{
    return g_cSinusEffectFlag;
}

char GLI_fn_SinusEffect_cIsSecondViewportAffected(void)
{
    return g_cSinusEffectFlag & 1;
}

void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq)
{
    a3_lSinEffectFreq[0] = _lXFreq;
    a3_lSinEffectFreq[1] = _lYFreq;
    a3_lSinEffectFreq[2] = _lZFreq;
}

void GLI_fn_SinusEffect_vSetFreqRLI(int _lXFreq, int _lYFreq, int _lZFreq)
{
    a3_lSinEffectFreqRLI[0] = _lXFreq;
    a3_lSinEffectFreqRLI[1] = _lYFreq;
    a3_lSinEffectFreqRLI[2] = _lZFreq;
}

void __cdecl GLI_fn_SinusEffect_vSetAmplitude(struct MTH3D_tdstVector_ *_p_stAmpVector)
{
    MTH3D_M_vCopyVector(&stSinEffectAmp, _p_stAmpVector);
}
