#include "AI.h"
#include "SCT.h"

struct tdstMetaActionEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stMetaActionInitFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*);
    unsigned char (*p_fn_ucMetaActionFunction)(struct HIE_tdstSuperObject_*);
    char szMetaActionTypeParam[9];
};

struct tdstMetaActionEntry_ a_stMetaActionTable[eNbMetaAction] =
{
    { fn_p_stFrozenWaitInit, fn_ucFrozenWait, "L" },
    { fn_p_stExecuteActionInit, fn_ucExecuteAction, "A" },
    { fn_p_stExecuteActionInit, fn_ucExecuteAction, "AL" },
    { fn_p_stDefaultActionInit, fn_ucWaitEndOfAction, "" },
    { fn_p_stDefaultActionInit, fn_ucWaitEndOfAnim, "" },
    { fn_p_stCamCineInit, fn_ucCamCineMoveAToBTgtC, "VVVLLL" },
    { fn_p_stCamCineInit, fn_ucCamCineMoveAToBTgtAC, "VVVLLL" },
    { fn_p_stCamCineInit, fn_ucCamCinePosATgtB, "VVLL" },
    { fn_p_stCamCineInit, fn_ucCamCinePosAMoveTgtBToC, "VVVLLL" },
    { fn_p_stCamCineInit, fn_ucCamCinePosATgtBTurnPosH, "VVXLLL" },
    { fn_p_stCamCineInit, fn_ucCamCinePosATgtBTurnTgtH, "VVXLLL" },
    { fn_p_stCamCineInit, fn_ucCamCinePosATgtBTurnPosV, "VVXLLL" },
    { fn_p_stCamCineInit, fn_ucCamCinePosATgtBTurnTgtV, "VVXLLL" },
};

char* szGetMetaActionTypeInParamFromId(enum tdeMetaActionId_ eMetaActionId)
{
    return a_stMetaActionTable[eMetaActionId].szMetaActionTypeParam;
}

tdfn_MetaActionInitFunction_ fn_p_fn_pGetMetaActionInitFunctionPtr(enum tdeMetaActionId_ eMetaActionId)
{
    return a_stMetaActionTable[eMetaActionId].p_fn_p_stMetaActionInitFunction;
}

tdfn_MetaActionFunction_ fn_p_fn_pGetMetaActionFunctionPtr(enum tdeMetaActionId_ eMetaActionId)
{
    return a_stMetaActionTable[eMetaActionId].p_fn_ucMetaActionFunction;
}
