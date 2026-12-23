#include "AI.h"
#include "SCT.h"

struct tdstMetaActionEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stMetaActionInitFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*);
    unsigned char (*p_fn_ucMetaActionFunction)(struct HIE_tdstSuperObject_*);
    char szMetaActionTypeParam[9];
};

struct tdstMetaActionEntry_ a_stMetaActionTable[13];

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
