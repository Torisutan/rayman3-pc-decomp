#include "AI.h"

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stOperatorFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, struct tdstGetSetParam_ *);

struct tdstOperatorEntry_ {
    tdp_fn_p_stOperatorFunctionPtr p_fn_p_stOperatorFunction;
};

struct tdstOperatorEntry_ a_stOperatorTable[eNbOperator];

tdp_fn_p_stOperatorFunctionPtr fn_p_fn_pGetOperatorFunctionPtr(enum tdeOperatorId_ eOperatorId)
{
    return a_stOperatorTable[eOperatorId].p_fn_p_stOperatorFunction;
}
