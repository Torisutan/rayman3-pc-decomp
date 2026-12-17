#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "LDR/Specif/u_memory.h"

void fn_vSetAnimInState(struct tdstState_* h_State, struct tdstAnim3d_* p_stAnim)
{
    h_State->p_stAnim = p_stAnim;
}

struct tdstState_* fn_hGetNextStateInState(struct tdstState_* h_State)
{
    return h_State->h_NextState;
}

void fn_vSetNextStateInState(struct tdstState_* h_State, struct tdstState_* h_NextState)
{
    h_State->h_NextState = h_NextState;
}

void fn_h_TmpStateFree(struct tdstState_* h_State)
{
    extern void HMU_fn_vFree(void*, int);
    HMU_fn_vFree(&h_State, 1);
}

void fn_vFirstInitObjectTypeStructure(void)
{
    g_stObjectTypes.hFamilyType.hFirstElementDyn = NULL; g_stObjectTypes.hFamilyType.hLastElementDyn = NULL; g_stObjectTypes.hFamilyType.lNumberOfElementsDyn = 0;
    g_stObjectTypes.hModelType.hFirstElementDyn = NULL; g_stObjectTypes.hModelType.hLastElementDyn = NULL; g_stObjectTypes.hModelType.lNumberOfElementsDyn = 0;
    g_stObjectTypes.hPersonalType.hFirstElementDyn = NULL; g_stObjectTypes.hPersonalType.hLastElementDyn = NULL; g_stObjectTypes.hPersonalType.lNumberOfElementsDyn = 0;
}
