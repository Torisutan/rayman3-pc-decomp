#include "GLI.h"
#include "SHW.h"

#include "MTH.h"

int   a3_lSinEffectFreqRLISaved[3];
long				a3_lSinEffectFreqSaved[3];
MTH_tdxReal			a3_xSinEffectBase[3];
float a3_xSinEffectBaseRLI[3];
float a3_xSinEffectBaseRLISaved[3];
MTH_tdxReal			a3_xSinEffectBaseSaved[3];
char				g_cSinusEffectFlagSaved;
char				g_cSinusEffectStateSaved;
struct MTH3D_tdstVector_	stSinEffectAmpSaved;
struct MTH3D_tdstVector_	stSinEffectVector;
struct MTH3D_tdstVector_	stSinEffectVectorSaved;
long				xSinusEffectDepthStart;
long				xSinusEffectDepthStartSaved;
static float GLI_fSinEffectBase;
float                GLI_PC_g_xFloatToIntMagic = 0.0f;
static unsigned char GLI_PC_s_bCosTableNotInit = 1;
float a64_fSinTable[64];
float g_xSinusSizeMulx = 1.0f;
float g_xSinusSizeMuly = 1.0f;
float g_xSinusSizeMulz = 1.0f;

char g_cSinusEffectFlag;

long  a3_lSinEffectFreq[3];

char g_cSinusEffectState;
struct MTH3D_tdstVector_ stSinEffectAmp;
int a3_lSinEffectFreqRLI[3];

void GLI_fn_SinusEffect_vSetState(char _cState)
{
    g_cSinusEffectState = _cState;
}

char GLI_fn_SinusEffect_vGetState(void)
{
    return g_cSinusEffectState;
}

