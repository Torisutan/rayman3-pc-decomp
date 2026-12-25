#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "LST.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "HMU.h"
#include "PLD.h"
#include "SPO.h"

void CINE_CheckEndCineActor(struct CINE_tdstCineActor_* hCineActor);
void FUN_0045eb40(struct tdstIntelligence_* p_stIntelligence, struct tdstComport_* p_stComport);
void CINE_SendRequestsEndSounds(struct CINE_tdstCineActor_* hElement);

static __inline struct HIE_tdstSuperObject_* CINE_GetChannelSupObject(struct tdst3dData_* h3d, unsigned short usChannel)
{
    if (h3d->hArrayOfChannels != NULL)
    {
        return h3d->hArrayOfChannels[usChannel].hSupObject;
    }
    return NULL;
}

unsigned char CINE_bCheckEndAllActors(struct CINE_tdstCine_* hCine)
{
    struct CINE_tdstCineActor_* hActor;
    struct tdst3dData_* h_Current3dData;
    struct tdstAnim3d_* p_stCurrentAnim;
    float xFrame;
    float xElapsedTime;
    int bEnd;

    bEnd = FALSE;
    for (hActor = hCine->hActorList.hFirstElementDyn; hActor != NULL; hActor = hActor->hNextBrotherDyn)
        CINE_CheckEndCineActor(hActor);

    for (hActor = hCine->hActorList.hFirstElementDyn; (hActor != NULL) && !bEnd; hActor = hActor->hNextBrotherDyn)
    {
        if (!hActor->bPlayingAnim)
            bEnd = TRUE;
    }

    if (bEnd)
    {
        for (hActor = hCine->hActorList.hFirstElementDyn; (hActor != NULL) && (bEnd == TRUE); hActor = hActor->hNextBrotherDyn)
        {
            if (hActor->bPlayingAnim)
            {
                h_Current3dData = M_GetMSHandle(fn_h_StandardGameGetSuperObject(hActor->p_stActor->h_StandardGame), 3dData);
                p_stCurrentAnim = h_Current3dData->h_CurrentState->p_stAnim;
                if (h_Current3dData->ulTimePreviousFrame != g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
                {
                    if (g_bAnimConstantSpeed)
                        xFrame = h_Current3dData->xCurrentFrame + 1.0f;
                    else
                    {
                        xElapsedTime = (float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime);
                        xFrame = xElapsedTime * (float)h_Current3dData->ucFrameRate / 1000.0f;
                    }
                    if (xFrame >= (float)p_stCurrentAnim->uwNumberOfFrames)
                    {
                        h_Current3dData->ucFlagEndOfAnim = 1;
                        CINE_CheckEndCineActor(hActor);
                    }
                    else
                        bEnd = FALSE;
                }
            }
        }
        if (bEnd == TRUE)
            return FALSE;
    }
    return TRUE;
}

struct CINE_tdstCine_* CINE_fn_pFindCine(char* szName)
{
    struct CINE_tdstCine_* hElement;

    if ((g_stEngineStructure.stCineManager == NULL) || (szName == NULL))
    {
        return NULL;
    }
    hElement = g_stEngineStructure.stCineManager->hCineList.hFirstElementDyn;
    while (hElement != NULL)
    {
        if (strcasecmp(szName, hElement->szName) == 0)
        {
            return hElement;
        }
        hElement = hElement->hNextBrotherDyn;
    }
    return NULL;
}

void CINE_fn_pResetCineList(void)
{
    g_stEngineStructure.stCineManager = NULL;
}

void CINE_CheckEndCineActor(struct CINE_tdstCineActor_* hCineActor)
{
    struct HIE_tdstSuperObject_* hSuperObj;
    struct tdstStandardGame_* hStdGame;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdst3dData_* h_Current3dData;
    struct tdstSubAnimInUse_* hNextSubAnimInUse;
    unsigned char bEnd;
    struct HIE_tdstSuperObject_* hCharacter;
    struct tdstDynam_* hDynam;
    unsigned char bSubAnimRun;
    long i;

    bEnd = FALSE;
    hCharacter = fn_h_StandardGameGetSuperObject(hCineActor->p_stActor->h_StandardGame);
    h_Current3dData = M_GetMSHandle(hCharacter, 3dData);
    if ((h_Current3dData->h_CurrentCineActor == NULL) || !h_Current3dData->h_CurrentCineActor->bPlayingAnim)
        return;

    if (hCineActor->bIsASubAnim)
    {
        bSubAnimRun = FALSE;
        LST2_M_DynamicForEachMovingElementOf(&h_Current3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnimInUse, i)
        {
            if (hSubAnimInUse == h_Current3dData->h_CurrentCineActor->hSubAnimInUse)
                bSubAnimRun = TRUE;
        }
        if (!bSubAnimRun)
        {
            h_Current3dData->h_CurrentCineActor->bPlayingAnim = FALSE;
            bEnd = TRUE;
        }
    }
    else if (h_Current3dData->ucFlagEndOfAnim && !h_Current3dData->ucRepeatAnimation)
    {
        hStdGame = M_GetMSHandle(hCharacter, StandardGame);
        h_Current3dData->h_CurrentCineActor->bPlayingAnim = FALSE;
        bEnd = TRUE;
        if (g_stEngineStructure.stCineManager->gp_stSPOHandleCamera == hCharacter)
            g_stEngineStructure.stCineManager->gp_stSPOHandleCamera = NULL;
        if (!h_Current3dData->h_CurrentCineActor->bPreviousIAState && h_Current3dData->h_CurrentCineActor->bSkipIA)
            hStdGame->ulCustomBits &= ~GAM_C_CustBitNoAI;
        if (!h_Current3dData->h_CurrentCineActor->bPreviousMecaState && h_Current3dData->h_CurrentCineActor->bSkipMeca)
            hStdGame->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
        hStdGame->ulAICustomBits &= ~0x400000;
        if (h_Current3dData->h_CurrentCineActor->bMoveActorAtTheEnd)
        {
            hSuperObj = CINE_GetChannelSupObject(h_Current3dData, h_Current3dData->h_CurrentCineActor->usChannel);
            if (hSuperObj != NULL)
            {
                hDynam = M_GetMSHandle(hCharacter, Dynam);
                HIE_fn_vUpdateGlobalMatrix(hCharacter);
                HIE_fn_vUpdateGlobalMatrix(hSuperObj);
                *hCharacter->hGlobalMatrix = *hSuperObj->hGlobalMatrix;
                HIE_fn_vComputeNewRelativeMatrix(hCharacter);
                if (hDynam != NULL)
                    MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), HIE_fn_hGetSuperObjectGlobalMatrix(hCharacter));
            }
        }
        PLA_fn_bSetNewState(hCharacter, h_Current3dData->h_CurrentCineActor->p_stStateAfterCine, TRUE, FALSE, FALSE, FALSE, 0.0f, FALSE);
        if (h_Current3dData->h_CurrentCineActor->bChangeComportEnd && (h_Current3dData->h_CurrentCineActor->p_stIntelEnd != NULL))
            FUN_0045eb40(M_GetMSHandle(hCharacter, Brain)->p_stMind->p_stIntelligence, h_Current3dData->h_CurrentCineActor->p_stIntelEnd);
        if (h_Current3dData->h_CurrentCineActor->bChangeReflexEnd && (h_Current3dData->h_CurrentCineActor->p_stReflexBegin != NULL))
            FUN_0045eb40(M_GetMSHandle(hCharacter, Brain)->p_stMind->p_stReflex, h_Current3dData->h_CurrentCineActor->p_stReflexEnd);
    }
    if (bEnd)
    {
        CINE_SendRequestsEndSounds(h_Current3dData->h_CurrentCineActor);
        h_Current3dData->h_CurrentCineActor->p_stStateDuringCine->p_stAnim = NULL;
    }
}

