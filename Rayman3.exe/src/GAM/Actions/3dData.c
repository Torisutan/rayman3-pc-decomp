#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "RND.h"
#include "SAI.h"
#include "LDR/Specif/u_memory.h"

void fn_v3dDataDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    struct tdstSubAnimInUse_* hNextSubAnim;
    struct tdstSubAnimInUse_* hThisSubAnim;

    if (p_stObject == NULL)
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (p_stObject->h_3dData == NULL)
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
    switch (eObjectInit)
    {
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
        PLA_fn_vDesInitAllChildOfCharacter(fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame), p_stObject);
        fn_vFreeMorphList(&p_stObject->h_3dData->hMorphChannelList);
        break;
    case OTI_PlayerDead:
        break;
    }
    for (hThisSubAnim = p_stObject->h_3dData->hForSubAnimInUseArray.hFirstElementDyn,
         hNextSubAnim = hThisSubAnim ? hThisSubAnim->hNextBrotherDyn : NULL;
         hThisSubAnim;
         hThisSubAnim = hNextSubAnim, hNextSubAnim = hThisSubAnim ? hThisSubAnim->hNextBrotherDyn : NULL)
    {
        if (hThisSubAnim->hNextBrotherDyn)
            hThisSubAnim->hNextBrotherDyn->hPrevBrotherDyn = hThisSubAnim->hPrevBrotherDyn;
        if (hThisSubAnim->hPrevBrotherDyn)
            hThisSubAnim->hPrevBrotherDyn->hNextBrotherDyn = hThisSubAnim->hNextBrotherDyn;
        if (hThisSubAnim->hFatherDyn)
        {
            hThisSubAnim->hFatherDyn->lNumberOfElementsDyn--;
            if (hThisSubAnim->hFatherDyn->hFirstElementDyn == hThisSubAnim)
                hThisSubAnim->hFatherDyn->hFirstElementDyn = hThisSubAnim->hNextBrotherDyn;
            if (hThisSubAnim->hFatherDyn->hLastElementDyn == hThisSubAnim)
                hThisSubAnim->hFatherDyn->hLastElementDyn = hThisSubAnim->hPrevBrotherDyn;
        }
        hThisSubAnim->hNextBrotherDyn = NULL;
        hThisSubAnim->hPrevBrotherDyn = NULL;
        hThisSubAnim->hFatherDyn = NULL;
        HMU_fn_vFree((void**)&hThisSubAnim, 1);
    }
}

unsigned int fn_ul3dDataSizeOf(void)
{
    return(sizeof(struct tdst3dData_));
}

void fn_v3dDataSetFrameRate(struct tdst3dData_* h_3dData, unsigned char ucFrameRate)
{
    unsigned char ucFrameRate2;
    ucFrameRate2 = ucFrameRate * g_fGlobalAccelerationFactorForAnims;
    if (ucFrameRate > 1) {
        h_3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount -
            (h_3dData->ucFrameRate * (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_3dData->ulStartTime)) / ucFrameRate2;
    }
    h_3dData->ucFrameRate = ucFrameRate2;
}

void fn_v3dDataSetGlobalAccelerationFactor(float fFactor)
{
    if (fFactor < 1.0f / 10.0f)
        fFactor = 1.0f / 10.0f;
    g_fGlobalAccelerationFactorForAnims = fFactor;
}

void fn_v3dDataSetBrainComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency)
{
    h_3dData->ucBrainComputationFrequency = _ucFrequency;
    if (h_3dData->cBrainCounter >= h_3dData->ucBrainComputationFrequency)
        h_3dData->cBrainCounter = 0;
}

void fn_v3dDataUpdateBrainCounter(struct HIE_tdstSuperObject_* _hCharacter)
{
    struct tdst3dData_* h_3dData;

    if (_hCharacter)
    {
        h_3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
        if (h_3dData)
        {
            h_3dData->cBrainCounter++;
            if (h_3dData->cBrainCounter >= h_3dData->ucBrainComputationFrequency)
                h_3dData->cBrainCounter = 0;
        }
    }
}

