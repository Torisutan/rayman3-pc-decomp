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

static __inline struct HIE_tdstSuperObject_* CINE_GetChannelSupObject(struct tdst3dData_* h3d, unsigned short usChannel)
{
    if (h3d->hArrayOfChannels != NULL)
    {
        return h3d->hArrayOfChannels[usChannel].hSupObject;
    }
    return NULL;
}

static __inline unsigned char CINE_bCheckEndAllActors(struct CINE_tdstCine_* hCine)
{
    struct CINE_tdstCineActor_* hActor;

    for (hActor = hCine->hActorList.hFirstElementDyn; hActor != NULL; hActor = hActor->hNextBrotherDyn)
    {
        CINE_CheckEndCineActor(hActor);
        if (hActor->bPlayingAnim)
        {
            return 1;
        }
    }
    return 0;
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

struct CINE_tdstCine_* CINE_fn_hGetCineAtIndex(int iPos)
{
    int iIndex;
    struct CINE_tdstCine_* hCine;
    hCine = g_stEngineStructure.stCineManager->hCineList.hFirstElementDyn;
    for (iIndex = 0; iIndex < iPos; iIndex++)
        hCine = hCine->hNextBrotherDyn;
    return hCine;
}
