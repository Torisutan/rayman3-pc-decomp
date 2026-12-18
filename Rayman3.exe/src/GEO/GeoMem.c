#include "GAM.h"
#include "GEO.h"
#include "MAT.h"

unsigned int fn_uiGetSomeBytes(unsigned int* _puiArray, unsigned int NbInts, unsigned int SomeOtherValue)
{
    unsigned int Seeds[6];
    unsigned int i;
    unsigned int j;

    Seeds[0] = g_uiAnotherRandom;
    Seeds[1] = g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    Seeds[2] = g_stEngineStructure.stEngineTimer.ulTrameNumber;
    Seeds[3] = (unsigned int)(12345.0f * g_stEngineStructure.h_StdCamCaracter->hGlobalMatrix->stTransformMatrix.stCol_3.xY);
    Seeds[4] = (unsigned int)_puiArray;
    Seeds[5] = SomeOtherValue;

    for (i = 0; i < NbInts; i++)
    {
        Seeds[0] = (Seeds[0] * 0x126CDD7 + 0x1E240) | 1;
        for (j = 1; j < 6; j++)
            Seeds[j] = Seeds[j - 1] ^ ((Seeds[j] + (Seeds[j - 1] >> 7)) * 0x127C3D1);
        _puiArray[i] = Seeds[j - 1];
    }

    return _puiArray[i - 1];
}