unsigned char fn_b3dDataCanComputeBrain(struct HIE_tdstSuperObject_* _hCharacter)
{
    if (_hCharacter && _hCharacter->hLinkedObject.p_stCharacter->h_3dData)

        return (unsigned char)(_hCharacter->hLinkedObject.p_stCharacter->h_3dData->cBrainCounter == 0);

    return 1;
}

void fn_v3dDataSetLightComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency)
{
    h_3dData->ucLightComputationFrequency = _ucFrequency;
    if (h_3dData->cLightCounter >= h_3dData->ucLightComputationFrequency)
        h_3dData->cLightCounter = 0;
}

int fn_b3dDataGetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, struct MAT_tdstTransformation_* _p_stPosition)
{
    unsigned char ucMask;
    ucMask = 1 << _ucFlagIndex;
    if (_p_stPosition != NULL)
    {
        *_p_stPosition = h_3dData->stLastEventGlobalPosition;
    }
    return h_3dData->ucUserEventFlags & ucMask;
}

void fn_v3dDataSetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, int _bSet, struct MAT_tdstTransformation_* _p_stPosition)
{
    unsigned char ucMask;

    ucMask = 1 << _ucFlagIndex;
    if (_bSet)
        h_3dData->ucUserEventFlags |= ucMask;
    else
        h_3dData->ucUserEventFlags &= ~ucMask;
    if (_p_stPosition)
        h_3dData->stLastEventGlobalPosition = *_p_stPosition;
}

void fn_vAllocArrayOfElts3d(struct tdst3dData_* h_3dData, unsigned short _wNumberOfElts3d)
{
    if (_wNumberOfElts3d > h_3dData->wSizeOfArrayOfElts3d) {
        if (h_3dData->stFrame3d.p_stArrayOfElts3d != NULL) {
            HMU_fn_vFree((void**)&h_3dData->stFrame3d.p_stArrayOfElts3d, 1);
        }
        h_3dData->stFrame3d.p_stArrayOfElts3d = (struct tdstElement3d_*)HMU_fn_p_vMalloc(_wNumberOfElts3d * sizeof(struct tdstElement3d_), 1);
        h_3dData->wSizeOfArrayOfElts3d = _wNumberOfElts3d;
    }
}

void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData)
{
    struct tdstElement3d_* p_stElts3d;

    p_stElts3d = h_3dData->stFrame3d.p_stArrayOfElts3d;
    if (p_stElts3d)
    {
        HMU_fn_vFree((void**)&p_stElts3d, 1);
    }
    h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
    h_3dData->wSizeOfArrayOfElts3d = 0;
}

int fn_bTestSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim)
{
    struct tdst3dData_* h3dData;
    struct tdstSubAnim_* hSubAnimInFamily;
    struct tdstSubAnimInUse_* param0;
    int i;

    h3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
    for (i = 0, hSubAnimInFamily = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);
    for (param0 = h3dData->hForSubAnimInUseArray.hFirstElementDyn; param0; param0 = param0->hNextBrotherDyn)
    {
        if (param0->p_stTheSubAnim == hSubAnimInFamily)
            return 1;
    }
    return 0;
}

