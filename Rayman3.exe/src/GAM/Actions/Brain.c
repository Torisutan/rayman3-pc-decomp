#include <stddef.h>
#include "GAM.h"
#include "AI.h"
#include "ERM.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "PLD.h"

#include "TEX.H"

void FUN_0058eeb0(void);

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
