#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "PLD.h"

struct tdstNodeInterpret_* fn_p_stExecuteActionInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    long lNbFrame;
    struct tdstState_* h_WantedState;
    enum tdeMetaActionId_ eMetaActionId;

    eMetaActionId = (p_stTree-1)->uDummy.uId.eMetaActionId;
    p_stTree = fn_p_stDefaultActionInit(p_SuperObjPerso, p_stTree);
    h_WantedState = fn_xGetActionParamStateValue(0, p_SuperObjPerso);
    p_SuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->h_FirstStateOfAction = NULL;
    switch (eMetaActionId)
    {
        case eMetaAction_ExecuteAction:
            fn_vSetActionParamlValue(0, p_SuperObjPerso, (unsigned char)PLA_fn_bSetNewState(p_SuperObjPerso, h_WantedState, 0, 0, 0, 0, 0.0f, 0));
            break;
        case eMetaAction_ExecuteActionSmooth:
            lNbFrame = fn_lGetActionParamlValue(1, p_SuperObjPerso);
            fn_vSetActionParamlValue(0, p_SuperObjPerso, (unsigned char)PLA_fn_bSetNewState(p_SuperObjPerso, h_WantedState, 0, 0, 0, lNbFrame, 0.0f, 0));
            break;
    }
    fn_vSetActionParamStateValue(1, p_SuperObjPerso, h_WantedState);
    return p_stTree;
}

unsigned char fn_ucExecuteAction(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstState_* h_WantedState;

    h_WantedState = fn_xGetActionParamStateValue(1, p_SuperObjPerso);
    if (fn_lGetActionParamlValue(0, p_SuperObjPerso) == 0)
        return 4;
    if (PLA_fn_bTestCurrentAction(p_SuperObjPerso, h_WantedState) == 0)
        return 4;
    if (PLA_fn_bTestIfEndOfAction(p_SuperObjPerso))
        return 4;
    return 1;
}

unsigned char fn_ucWaitEndOfAction(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    if (PLA_fn_bTestIfEndOfAction(p_SuperObjPerso))
        return 4;
    return 1;
}

unsigned char fn_ucWaitEndOfAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    if (PLA_fn_bTestIfEndOfAnim(p_SuperObjPerso))
        return 4;
    return 1;
}

struct tdstNodeInterpret_* fn_p_stFrozenWaitInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    p_stTree = fn_p_stDefaultActionInit(p_SuperObjPerso, p_stTree);
    fn_vSetActionParamlValue(0, p_SuperObjPerso, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount + fn_lGetActionParamlValue(0, p_SuperObjPerso));
    return p_stTree;
}

unsigned char fn_ucFrozenWait(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    unsigned char ucReturn;

    ucReturn = (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount < (unsigned int)fn_lGetActionParamlValue(0, p_SuperObjPerso))
        ? 1
        : 4;

    return ucReturn;
}

void fn_vInitDistanceWaypoint(void)
{
    g_DistanceWaypointMin = 0.0f;
    g_DistanceWaypointMax = 0.0f;
}
