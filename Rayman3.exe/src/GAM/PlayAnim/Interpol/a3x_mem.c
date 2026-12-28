#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "MTH.h"

#include "PLD.h"

int g_i_CurrentStorageBank = 0;
unsigned int ulFreePlaceInMergeStack = 0;
struct tdstA3dGENERAL_ForTransitions_ a32_stA3dGENERALTransitionArray[32];
struct tdstPLA_DeformationLink_* gp_stDeformations;
struct tdstEvent_* gp_stEvents;
struct tdstKeyFrame_* gp_stKeyFrames;
int* gp_FramesKFIndex;
unsigned short* gp_FramesNumOfNTTO;
struct tdstChannel_* gp_stChannels;
struct tdstOnlyFrame_* gp_stOnlyFrames;
struct tdstNTTO_* gp_stNTTO;
struct tdstCouple_* gp_stHierarchies;
short (*gp_a4_xQuaternions)[4];
struct MTH3D_tdstVector_* gp_a3_xVectors;
struct tdstA3dGENERAL_* gp_stA3dGENERAL;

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
