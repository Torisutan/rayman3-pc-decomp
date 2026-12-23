#include "AI.h"
#include "SCT.h"

struct tdstConditionEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stConditionFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, int*);
    unsigned char bUltraCondtionFlag;
};

struct tdstConditionEntry_ a_stConditionTable[178];

unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId)
{
    return a_stConditionTable[eCondId].bUltraCondtionFlag;
}
