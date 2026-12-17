#include "AI.h"
#include "IPT.h"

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
