#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "RND.h"
#include "SAI.h"
#include "VID.h"

unsigned char g_ucRNDModuleId = C_ucModuleNotInitialized;
unsigned int RND_BaseSeed;
struct RND_tdstRandom_ RND_g_stRandomStructure;

unsigned int RND_fn_hReserveANewHandleIndex(void)
{
    if (RND_g_stRandomStructure.hLastUsedIndex > 50)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(7, g_ucRNDModuleId, 0, 5, -1, 255, 255, NULL);
    }

    RND_g_stRandomStructure.hLastUsedIndex++;
    return RND_g_stRandomStructure.hLastUsedIndex - 1;
}

void RDN_fn_vSetRandomSeed(unsigned int _lIndexNumber, int _lNewSeed)
{
    if (_lNewSeed < 0)
        _lNewSeed = 0;
    else
        _lNewSeed = _lNewSeed % RND_g_stRandomStructure.ulSizeOfTable;

    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = _lNewSeed;
}

unsigned int RND_fn_ulGetUnsignedLongRandomValue(unsigned int _lIndexNumber, unsigned int _ulMin, unsigned int _ulMax)
{
    unsigned int ulValue = _ulMin + ((_ulMax + 1 - _ulMin) * ((unsigned int*)RND_g_stRandomStructure.p_ulTable)[RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]]) / (RND_g_stRandomStructure.ulMaxValueInTable + 1);

    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]++; RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] += RND_BaseSeed % 255; if (RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] >= RND_g_stRandomStructure.ulSizeOfTable) RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = 0;

    return ulValue;
}

int RND_fn_lGetLongRandomValue(unsigned int _lIndexNumber, int _lMin, int _lMax)
{
{
    int lValue = _lMin + ((_lMax + 1 - _lMin) * (int)((unsigned int*)RND_g_stRandomStructure.p_ulTable)[RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]]) / (RND_g_stRandomStructure.ulMaxValueInTable + 1);

    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]++; RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] += RND_BaseSeed % 255; if (RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] >= RND_g_stRandomStructure.ulSizeOfTable) RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = 0;

    return lValue;
}
}

float RND_fn_xGetRealRandomValue(unsigned int _lIndexNumber, float _xMin, float _xMax)
{
    float xValue = _xMin + RND_g_stRandomStructure.xInverseMaxValueInTable * ((_xMax - _xMin) * (float)((unsigned int*)RND_g_stRandomStructure.p_ulTable)[RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]]);
    RND_g_stRandomStructure.a_ulIndex[_lIndexNumber]++; RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] += RND_BaseSeed % 255; if (RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] >= RND_g_stRandomStructure.ulSizeOfTable) RND_g_stRandomStructure.a_ulIndex[_lIndexNumber] = 0;

    return xValue;
}
