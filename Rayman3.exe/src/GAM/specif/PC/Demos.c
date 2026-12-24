#include "GAM.h"

void DEMO_fn_vPrepareForReadNow(void);
extern int g_iNbFramesToWaitBeforePlaying;
extern char g_szMapNameToLoadWhenDemoFinished[20];

void fn_vDecompressVector(struct MTH3D_tdstVector_ *_p_stVector, signed char *_p_cCompressedVector, struct MTH3D_tdstVector_ *_p_stPreviousVector)
{
    _p_stVector->xX = _p_stPreviousVector->xX + _p_cCompressedVector[0] / 128.0f;
    _p_stVector->xY = _p_stPreviousVector->xY + _p_cCompressedVector[1] / 128.0f;
    _p_stVector->xZ = _p_stPreviousVector->xZ + _p_cCompressedVector[2] / 128.0f;
}

void DEMO_fn_vPrepareForRead(int _iNbFramesToWait)
{
    g_DEMO_KeybTest = 2;
    if (_iNbFramesToWait == 0)
        DEMO_fn_vPrepareForReadNow();
    else
        g_iNbFramesToWaitBeforePlaying = _iNbFramesToWait;
}

void DEMO_fn_vSetMapToLoadWhenDemoFinished(char *_szMapName)
{
    strncpy(g_szMapNameToLoadWhenDemoFinished, _szMapName, 20);
    g_szMapNameToLoadWhenDemoFinished[19] = 0;
}
