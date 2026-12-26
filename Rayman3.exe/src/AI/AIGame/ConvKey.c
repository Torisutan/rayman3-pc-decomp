#include "AI.h"

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stKeyWordFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, struct tdstGetSetParam_ *);

struct tdstKeyWordEntry_ {
    tdp_fn_p_stKeyWordFunctionPtr p_fn_p_stKeyWordFunction;
};

struct tdstKeyWordEntry_ a_stKeyWordTable[eNbKeyWord];

tdp_fn_p_stKeyWordFunctionPtr fn_p_fn_pGetKeyWordFunctionPtr(enum tdeKeyWordId_ eKeyWordId)
{
    return a_stKeyWordTable[eKeyWordId].p_fn_p_stKeyWordFunction;
}
