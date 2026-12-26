#include "AI.h"
#include "SCT.h"

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stConditionFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, long *);

struct tdstConditionEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stConditionFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, int*);
    unsigned char bUltraCondtionFlag;
};

struct tdstConditionEntry_ a_stConditionTable[178];

unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId)
{
    return a_stConditionTable[eCondId].bUltraCondtionFlag;
}

tdp_fn_p_stConditionFunctionPtr fn_p_fn_pGetConditionFunctionPtr(enum tdeCondId_ eCondId)
{
    return a_stConditionTable[eCondId].p_fn_p_stConditionFunction;
}