void GLI_fn_SinusEffect_vSetFlag(char _cFlag)
{
    g_cSinusEffectFlag = _cFlag;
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

void GLI_vSetSinEffetBase(MTH_tdxReal xBase)
{
    GLI_fSinEffectBase = xBase;
}

void GLI_vSaveSinusContext(void)
{
    a3_lSinEffectFreqRLISaved[0] = a3_lSinEffectFreqRLI[0];
    a3_lSinEffectFreqRLISaved[1] = a3_lSinEffectFreqRLI[1];
    a3_lSinEffectFreqRLISaved[2] = a3_lSinEffectFreqRLI[2];
    a3_xSinEffectBaseRLISaved[0] = a3_xSinEffectBaseRLI[0];
    a3_xSinEffectBaseRLISaved[1] = a3_xSinEffectBaseRLI[1];
    a3_xSinEffectBaseRLISaved[2] = a3_xSinEffectBaseRLI[2];
    a3_lSinEffectFreqSaved[0] = a3_lSinEffectFreq[0];
    a3_lSinEffectFreqSaved[1] = a3_lSinEffectFreq[1];
    a3_lSinEffectFreqSaved[2] = a3_lSinEffectFreq[2];
    a3_xSinEffectBaseSaved[0] = a3_xSinEffectBase[0];
    a3_xSinEffectBaseSaved[1] = a3_xSinEffectBase[1];
    a3_xSinEffectBaseSaved[2] = a3_xSinEffectBase[2];
    stSinEffectAmpSaved = stSinEffectAmp;
    stSinEffectVectorSaved = stSinEffectVector;
    xSinusEffectDepthStartSaved = xSinusEffectDepthStart;
    g_cSinusEffectStateSaved = g_cSinusEffectState;
    g_cSinusEffectFlagSaved = g_cSinusEffectFlag;
}

void GLI_vRestoreSinusContext(void)
{
    a3_lSinEffectFreqRLI[0] = a3_lSinEffectFreqRLISaved[0];
    a3_lSinEffectFreqRLI[1] = a3_lSinEffectFreqRLISaved[1];
    a3_lSinEffectFreqRLI[2] = a3_lSinEffectFreqRLISaved[2];
    a3_xSinEffectBaseRLI[0] = a3_xSinEffectBaseRLISaved[0];
    a3_xSinEffectBaseRLI[1] = a3_xSinEffectBaseRLISaved[1];
    a3_xSinEffectBaseRLI[2] = a3_xSinEffectBaseRLISaved[2];
    a3_lSinEffectFreq[0] = a3_lSinEffectFreqSaved[0];
    a3_lSinEffectFreq[1] = a3_lSinEffectFreqSaved[1];
    a3_lSinEffectFreq[2] = a3_lSinEffectFreqSaved[2];
    a3_xSinEffectBase[0] = a3_xSinEffectBaseSaved[0];
    a3_xSinEffectBase[1] = a3_xSinEffectBaseSaved[1];
    a3_xSinEffectBase[2] = a3_xSinEffectBaseSaved[2];
    stSinEffectAmp = stSinEffectAmpSaved;
    stSinEffectVector = stSinEffectVectorSaved;
    xSinusEffectDepthStart = xSinusEffectDepthStartSaved;
    g_cSinusEffectState = g_cSinusEffectStateSaved;
    g_cSinusEffectFlag = g_cSinusEffectFlagSaved;
}

void GLI_fn_vSetSinusPreMultiplier(float X, float Y, float Z)
{
    g_xSinusSizeMulx = X;
    g_xSinusSizeMuly = Y;
    g_xSinusSizeMulz = Z;
}

void GLI_vUpdateEffectData(unsigned long _ulDeltaT)
{
    float xFactor;

    xFactor = 0.0128f * (float)_ulDeltaT;
    a3_xSinEffectBase[0] += a3_lSinEffectFreq[0] * xFactor;
    a3_xSinEffectBase[1] += a3_lSinEffectFreq[1] * xFactor;
    a3_xSinEffectBase[2] += a3_lSinEffectFreq[2] * xFactor;
    a3_xSinEffectBaseRLI[0] += a3_lSinEffectFreqRLI[0] * xFactor;
    a3_xSinEffectBaseRLI[1] += a3_lSinEffectFreqRLI[1] * xFactor;
    a3_xSinEffectBaseRLI[2] += a3_lSinEffectFreqRLI[2] * xFactor;
}

void GLI_vSinusEffetOn3DVertex(struct MTH3D_tdstVector_ *p_stOut, struct MTH3D_tdstVector_ *p_stIn)
{
    MTH_tdxReal xBase;
    MTH_tdxReal xNewX, xNewY, xNewZ;
    MTH_tdxReal xIndex;

    if (GLI_BIG_GLOBALS->lDisplayMenuIsDetected != 0)
        xBase = GLI_fSinEffectBase;
    else
        xBase = GLI_PC_g_xFloatToIntMagic;
    xIndex = a3_xSinEffectBase[0] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xZ * g_xSinusSizeMulz) + xBase;
    xNewX = p_stIn->xX + stSinEffectAmp.xX * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    xIndex = a3_xSinEffectBase[1] + (p_stIn->xZ * g_xSinusSizeMulz + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    xNewY = p_stIn->xY + stSinEffectAmp.xY * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    xIndex = a3_xSinEffectBase[2] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    xNewZ = p_stIn->xZ + stSinEffectAmp.xZ * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    p_stOut->xX = xNewX;
    p_stOut->xY = xNewY;
    p_stOut->xZ = xNewZ;
}

void FUN_0048aaa0(struct MTH3D_tdstVector_ *p_stOut, struct MTH3D_tdstVector_ *p_stIn, struct MTH3D_tdstVector_ *p_stNormal)
{
    MTH_tdxReal xBase;
    MTH_tdxReal xNewX;
    MTH_tdxReal xNewY;
    MTH_tdxReal xNewZ;
    unsigned long ulIndex;
    MTH_tdxReal xSin;

    if (GLI_BIG_GLOBALS->lDisplayMenuIsDetected != 0)
        xBase = GLI_fSinEffectBase;
    else
        xBase = GLI_PC_g_xFloatToIntMagic;
    *(float *)&ulIndex = a3_xSinEffectBase[0] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xZ * g_xSinusSizeMulz) + xBase;
    xSin = a64_fSinTable[ulIndex & 0x3f];
    xNewX = p_stIn->xX + stSinEffectAmp.xX * xSin;
    p_stNormal->xX = -xSin;
    *(float *)&ulIndex = a3_xSinEffectBase[1] + (p_stIn->xZ * g_xSinusSizeMulz + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    xSin = a64_fSinTable[ulIndex & 0x3f];
    xNewY = p_stIn->xY + stSinEffectAmp.xY * xSin;
    p_stNormal->xY = -xSin;
    *(float *)&ulIndex = a3_xSinEffectBase[2] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    xSin = a64_fSinTable[ulIndex & 0x3f];
    xNewZ = p_stIn->xZ + stSinEffectAmp.xZ * xSin;
    p_stNormal->xZ = xSin;
    p_stOut->xX = xNewX;
    p_stOut->xY = xNewY;
    p_stOut->xZ = xNewZ;
    MTH3D_M_vNormalizeVector(p_stNormal, p_stNormal);
}

void FUN_0048abf0(struct MTH3D_tdstVector_ *p_stOut, struct MTH3D_tdstVector_ *p_stIn, float xFactor)
{
    MTH_tdxReal xBase;
    MTH_tdxReal xNewX, xNewY, xNewZ;
    MTH_tdxReal xIndex;

    if (GLI_BIG_GLOBALS->lDisplayMenuIsDetected != 0)
        xBase = GLI_fSinEffectBase;
    else
        xBase = GLI_PC_g_xFloatToIntMagic;
    xIndex = a3_xSinEffectBase[0] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xZ * g_xSinusSizeMulz) + xBase;
    xNewX = p_stIn->xX + stSinEffectAmp.xX * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f] * xFactor;
    xIndex = a3_xSinEffectBase[1] + (p_stIn->xZ * g_xSinusSizeMulz + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    xNewY = p_stIn->xY + stSinEffectAmp.xY * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f] * xFactor;
    xIndex = a3_xSinEffectBase[2] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    xNewZ = p_stIn->xZ + stSinEffectAmp.xZ * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f] * xFactor;
    p_stOut->xX = xNewX;
    p_stOut->xY = xNewY;
    p_stOut->xZ = xNewZ;
}

