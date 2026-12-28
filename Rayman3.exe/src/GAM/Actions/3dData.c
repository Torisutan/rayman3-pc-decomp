#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "RND.h"
#include "SAI.h"
#include "LDR/Specif/u_memory.h"
#include "SPO.h"

#define M_GameFreeInTempHLM(p_vPointer) HMU_fn_vFree((void **)&p_vPointer, 1)

struct tdst3dData_* fn_h_3dDataRealAlloc(void);
unsigned int fn_ul3dDataSizeOf(void);
void __cdecl fn_v3dDataInitValueSAI(struct tdst3dData_* h_3dData);
void __cdecl fn_v3dDataSavedValueSAI(struct tdst3dData_* h_3dData);
void __cdecl fn_v3dDataFreeInitValueSAI(struct tdst3dData_* h_3dData);
void fn_v3dDataSetFrameRate(struct tdst3dData_* h_3dData, unsigned char ucFrameRate);
void fn_v3dDataSetBrainComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetLightComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
int fn_bTestSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);

float g_fGlobalAccelerationFactorForAnims = 1.0f;

static __inline
unsigned short fn_w3dDataGetSizeOfArrayOfElts3d(struct tdst3dData_* h_3dData)
{
	return(h_3dData->wSizeOfArrayOfElts3d);
}

void fn_v3dDataAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_3dData = fn_h_3dDataRealAlloc();
}

struct tdst3dData_* fn_h_3dDataRealAlloc(void)
{
    struct tdst3dData_* h_3dData;

    h_3dData = (struct tdst3dData_*)HMU_fn_p_vMalloc(fn_ul3dDataSizeOf(), 0);
    MAT_fn_vSetIdentity(&h_3dData->stGLIObjectMatrix);
    h_3dData->ucFlagEndState = 0;
    h_3dData->ucFlagEndOfAnim = 0;
    h_3dData->ucFlagModifState = 0;
    h_3dData->xForcedFrame = 0.0f;
    h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
    h_3dData->wSizeOfArrayOfElts3d = 0;
    h_3dData->hMorphChannelList = NULL;
    h_3dData->h_StateInLastFrame = NULL;
    h_3dData->h_WantedState = NULL;
    h_3dData->h_CurrentState = NULL;
    h_3dData->h_CurrentObjectsTable = NULL;
    h_3dData->h_InitialObjectsTable = NULL;
    h_3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    h_3dData->bSkipCurrentFrame = 0;
    h_3dData->ulTimeDelay = 0;
    h_3dData->xLastFrame = -1.0f;
    h_3dData->bStateJustModified = 0;
    h_3dData->uwNbEngineFrameSinceLastMechEvent = 0xFFFF;
    h_3dData->ucFrameRate = 0;
    h_3dData->lDrawMask = -1;
    h_3dData->lDrawMaskInit = -1;
    h_3dData->xShadowScaleX = 1.0f;
    h_3dData->xShadowScaleY = 1.0f;
    h_3dData->xShadowQuality = 2;
    h_3dData->ucIsShadowClosed = 0;
    h_3dData->stLightDirForDynamicShadow.xX = 0.0f;
    h_3dData->stLightDirForDynamicShadow.xY = 0.0f;
    h_3dData->stLightDirForDynamicShadow.xZ = -1.0f;
    h_3dData->ucShadowRecLevel = 5;
    h_3dData->p_stShadowTexture = NULL;
    h_3dData->p_stShadowVisualMaterial = NULL;
    h_3dData->stSHWDeformationVector.xX = 0.0f;
    h_3dData->stSHWDeformationVector.xY = 0.0f;
    h_3dData->stSHWDeformationVector.xZ = 0.0f;
    h_3dData->xSHWHeight = 0.2f;
    fn_v3dDataSetBrainComputationFrequency(h_3dData, 1);
    h_3dData->cBrainCounter = -1;
    h_3dData->uwBrainMainCounter = (unsigned short)RND_fn_lGetLongRandomValue(0, 1, 17);
    fn_v3dDataSetLightComputationFrequency(h_3dData, 1);
    h_3dData->cLightCounter = -1;
    h_3dData->ucTransparency = 255;
    h_3dData->bDiscreetSpeed = 0;
    h_3dData->xDistNoInterpol = 30.0f;
    h_3dData->xDistNoDEnv = 50.0f;
    h_3dData->xDistNoMorphing = 10.0f;
    LST2_M_DynamicInitAnchor(&h_3dData->hForSubAnimInUseArray);
    h_3dData->NbSkinMaterials = 0;
    h_3dData->d_ucEventActivation = 0;
    return h_3dData;
}

