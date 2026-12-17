#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "MTH.h"

#define A3X_M_CopyVector3(_p_dst, _p_src) \
    { \
        struct MTH3D_tdstVector_* pSrc = (_p_src); \
        (_p_dst)->xX = pSrc->xX; (_p_dst)->xY = pSrc->xY; (_p_dst)->xZ = pSrc->xZ; \
    }

void fn_v_InitInterpol(void)
{
    fn_v_InitSinTab();
}

struct tdstA3dGENERAL_ForTransitions_* fn_p_stFindFreeMergeA3dGeneral(unsigned short* p_uwIndex)
{
    unsigned int ulTest;
    int i;

    ulTest = 1;
    i = 0;
    while ((ulTest & ulFreePlaceInMergeStack) && (i < 32))
    {
        ulTest <<= 1;
        i++;
    }
    if (i < 32)
    {
        ulFreePlaceInMergeStack |= ulTest;
        *p_uwIndex = (unsigned short)i;
        return &a32_stA3dGENERALTransitionArray[i];
    }
    return NULL;
}

void fn_vReleaseMergeA3dGeneral(unsigned short _uwIndex)
{
    unsigned int ubBitToSet;
    ubBitToSet = 1;
    ubBitToSet <<= _uwIndex;
    ulFreePlaceInMergeStack &= ~ubBitToSet;
}

struct tdstA3dGENERAL_ForTransitions_* fn_p_GetA3dGENERALForTransitions(unsigned short uwIndex)
{
    return &a32_stA3dGENERALTransitionArray[uwIndex];
}