void __cdecl GLI_vInitWaterplaneModule(void)
{
    long lCounter;

    GLI_PC_g_xFloatToIntMagic = (float)(pow(2.0, 23.0) * 3.0);
    if (GLI_PC_s_bCosTableNotInit)
    {
        for (lCounter = 0; lCounter < 64; lCounter++)
            a64_fSinTable[lCounter] = (float)(2.0 * cos((double)(3.1415927f / 32.0f) * lCounter));
    }
    GLI_PC_s_bCosTableNotInit = 0;
    stSinEffectAmp.xX = 1.0f;
    stSinEffectAmp.xY = 0.0f;
    stSinEffectAmp.xZ = 0.0f;
    g_xSinusSizeMulx = 1.0f;
    g_xSinusSizeMuly = 1.0f;
    g_xSinusSizeMulz = 1.0f;
    a3_lSinEffectFreq[0] = 1;
    a3_lSinEffectFreq[1] = 0;
    a3_lSinEffectFreq[2] = 0;
    a3_xSinEffectBase[0] = 0.0f;
    a3_xSinEffectBase[1] = 0.0f;
    a3_xSinEffectBase[2] = 0.0f;
    a3_lSinEffectFreqRLI[0] = 1;
    a3_lSinEffectFreqRLI[1] = 0;
    a3_lSinEffectFreqRLI[2] = 0;
    a3_xSinEffectBaseRLI[0] = 0.0f;
    a3_xSinEffectBaseRLI[1] = 0.0f;
    a3_xSinEffectBaseRLI[2] = 0.0f;
    xSinusEffectDepthStart = 0x41200000;
    g_cSinusEffectState = 0;
    g_cSinusEffectFlag = 0;
}

void GLI_vSetSinusEffectOnRLIAmp(float xRed, float xGreen, float xBlue)
{
}

void GLI_vSetSinusEffectOnRLIBase(float xRed, float xGreen, float xBlue)
{
}

void GLI_vSetWaterplane(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stNormal, MTH_tdxReal xDistance)
{
}

void GLI_vSetWaterplaneOn(void)
{
}

void GLI_vSetWaterplaneOff(void)
{
}

void GLI_vWaterplaneDisable2DSinus(void)
{
}

void FUN_0048adf0(struct MTH3D_tdstVector_ *p_stIn, struct MTH3D_tdstVector_ *p_stNormal)
{
    MTH_tdxReal xBase;
    MTH_tdxReal xIndex;

    if (GLI_BIG_GLOBALS->lDisplayMenuIsDetected != 0)
        xBase = GLI_fSinEffectBase;
    else
        xBase = GLI_PC_g_xFloatToIntMagic;
    xIndex = a3_xSinEffectBase[0] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xZ * g_xSinusSizeMulz) + xBase;
    p_stNormal->xX = -a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    xIndex = a3_xSinEffectBase[1] + (p_stIn->xZ * g_xSinusSizeMulz + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    p_stNormal->xY = -a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    xIndex = a3_xSinEffectBase[2] + (p_stIn->xY * g_xSinusSizeMuly + p_stIn->xX * g_xSinusSizeMulx) + xBase;
    p_stNormal->xZ = a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    MTH3D_M_vNormalizeVector(p_stNormal, p_stNormal);
}