void __cdecl fn_v3dDataFree(struct tdstEngineObject_ *p_stObject)
{
    struct tdstSubAnimInUse_ *hThisSubAnim, *hNextSubAnim;
    long i;

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_v3dDataFreeInitValueSAI(p_stObject->h_3dData);

    PLA_fn_vDesInitAllChildOfCharacter(NULL, p_stObject);
    fn_vFreeMorphList((void *)&(p_stObject->h_3dData->hMorphChannelList));

    LST2_M_DynamicForEachMovingElementOf(&p_stObject->h_3dData->hForSubAnimInUseArray, hThisSubAnim, hNextSubAnim, i)
    {
        LST2_M_DynamicIsolate(hThisSubAnim);
        M_GameFreeInTempHLM(hThisSubAnim);
    }
}

void fn_v3dDataInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    struct tdstObjectsTablesList_* hOTLE;
    struct tdstSubAnimInUse_* hThisSubAnim;
    struct tdstSubAnimInUse_* hNextSubAnim;
    int i;

    fn_vPushAllocModeAccordingToEngineObject(p_stObject);

    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);


    if (eObjectInit == OTI_LoadSavedGame || eObjectInit == OTI_PlayerDead)
    {
        struct HIE_tdstSuperObject_* hFather;
        struct HIE_tdstSuperObject_* hCharacter;


        p_stObject->h_3dData->stGLIObjectMatrix = *fn_p_st3dDataGetMatrixInit(p_stObject->h_3dData);

        hCharacter = fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame);


        if (hCharacter && (hFather = HIE_fn_hGetSuperObjectFather(hCharacter)) != NULL)
        {

            MAT_fn_vCompose(
                fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData),
                hFather->hGlobalMatrix,
                &p_stObject->h_3dData->stGLIObjectMatrix
                );
        }
    }


    {
        struct HIE_tdstSuperObject_* h_SupObject;

        h_SupObject = M_GetSuperObject(p_stObject);
        if (h_SupObject)
        {
            h_SupObject->fTransparenceLevel = MTH_M_xLongToReal(p_stObject->h_3dData->ucTransparency);
        }
    }

    fn_vCorrectAllActivationLists(p_stObject);

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
        break;
    case OTI_MapLoaded:
        fn_v3dDataInitValueSAI(p_stObject->h_3dData);
        fn_v3dDataSavedValueSAI(p_stObject->h_3dData);
        p_stObject->h_3dData->hArrayOfChannels = NULL;
        p_stObject->h_3dData->ulNumberOfChannels = p_stObject->h_3dData->h_Family->ulNumberOfChannels;

    case OTI_LoadSavedGame:
    case OTI_PlayerDead:
    case OTI_ReinitTheMap:
        p_stObject->h_3dData->bAnimMatrixChanged = TRUE;
        fn_vTakeControlOfChannel(p_stObject, (unsigned short) -1, FALSE);
        fn_v3dDataSetStartTime(p_stObject->h_3dData,0);
        p_stObject->h_3dData->ulTimeDelay = 0;
        fn_v3dDataSetTimePreviousFrame(p_stObject->h_3dData,0);

        PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject),p_stObject);
        PLA_fn_vCleanMorphTargets(p_stObject);

        memset(&p_stObject->h_3dData->stFrame3d,0,sizeof(struct tdstFrame3d_));

        p_stObject->h_3dData->p_stCurrentHieCouples = NULL;
        p_stObject->h_3dData->wCurrentHieNbCouples = 0;
        fn_v3dDataSetSizeOfArrayOfElts3d(p_stObject->h_3dData,0);

        p_stObject->h_3dData->lLastComputeFrame = 0;

        p_stObject->h_3dData->bStateJustModified = FALSE;
        fn_v3dDataSetFrameRate(p_stObject->h_3dData,0);

        p_stObject->h_3dData->h_CurrentState = NULL;

        p_stObject->h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
        p_stObject->h_3dData->stFrame3d.p_stAnim = NULL;

        p_stObject->h_3dData->lDrawMask = p_stObject->h_3dData->lDrawMaskInit;
        p_stObject->h_3dData->cBrainCounter = -1;
        p_stObject->h_3dData->bSkipCurrentFrame = FALSE;
        p_stObject->h_3dData->cLightCounter = -1;

    case OTI_AlwaysCreated:
        fn_vInitMorphList(&(p_stObject->h_3dData->hMorphChannelList));

        hOTLE = p_stObject->h_3dData->h_InitialObjectsTable;
        if (hOTLE != NULL && fn_d_hGetInitObjectsTable(hOTLE) != NULL)
            fn_vReInitObjectTable(hOTLE);

        p_stObject->h_3dData->uwBrainMainCounter = (unsigned short)RND_fn_lGetLongRandomValue(0, 1, 17);
        fn_v3dDataSetBrainComputationFrequency(p_stObject->h_3dData,1);
        break;
    }

    if (M_GetSuperObject(p_stObject)!=NULL)
    {
        PLA_fn_vInitNewState(M_GetSuperObject(p_stObject),fn_h3dDataGetInitialState(p_stObject->h_3dData));
        HIE_fn_vSetSuperObjectDrawMask(M_GetSuperObject(p_stObject),p_stObject->h_3dData->lDrawMask);
    }

    LST2_M_DynamicForEachMovingElementOf(&p_stObject->h_3dData->hForSubAnimInUseArray, hThisSubAnim, hNextSubAnim, i)
    {
        LST2_M_DynamicIsolate(hThisSubAnim);
        HMU_fn_vFree((void**)&hThisSubAnim, 1);
    }

    GAM_fn_vPopAllocMode();
    p_stObject->h_3dData->h_CurrentCineActor = NULL;
}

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
        LST2_M_DynamicIsolate(hThisSubAnim);
        HMU_fn_vFree((void**)&hThisSubAnim, 1);
    }
}