void FUN_0045eb40(struct tdstIntelligence_* p_stIntelligence, struct tdstComport_* p_stComport)
{
    if (p_stIntelligence->p_stCurrentComport != p_stComport)
        fn_ucChangeComportIntell(p_stIntelligence, p_stComport);
}

void CINE_SendRequestsEndSounds(struct CINE_tdstCineActor_* hElement)
{
    struct HIE_tdstSuperObject_* p_stSuperObjCine;
    union _SND_tduRefEvt uRefEvt;

    p_stSuperObjCine = fn_h_StandardGameGetSuperObject(hElement->p_stActor->h_StandardGame);

    SND_fn_vSetPan(1);

    if (hElement->bUseSoundRequestEnd)
    {
        if (hElement->pSoundRequestEnd != NULL)
        {
            uRefEvt.pstPtr = hElement->pSoundRequestEnd;

            SND_fn_s32SendRequestSound((int)p_stSuperObjCine, -1, g_lSoundObjectTypeAnim, uRefEvt, 0, 0);
        }
    }

    if (hElement->bUseMusicRequestEnd)
    {
        if (hElement->pMusicRequestEnd != NULL)
        {
            uRefEvt.pstPtr = hElement->pMusicRequestEnd;

            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, uRefEvt, 0, 0);
        }
    }

    if (hElement->bUseVoiceRequestEnd)
    {
        if (hElement->pVoiceRequestEnd != NULL)
        {
            uRefEvt.pstPtr = hElement->pVoiceRequestEnd;

            SND_fn_s32SendRequestSound((int)p_stSuperObjCine, -1, g_lSoundObjectTypeVoice, uRefEvt, 0, 0);
        }
    }

    if (hElement->bUseAmbianceRequestEnd)
    {
        if (hElement->pAmbianceRequestEnd != NULL)
        {
            uRefEvt.pstPtr = hElement->pAmbianceRequestEnd;

            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAmbiance, uRefEvt, 0, 0);
        }
    }
}

