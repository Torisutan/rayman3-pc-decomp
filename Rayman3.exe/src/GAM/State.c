#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "SCT.h"
#include "LDR/Specif/u_memory.h"
#include "SND.h"

unsigned long fn_ulStateSizeOf();

void fn_vSetAnimInState(struct tdstState_* h_State, struct tdstAnim3d_* p_stAnim)
{
    h_State->p_stAnim = p_stAnim;
}

unsigned long fn_ulStateSizeOf()
{
	return (sizeof(struct tdstState_));
}

struct tdstState_* fn_hGetNextStateInState(struct tdstState_* h_State)
{
    return h_State->h_NextState;
}

void fn_vSetNextStateInState(struct tdstState_* h_State, struct tdstState_* h_NextState)
{
    h_State->h_NextState = h_NextState;
}

void fn_vSetRepeatAnimationInState(struct tdstState_* h_State, unsigned char ucRepeatAnimation)
{
    h_State->ucRepeatAnimation = ucRepeatAnimation;
}

signed char fn_scGetSpeedInState(struct tdstState_* h_State)
{
    return h_State->scSpeedAnim;
}

void fn_vSetSpeedInState(struct tdstState_* h_State, signed char scSpeedAnim)
{
    h_State->scSpeedAnim = scSpeedAnim;
}

int fn_hGetStateMechanicsIdCard(struct tdstState_* h_State)
{
    return h_State->h_LinkedMechanicsIdCard;
}

unsigned char fn_ucGetStateCustomBits(struct tdstState_* h_State)
{
    return h_State->ucCustomBits;
}

struct tdstState_* fn_h_TmpStateAlloc(void)
{
    struct tdstState_* h_State;
    unsigned long ulSize;

    ulSize = fn_ulStateSizeOf();
    h_State = (struct tdstState_*)HMU_fn_p_vMalloc(ulSize, 1);
    if (h_State == NULL)
        return NULL;
    memset(h_State, 0, ulSize);
    LST2_M_StaticInitAnchor(&h_State->hForTransitionArray);
    LST2_M_StaticInitAnchor(&h_State->hForProhibitArray);
    h_State->ucTransitionStatusFlag = 0;
    h_State->scSpeedAnim = 1;
    return h_State;
}

struct tdstState_* fn_hGetStateToGoInTransition(struct tdstTransition_* h_Transition)
{
    return h_Transition->h_StateToGo;
}

struct tdstState_* fn_hGetTargetStateInTransition(struct tdstTransition_* h_Transition)
{
    return h_Transition->h_TargetState;
}

unsigned char fn_ucGetLinkingTypeInTransition(struct tdstTransition_* h_Transition)
{
    return h_Transition->ucLinkingType;
}

struct tdstTransition_* fn_hIfExistTransitionalWithTargetState(struct tdstState_* h_State, struct tdstState_* h_TargetState)
{
    int i;
    struct tdstTransition_* p_stTransition;

    LST2_M_StaticForEachElementOf(&h_State->hForTransitionArray, p_stTransition, i)
    {
        if (fn_hGetTargetStateInTransition(p_stTransition) == h_TargetState)
        {
            return p_stTransition;
        }
    }
    return NULL;
}

int fn_hIfExistProhibitedState(struct tdstState_* h_State, struct tdstState_* h_TargetState)
{
    struct tdstProhibit_* p_stProhibit;
    int i;
    int max;

    p_stProhibit = h_State->hForProhibitArray.hFirstElementSLk;
    max = h_State->hForProhibitArray.lNumberOfElementsSLk;
    for (i = 0; (p_stProhibit != NULL) && (i < max); p_stProhibit = p_stProhibit->hNextBrotherSLk, i++)
    {
        if (p_stProhibit->h_ProhibitedState == h_TargetState)
            return 1;
    }
    return 0;
}

void fn_h_TmpStateFree(struct tdstState_* h_State)
{
    extern void HMU_fn_vFree(void*, int);
    HMU_fn_vFree(&h_State, 1);
}

void fn_vFirstInitObjectTypeStructure(void)
{
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hFamilyType);
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hModelType);
    LST2_M_DynamicInitAnchor(&g_stObjectTypes.hPersonalType);
}
