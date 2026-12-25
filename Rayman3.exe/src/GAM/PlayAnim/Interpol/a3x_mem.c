#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "MTH.h"

#include "PLD.h"

#define A3X_M_CopyVector3(_p_dst, _p_src) \
    { \
        struct MTH3D_tdstVector_* pSrc = (_p_src); \
        (_p_dst)->xX = pSrc->xX; (_p_dst)->xY = pSrc->xY; (_p_dst)->xZ = pSrc->xZ; \
    }

void FUN_004543e0(void)
{
    long i, j;

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 13; j++)
        {
            g_tdstStackInfos[i][j].ulPosAlloc = 0;
            g_tdstStackInfos[i][j].ulStackPos = 0;
            g_tdstStackInfos[i][j].ulMaxPos = 0;
            g_tdstStackInfos[i][j].ulResetPos = 0;
            g_tdstStackInfos[i][j].ulFamilyPos = 0;
        }
    }
}

void fn_vChangeStorageBank(unsigned char ucBank)
{
    g_i_CurrentStorageBank = ucBank;
    gp_stA3dGENERAL = g_ax_pA3dGENERAL[g_i_CurrentStorageBank];
    gp_a3_xVectors = g_ax_pVectors[g_i_CurrentStorageBank];
    gp_a4_xQuaternions = g_ax_pQuaternions[g_i_CurrentStorageBank];
    gp_stHierarchies = g_ax_pHierarchies[g_i_CurrentStorageBank];
    gp_stNTTO = g_ax_pNTTO[g_i_CurrentStorageBank];
    gp_stOnlyFrames = g_ax_pOnlyFrames[g_i_CurrentStorageBank];
    gp_stChannels = g_ax_pChannels[g_i_CurrentStorageBank];
    gp_FramesNumOfNTTO = g_ax_pFramesNumOfNTTO[g_i_CurrentStorageBank];
    gp_FramesKFIndex = g_ax_pFramesKFIndex[g_i_CurrentStorageBank];
    gp_stKeyFrames = g_ax_pKeyFrames[g_i_CurrentStorageBank];
    gp_stEvents = g_ax_pEvents[g_i_CurrentStorageBank];
    gp_stMorphData = g_ax_pMorphData[g_i_CurrentStorageBank];
    gp_stDeformations = g_ax_pDeformations[g_i_CurrentStorageBank];
}

void fn_v_InitInterpol(void)
{
    fn_v_InitSinTab();
}

void FUN_004544e0(long lBank, unsigned short uwType, unsigned long ulNumber)
{
    if (g_tdstStackInfos[lBank][uwType].ulMaxPos == 0)
        g_tdstStackInfos[lBank][uwType].ulMaxPos = ulNumber;
}

void FUN_00454510(void)
{
    unsigned long i;
    unsigned short j;

    for (i = 1; i < 100; i++)
        for (j = 0; j < 13; j++)
            FUN_004544e0(i, j, 0);
    fn_vChangeStorageBank(0);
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

void fn_v_InterpolBetweenKeys(struct tdstKeyFrame_* _p_stKey1, struct tdstKeyFrame_* _p_stKey2, struct tdstChannel_* _p_stChannel, struct stInterpolatedPosition* _p_stResult, unsigned char _bHierarchized, float _xT)
{
    float a4_xQuatS1[4];
    float a4_xQuatS2[4];

    if ((_xT == 0.0f) || (_p_stKey1->uwNumOfQuatOri == _p_stKey2->uwNumOfQuatOri) || ((_p_stKey1->uwMask & 0x2000) == 0x2000))
    {
        if (!(_p_stKey1->uwMask & SEB_xMaskIdQuatOri))
        {
            fn_v_ExpandQuat(_p_stResult->stRot, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
        }
        else
        {
            memcpy(_p_stResult->stRot, a4_xQuater1, sizeof(a4_xQuater1));
        }
    }
    else
    {
        fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
        fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatOri]);
        fn_v_QuatSlerp(_p_stResult->stRot, a4_xQuatS1, a4_xQuatS2, _xT);
    }

    if ((_xT != 0.0f) || !(_p_stKey1->uwMask & SEB_xMaskIdScaleValues) || !(_p_stKey1->uwMask & 0x2000))
    {
        MTH3D_M_vLinearInterpolVector(&_p_stResult->stVecSca, &gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues], &gp_a3_xVectors[_p_stKey2->uwNumOfScaleValues], _xT);
        if ((_xT == 0.0f) || (_p_stKey1->uwMask & SEB_xMaskQuatSca))
        {
            if (_p_stKey1->uwMask & SEB_xMaskIdQuatSca)
            {
                memcpy(_p_stResult->stRotSca, a4_xQuater1, sizeof(a4_xQuater1));
            }
            else
            {
                fn_v_ExpandQuat(_p_stResult->stRotSca, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            }
        }
        else
        {
            fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatSca]);
            fn_v_QuatSlerp(_p_stResult->stRotSca, a4_xQuatS1, a4_xQuatS2, _xT);
        }
    }
    else
    {
        if (!(_p_stKey1->uwMask & SEB_xMaskIdScaleValues))
        {
            fn_v_ExpandQuat(_p_stResult->stRotSca, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            _p_stResult->stVecSca = gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues];
        }
        else
        {
            memcpy(_p_stResult->stRotSca, a4_xQuater1, sizeof(a4_xQuater1));
            _p_stResult->stVecSca = gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues];
        }
    }

    if ((_xT == 0.0f) || (_p_stKey1->uwNumOfPosition == _p_stKey2->uwNumOfPosition) || ((_p_stKey1->uwMask & 0x2000) == 0x2000))
    {
        _p_stResult->stPos = gp_a3_xVectors[_p_stKey1->uwNumOfPosition];
        MTH3D_M_vAddVector(&_p_stResult->stPos, &_p_stResult->stPos, &gp_a3_xVectors[_p_stChannel->uwNumOfLocalPivotPos]);
    }
    else
    {
        MTH3D_M_vLinearInterpolVector(&_p_stResult->stPos, &gp_a3_xVectors[_p_stKey1->uwNumOfPosition], &gp_a3_xVectors[_p_stKey2->uwNumOfPosition], _xT);
        MTH3D_M_vAddVector(&_p_stResult->stPos, &_p_stResult->stPos, &gp_a3_xVectors[_p_stChannel->uwNumOfLocalPivotPos]);
    }
}