void CINE_SendRequestsBeginSounds(struct CINE_tdstCineActor_* hElement)
{
    struct HIE_tdstSuperObject_* p_stSuperObjCine;
    union _SND_tduRefEvt uRefEvt;

    SND_fn_vSetPan(0);

    p_stSuperObjCine = fn_h_StandardGameGetSuperObject(hElement->p_stActor->h_StandardGame);

    if (hElement->bUseSoundRequestBegin)
    {
        if (hElement->pSoundRequestBegin != NULL)
        {
            uRefEvt.pstPtr = hElement->pSoundRequestBegin;

            SND_fn_s32SendRequestSound((int)p_stSuperObjCine, -1, g_lSoundObjectTypeAnim, uRefEvt, 0, 0);
        }
    }

    if (hElement->bUseMusicRequestBegin)
    {
        if (hElement->pMusicRequestBegin != NULL)
        {
            uRefEvt.pstPtr = hElement->pMusicRequestBegin;

            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, uRefEvt, 0, 0);
        }
    }

    if (hElement->bUseVoiceRequestBegin)
    {
        if (hElement->pVoiceRequestBegin != NULL)
        {
            uRefEvt.pstPtr = hElement->pVoiceRequestBegin;

            SND_fn_s32SendRequestSound((int)p_stSuperObjCine, -1, g_lSoundObjectTypeVoice, uRefEvt, 0, 0);
        }
    }

    if (hElement->bUseAmbianceRequestBegin)
    {
        if (hElement->pAmbianceRequestBegin != NULL)
        {
            uRefEvt.pstPtr = hElement->pAmbianceRequestBegin;

            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAmbiance, uRefEvt, 0, 0);
        }
    }
}

