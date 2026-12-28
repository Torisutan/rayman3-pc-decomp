#include <stddef.h>
#include "GAM.h"
#include "AI.h"
#include "ERM.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "PLD.h"
#include "SPO.h"

#include "TEX.H"

void FUN_0058eeb0(void);

void __cdecl fn_vFirstInitBrain(MS_tdxHandleToBrain h_Brain);

static __inline struct AI_tdstMind_* AI_M_p_stGetMind(struct tdstEngineObject_* p_stObject) { return p_stObject->h_Brain->p_stMind; }

void fn_vFreeLevelAllowedMemory(void)
{
    GLI_TEX_vKillMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    FUN_0058eeb0();
    PLD_fn_vUnLoadLevel();
    HMU_fn_vSetMemoriesInFixMode();
}

struct tdstBrain_* __cdecl fn_h_BrainRealAlloc(void)
{
    struct tdstBrain_* h_Brain;

    h_Brain = (struct tdstBrain_*)M_p_GameMallocInHLM(fn_ulBrainSizeOf());
    fn_vFirstInitBrain(h_Brain);

    return(h_Brain);
}

void __cdecl fn_vBrainAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Brain != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_Brain = fn_h_BrainRealAlloc();
}

void __cdecl fn_vFirstInitBrain(MS_tdxHandleToBrain h_Brain)
{
    struct AI_tdstMind_ *p_stMind = fn_pstAllocMind();
    h_Brain->p_stMind = p_stMind;
    h_Brain->hLastCollidedGoThroughMaterial = GMT_C_ulInvalidHandle;
    h_Brain->bWarnMechanicsFlag = 0;
}

void fn_vBrainFree(void)
{
}

void fn_vBrainInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
    if (fn_bLevelHadTransitionMemory()
        && MC_fn_hGetFirstMainCharNode()
        && MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())
        && (M_GetEngineObject(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())) == p_stObject))
        return;

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Brain == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    M_vSetLastCollidedGoThroughMaterialOfBrain(p_stObject->h_Brain, GMT_C_ulInvalidHandle);
    M_vSetWarnMechanicsFlagOfBrain(p_stObject->h_Brain, 0);

    switch (eObjectInit)
    {
    case OTI_AlwaysCreated:
        break;
    case OTI_PlayerDead:
    case OTI_ReinitTheMap:
    case OTI_LoadSavedGame:
        fn_vReinitAIWithFlags(M_pstGetMindOfBrain(p_stObject->h_Brain), eObjectInit);
        break;
    case OTI_WhenGameStart:
        p_stObject->h_Brain->bActiveDuringTransition = 0;
    case OTI_MapLoaded:
        if ((p_stObject->h_StandardGame->ucMiscFlags & GAM_C_AllSecondPassDone) == 0)
            fn_vSecondPassOfMindLoading(AI_M_p_stGetMind(p_stObject), PLD_fn_bIsInFix(p_stObject), eObjectInit);
        else
            fn_vReinitAI(M_pstGetMindOfBrain(p_stObject->h_Brain));
        AI_fn_vInsertDsgVarInSAI(M_pstGetMindOfBrain(p_stObject->h_Brain));
        break;
    }
}

void fn_vBrainDesinit(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Brain) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void fn_vBrainCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc)
{
    fn_vSimulateMindAllocationFromAnotherMind(_p_stObjectSrc->h_Brain->p_stMind, _p_stObjectDest->h_Brain->p_stMind);
}