void fn_vRemoveAllSubAnimations(struct HIE_tdstSuperObject_* _hCharacter)
{
    struct tdstSubAnimInUse_* hNextSubAnimInUse;
    struct tdstSubAnimInUse_* hSubAnimInUse;

    for (hSubAnimInUse = _hCharacter->hLinkedObject.p_stCharacter->h_3dData->hForSubAnimInUseArray.hFirstElementDyn,
         hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL;
         hSubAnimInUse;
         hSubAnimInUse = hNextSubAnimInUse, hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL)
    {
        if (hSubAnimInUse->hNextBrotherDyn)
            hSubAnimInUse->hNextBrotherDyn->hPrevBrotherDyn = hSubAnimInUse->hPrevBrotherDyn;
        if (hSubAnimInUse->hPrevBrotherDyn)
            hSubAnimInUse->hPrevBrotherDyn->hNextBrotherDyn = hSubAnimInUse->hNextBrotherDyn;
        if (hSubAnimInUse->hFatherDyn)
        {
            hSubAnimInUse->hFatherDyn->lNumberOfElementsDyn--;
            if (hSubAnimInUse->hFatherDyn->hFirstElementDyn == hSubAnimInUse)
                hSubAnimInUse->hFatherDyn->hFirstElementDyn = hSubAnimInUse->hNextBrotherDyn;
            if (hSubAnimInUse->hFatherDyn->hLastElementDyn == hSubAnimInUse)
                hSubAnimInUse->hFatherDyn->hLastElementDyn = hSubAnimInUse->hPrevBrotherDyn;
        }
        hSubAnimInUse->hNextBrotherDyn = NULL;
        hSubAnimInUse->hPrevBrotherDyn = NULL;
        hSubAnimInUse->hFatherDyn = NULL;
        fn_vDesInitAllSubEvents(_hCharacter, hSubAnimInUse);
        HMU_fn_vFree((void**)&hSubAnimInUse, 1);
    }
}

void fn_vStopSubAnimationAtEnd(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim)
{
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnim_* param0;
    struct tdst3dData_* h3dData;
    int i;

    h3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
    for (i = 0, param0 = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, param0 = param0->hNextBrotherSLk);
    for (hSubAnimInUse = h3dData->hForSubAnimInUseArray.hFirstElementDyn; hSubAnimInUse; hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn)
    {
        if (hSubAnimInUse->p_stTheSubAnim == param0)
        {
            hSubAnimInUse->ulLoop = 1;
            break;
        }
    }
}

int fn_bSubAnimRunning(struct HIE_tdstSuperObject_* _hCharacter)
{
    return _hCharacter->hLinkedObject.p_stCharacter->h_3dData->hForSubAnimInUseArray.lNumberOfElementsDyn > 0;
}