void fn_vLaunchEngineCinematics(struct CINE_tdstCine_* hCine)
{
    struct CINE_tdstCineActor_* hElement;
    struct HIE_tdstSuperObject_* hCharacter;
    struct HIE_tdstSuperObject_* hChild;
    struct tdst3dData_* h_Current3dData;
    struct tdstStandardGame_* hStdGame;
    struct tdstDynam_* hDynam;
    unsigned long ulCurrentBits;

    if (CINE_bCheckEndAllActors(hCine))
        return;

    hCine->lGenerateEvent = 0;
    for (hElement = hCine->hActorList.hFirstElementDyn; hElement != NULL; hElement = hElement->hNextBrotherDyn)
    {
        hCharacter = fn_h_StandardGameGetSuperObject(hElement->p_stActor->h_StandardGame);
        h_Current3dData = M_GetMSHandle(hCharacter, 3dData);
        h_Current3dData->h_CurrentCineActor = hElement;
        hStdGame = M_GetMSHandle(hCharacter, StandardGame);
        h_Current3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        h_Current3dData->lLastComputeFrame = -1;
        if (hElement->bMoveActorAtTheBegin && (hElement->hSPORef != NULL))
        {
            hDynam = M_GetMSHandle(hCharacter, Dynam);
            HIE_fn_vUpdateGlobalMatrix(hCharacter);
            *hCharacter->hGlobalMatrix = *hElement->hSPORef->hGlobalMatrix;
            HIE_fn_vComputeNewRelativeMatrix(hCharacter);
            for (hChild = hCharacter->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
                HIE_fn_vInvalidateHierarchy(hChild);
            HIE_fn_vValidateGlobalMatrix(hCharacter);
            HIE_fn_vRefreshHierarchy(hCharacter);
            if (hDynam != NULL)
                MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), HIE_fn_hGetSuperObjectGlobalMatrix(hCharacter));
        }
        hElement->bPlayingAnim = TRUE;
        if (hElement->bIsASubAnim)
        {
            hElement->hSubAnimInUse = (struct tdstSubAnimInUse_*)HMU_fn_p_vMalloc(sizeof(struct tdstSubAnimInUse_), 1);
            hElement->hSubAnimInUse->p_stTheSubAnim = &hElement->stSubAnim;
            hElement->hSubAnimInUse->ulCustombit = 0;
            hElement->hSubAnimInUse->xFrameNumber = 0.0f;
            hElement->hSubAnimInUse->bStop = TRUE;
            hElement->hSubAnimInUse->ulLoop = hElement->ucRepeatAnimation + 1;
            hElement->hSubAnimInUse->ulStartFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            fn_vInitAllSubEvents(hCharacter, hElement->hSubAnimInUse);
            LST2_M_DynamicInitElement(hElement->hSubAnimInUse);
            LST2_M_DynamicAddTail(&h_Current3dData->hForSubAnimInUseArray, hElement->hSubAnimInUse);
        }
        else
        {
            fn_vSetAnimInState(hElement->p_stStateDuringCine, hElement->stSubAnim.p_stSubAnim);
            if (hElement->p_stStateAfterCine != hElement->p_stStateDuringCine)
                fn_vSetNextStateInState(hElement->p_stStateDuringCine, hElement->p_stStateAfterCine);
            else
                fn_vSetNextStateInState(hElement->p_stStateDuringCine, NULL);
            fn_vSetRepeatAnimationInState(hElement->p_stStateDuringCine, hElement->ucRepeatAnimation);
            fn_vSetSpeedInState(hElement->p_stStateDuringCine, hElement->scSpeedAnim);
            PLA_fn_bSetNewState(hCharacter, hElement->p_stStateDuringCine, TRUE, FALSE, FALSE, FALSE, 0.0f, FALSE);
            if (hElement->bChangeComportBegin && (hElement->p_stIntelBegin != NULL))
                fn_vInternalChangeComportProcedure(M_GetMSHandle(hCharacter, Brain)->p_stMind->p_stIntelligence, hElement->p_stIntelBegin, M_GetMSHandle(hCharacter, Brain)->p_stMind->bDoingIntel == 0);
            if (hElement->bChangeReflexBegin && (hElement->p_stReflexBegin != NULL))
                fn_vInternalChangeComportProcedure(M_GetMSHandle(hCharacter, Brain)->p_stMind->p_stReflex, hElement->p_stReflexBegin, M_GetMSHandle(hCharacter, Brain)->p_stMind->bDoingIntel);
        }
        ulCurrentBits = hStdGame->ulCustomBits;
        hElement->bPreviousIAState = (unsigned char)(ulCurrentBits & GAM_C_CustBitNoAI);
        hElement->bPreviousMecaState = (unsigned char)(ulCurrentBits & GAM_C_CustBitNoMechanic);
        if (hElement->bSkipIA)
        {
            ulCurrentBits |= GAM_C_CustBitNoAI;
            hStdGame->ulCustomBits = ulCurrentBits;
        }
        if (hElement->bSkipMeca)
        {
            ulCurrentBits |= GAM_C_CustBitNoMechanic;
            hStdGame->ulCustomBits = ulCurrentBits;
        }
        CINE_SendRequestsBeginSounds(hElement);
        hStdGame->ulAICustomBits |= 0x400000;
    }
    hCine->bPlaying = TRUE;
}