unsigned int fn_ul3dDataSizeOf(void)
{
    return(sizeof(struct tdst3dData_));
}

void __cdecl fn_v3dDataInitValueSAI(struct tdst3dData_* h_3dData)
{
    SAI_fn_bInsertArrayInTable((void *)&h_3dData->stGLIObjectMatrix,
                               sizeof(struct MAT_tdstTransformation_), M_3dData_SAIFlags);
}

void __cdecl fn_v3dDataSavedValueSAI(struct tdst3dData_* h_3dData)
{
}

void __cdecl fn_v3dDataFreeInitValueSAI(struct tdst3dData_* h_3dData)
{
    SAI_fn_bRemoveValueFromTable((void *)&h_3dData->stGLIObjectMatrix, M_3dData_SAIFlags);
}

void fn_v3dDataCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc)
{
	void *			pv_tmp1 = _p_stObjectDest->h_3dData->hArrayOfChannels;
	void *			pv_tmp2 = _p_stObjectDest->h_3dData->stFrame3d.p_stArrayOfElts3d;
	void *			pv_tmp3 = _p_stObjectDest->h_3dData->hFirstActiveChannel;
	void *			pv_tmp4 = _p_stObjectDest->h_3dData->hMorphChannelList;
	unsigned short	wSize	= fn_w3dDataGetSizeOfArrayOfElts3d(_p_stObjectDest->h_3dData);



	memcpy(_p_stObjectDest->h_3dData,_p_stObjectSrc->h_3dData,fn_ul3dDataSizeOf());


	_p_stObjectDest->h_3dData->hArrayOfChannels = pv_tmp1;
	_p_stObjectDest->h_3dData->stFrame3d.p_stArrayOfElts3d = pv_tmp2;
	_p_stObjectDest->h_3dData->hFirstActiveChannel = pv_tmp3;
	_p_stObjectDest->h_3dData->hMorphChannelList = pv_tmp4;
	fn_v3dDataSetSizeOfArrayOfElts3d(_p_stObjectDest->h_3dData,wSize);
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

void __cdecl fn_v3dDataFactorFrameRate(struct tdst3dData_* _h3dData, unsigned long _ulFactor100)
{
    unsigned long ulNbFrames;
    unsigned char ucFrameRate =
        (unsigned char)(fn_scGetSpeedInState(fn_h3dDataGetCurrentState(_h3dData)) * _ulFactor100 / 100L);

    if (ucFrameRate > 1)
    {
        ulNbFrames = (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - _h3dData->ulStartTime) * _h3dData->ucFrameRate;
        _h3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - ulNbFrames / ucFrameRate;
        _h3dData->ucFrameRate = ucFrameRate;
    }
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

ACP_tdxBool fn_b3dDataCanComputeBrain(struct HIE_tdstSuperObject_* _hCharacter)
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

void fn_v3dDataUpdateLightCounter(struct HIE_tdstSuperObject_* hSprObj)
{
    struct tdst3dData_* h_3dData;

    if (hSprObj != NULL) {
        h_3dData = M_GetMSHandle(hSprObj, 3dData);
        if (h_3dData != NULL) {
            if (++h_3dData->cLightCounter == h_3dData->ucLightComputationFrequency) {
                h_3dData->cLightCounter = 0;
            }
        }
    }
}

ACP_tdxBool fn_b3dDataCanComputeLight(struct HIE_tdstSuperObject_* hSprObj)
{
    return 1;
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
            LST2_M_DynamicInitElement(hNewSubAnimInUse);
            LST2_M_DynamicAddTail(&h3dData->hForSubAnimInUseArray, hNewSubAnimInUse);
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
                LST2_M_DynamicIsolate(hSubAnimInUse);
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
        LST2_M_DynamicIsolate(hSubAnimInUse);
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