void fn_vAddSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned char bStop, unsigned int ulLoop, unsigned char bMerge, float xFrame)
{
    struct tdst3dData_* h3dData;
    struct tdstSubAnimInUse_* hNewSubAnimInUse;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnim_* hSubAnimInFamily;
    int i;

    h3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
    fn_vPushAllocModeAccordingToObject(_hCharacter);
    if (fn_bTestSubAnim(_hCharacter, ulNumberOfSubAnim) == 1)
    {
        for (i = 0, hSubAnimInFamily = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);
        for (hSubAnimInUse = h3dData->hForSubAnimInUseArray.hFirstElementDyn; hSubAnimInUse; hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn)
        {
            if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
            {
                if (xFrame > (float)(unsigned int)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames)
                    xFrame = (float)(hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames - 1);
                if (xFrame < 0.0f)
                    xFrame = 0.0f;
                hSubAnimInUse->xFrameNumber = xFrame;
                hSubAnimInUse->bStop = bStop;
                hSubAnimInUse->ulLoop = ulLoop;
                hSubAnimInUse->ulStartFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
                fn_vInitAllSubEvents(_hCharacter, hSubAnimInUse);
                break;
            }
        }
    }
    else
    {
        for (i = 0, hSubAnimInFamily = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);
        if (hSubAnimInFamily)
        {
            hNewSubAnimInUse = (struct tdstSubAnimInUse_*)HMU_fn_p_vMalloc(sizeof(struct tdstSubAnimInUse_), 1);
            hNewSubAnimInUse->p_stTheSubAnim = hSubAnimInFamily;
            hNewSubAnimInUse->ulCustombit = 0;
            if (xFrame > (float)(unsigned int)hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames)
                xFrame = (float)(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames - 1);
            if (xFrame < 0.0f)
                xFrame = 0.0f;
            hNewSubAnimInUse->xFrameNumber = xFrame;
            hNewSubAnimInUse->bStop = bStop;
            hNewSubAnimInUse->ulLoop = ulLoop;
            hNewSubAnimInUse->bMerge = bMerge;
            hNewSubAnimInUse->ulStartFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            fn_vInitAllSubEvents(_hCharacter, hNewSubAnimInUse);
            hNewSubAnimInUse->hNextBrotherDyn = NULL;
            hNewSubAnimInUse->hPrevBrotherDyn = NULL;
            hNewSubAnimInUse->hFatherDyn = NULL;
            if (hNewSubAnimInUse->hNextBrotherDyn)
                hNewSubAnimInUse->hNextBrotherDyn->hPrevBrotherDyn = hNewSubAnimInUse->hPrevBrotherDyn;
            if (hNewSubAnimInUse->hPrevBrotherDyn)
                hNewSubAnimInUse->hPrevBrotherDyn->hNextBrotherDyn = hNewSubAnimInUse->hNextBrotherDyn;
            if (hNewSubAnimInUse->hFatherDyn)
            {
                hNewSubAnimInUse->hFatherDyn->lNumberOfElementsDyn--;
                if (hNewSubAnimInUse->hFatherDyn->hFirstElementDyn == hNewSubAnimInUse)
                    hNewSubAnimInUse->hFatherDyn->hFirstElementDyn = hNewSubAnimInUse->hNextBrotherDyn;
                if (hNewSubAnimInUse->hFatherDyn->hLastElementDyn == hNewSubAnimInUse)
                    hNewSubAnimInUse->hFatherDyn->hLastElementDyn = hNewSubAnimInUse->hPrevBrotherDyn;
            }
            hNewSubAnimInUse->hNextBrotherDyn = NULL;
            hNewSubAnimInUse->hPrevBrotherDyn = NULL;
            hNewSubAnimInUse->hFatherDyn = NULL;
            hNewSubAnimInUse->hNextBrotherDyn = NULL;
            hNewSubAnimInUse->hPrevBrotherDyn = h3dData->hForSubAnimInUseArray.hLastElementDyn;
            hNewSubAnimInUse->hFatherDyn = &h3dData->hForSubAnimInUseArray;
            if (h3dData->hForSubAnimInUseArray.hFirstElementDyn == NULL)
                h3dData->hForSubAnimInUseArray.hFirstElementDyn = hNewSubAnimInUse;
            else
                h3dData->hForSubAnimInUseArray.hLastElementDyn->hNextBrotherDyn = hNewSubAnimInUse;
            h3dData->hForSubAnimInUseArray.hLastElementDyn = hNewSubAnimInUse;
            h3dData->hForSubAnimInUseArray.lNumberOfElementsDyn++;
        }
    }
    GAM_fn_vPopAllocMode();
}