void fn_vStopEngineCinematics(struct CINE_tdstCine_* hCine)
{
    struct CINE_tdstCineActor_* hElement;
    struct HIE_tdstSuperObject_* p_stSuperObjCine;
    struct tdst3dData_* h_Current3dData;
    struct tdstStandardGame_* hStdGame;
    struct AI_tdstMind_* p_stMind;
    struct tdstSubAnimInUse_* hNextSubAnimInUse;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    unsigned char bContinue;
    long i;

    if (!CINE_bCheckEndAllActors(hCine))
        return;

    for (hElement = hCine->hActorList.hFirstElementDyn; hElement != NULL; hElement = hElement->hNextBrotherDyn)
    {
        if (hElement->bPlayingAnim)
        {
            p_stSuperObjCine = fn_h_StandardGameGetSuperObject(hElement->p_stActor->h_StandardGame);
            h_Current3dData = M_GetMSHandle(p_stSuperObjCine, 3dData);
            hStdGame = M_GetMSHandle(p_stSuperObjCine, StandardGame);
            if (hElement->bIsASubAnim)
            {
                LST2_M_DynamicForEachMovingElementOf(&h_Current3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnimInUse, i)
                {
                    if (hSubAnimInUse == hElement->hSubAnimInUse)
                    {
                        LST2_M_DynamicIsolate(hElement->hSubAnimInUse);
                        fn_vDesInitAllSubEvents(p_stSuperObjCine, hElement->hSubAnimInUse);
                        HMU_fn_vFree((void**)&hElement->hSubAnimInUse, 1);
                    }
                }
            }
            else
            {
                PLA_fn_bSetNewState(p_stSuperObjCine, hElement->p_stStateAfterCine, TRUE, FALSE, FALSE, FALSE, 0.0f, FALSE);
                if (!h_Current3dData->h_CurrentCineActor->bPreviousIAState && h_Current3dData->h_CurrentCineActor->bSkipIA)
                    hStdGame->ulCustomBits &= ~GAM_C_CustBitNoAI;
                if (!h_Current3dData->h_CurrentCineActor->bPreviousMecaState && h_Current3dData->h_CurrentCineActor->bSkipMeca)
                    hStdGame->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
                if (hElement->bChangeComportEnd && (hElement->p_stIntelEnd != NULL))
                {
                    unsigned char bTest;

                    p_stMind = M_GetMSHandle(p_stSuperObjCine, Brain)->p_stMind;
                    if (p_stMind->bDoingIntel)
                        bTest = TRUE;
                    else
                        bTest = FALSE;
                    fn_vInternalChangeComportProcedure(p_stMind->p_stIntelligence, hElement->p_stIntelEnd, bTest);
                }
                if (hElement->bChangeReflexEnd && (hElement->p_stReflexBegin != NULL))
                {
                    unsigned char bTest;

                    p_stMind = M_GetMSHandle(p_stSuperObjCine, Brain)->p_stMind;
                    if (p_stMind->bDoingIntel)
                        bTest = TRUE;
                    else
                        bTest = FALSE;
                    fn_vInternalChangeComportProcedure(p_stMind->p_stReflex, hElement->p_stReflexEnd, bTest);
                }
            }
            CINE_SendRequestsEndSounds(hElement);
            hStdGame->ulAICustomBits &= ~0x800000;
            hElement->p_stStateDuringCine->p_stAnim = NULL;
        }
    }
}

struct CINE_tdstCine_* CINE_fn_hGetCineAtIndex(int iPos)
{
    int iIndex;
    struct CINE_tdstCine_* hCine;
    hCine = g_stEngineStructure.stCineManager->hCineList.hFirstElementDyn;
    for (iIndex = 0; iIndex < iPos; iIndex++)
        hCine = hCine->hNextBrotherDyn;
    return hCine;
}