void fn_vRemoveSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim)
{
    struct tdstSubAnimInUse_* hNextSubAnimInUse;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnim_* hSubAnimInFamily;
    struct tdst3dData_* h3dData;
    int i;

    h3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
    if (ulNumberOfSubAnim < (unsigned int)h3dData->h_Family->hForSubAnimArray.lNumberOfElementsSLk)
    {
        fn_vPushAllocModeAccordingToObject(_hCharacter);
        for (i = 0, hSubAnimInFamily = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);
        for (hSubAnimInUse = h3dData->hForSubAnimInUseArray.hFirstElementDyn,
             hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL;
             hSubAnimInUse;
             hSubAnimInUse = hNextSubAnimInUse, hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL)
        {
            if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
            {
                if (hSubAnimInUse->hNextBrotherDyn)
                    hSubAnimInUse->hNextBrotherDyn->hPrevBrotherDyn = hSubAnimInUse->hPrevBrotherDyn;
                if (hSubAnimInUse->hPrevBrotherDyn)
                    hSubAnimInUse->hPrevBrotherDyn->hNextBrotherDyn = hSubAnimInUse->hNextBrotherDyn;
                if (hSubAnimInUse->hFatherDyn)
                {
                    hSubAnimInUse->hFatherDyn->lNumberOfElementsDyn--;
                    if (hSubAnimInUse->hFatherDyn->hFirstElementDyn == hSubAnimInUse)
                        hSubAnimInUse->hFatherDyn->hFirstElementDyn = hSubAnimInUse->hNextBrotherDyn;
                    if (hSubAnimInUse->hFatherDyn->hLastElementDyn == hSubAnimInUse)
                        hSubAnimInUse->hFatherDyn->hLastElementDyn = hSubAnimInUse->hPrevBrotherDyn;
                }
                hSubAnimInUse->hNextBrotherDyn = NULL;
                hSubAnimInUse->hPrevBrotherDyn = NULL;
                hSubAnimInUse->hFatherDyn = NULL;
                fn_vDesInitAllSubEvents(_hCharacter, hSubAnimInUse);
                HMU_fn_vFree((void**)&hSubAnimInUse, 1);
                break;
            }
        }
        GAM_fn_vPopAllocMode();
    }
}

void fn_vSetCustombitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned int ulBitNumber, int bValue)
{
    struct tdstSubAnim_* hSubAnimInFamily;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnimInUse_* hNextSubAnimInUse;
    struct tdst3dData_* h3dData;
    int i;

    h3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;

    for (i = 0, hSubAnimInFamily = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);

    hSubAnimInUse = h3dData->hForSubAnimInUseArray.hFirstElementDyn;
    hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL;
    while (hSubAnimInUse != NULL)
    {
        if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
        {
            if (!bValue)
                hSubAnimInUse->ulCustombit &= ~(1U << ulBitNumber);
            else
                hSubAnimInUse->ulCustombit |= 1U << ulBitNumber;
        }
        hSubAnimInUse = hNextSubAnimInUse;
        hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL;
    }
}

int fn_bTestCustomBitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned int ulBitNumber)
{
    struct tdstSubAnim_* hSubAnimInFamily;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnimInUse_* hNextSubAnimInUse;
    struct tdst3dData_* h3dData;
    int i;

    h3dData = _hCharacter->hLinkedObject.p_stCharacter->h_3dData;
    for (i = 0, hSubAnimInFamily = h3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);

    hSubAnimInUse = h3dData->hForSubAnimInUseArray.hFirstElementDyn;
    hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL;
    while (hSubAnimInUse != NULL)
    {
        if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
            return (hSubAnimInUse->ulCustombit & (1U << ulBitNumber)) != 0;
        hSubAnimInUse = hNextSubAnimInUse;
        hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL;
    }
    return 0;
}

int fn_bTestSubAnimNearEnd(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim)
{
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnim_* hSubAnimInFamily;
    int i;

    for (i = 0, hSubAnimInFamily = _hCharacter->hLinkedObject.p_stCharacter->h_3dData->h_Family->hForSubAnimArray.hFirstElementSLk; i < ulNumberOfSubAnim; i++, hSubAnimInFamily = hSubAnimInFamily->hNextBrotherSLk);
    for (hSubAnimInUse = _hCharacter->hLinkedObject.p_stCharacter->h_3dData->hForSubAnimInUseArray.hFirstElementDyn; hSubAnimInUse; hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn)
    {
        if (hSubAnimInUse->p_stTheSubAnim == hSubAnimInFamily)
        {
            if (((float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount + g_stEngineStructure.stEngineTimer.ulDeltaTimerCount - hSubAnimInUse->ulStartFrame) / 1000.0f)
                * ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims)
                > (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames)
                return 1;
            return 0;
        }
    }
    return 0;
}
