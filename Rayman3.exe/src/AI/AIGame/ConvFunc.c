#include "AI.h"
#include "SCT.h"

struct tdstFunctionEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stFunctionFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, struct tdstGetSetParam_*);
    unsigned char bUltraFunctionFlag;
};

struct tdstFunctionEntry_ a_stFunctionTable[446];

unsigned char fn_ucGetFunctionUltraOperator(enum tdeFuncId_ eFuncId)
{
    return a_stFunctionTable[eFuncId].bUltraFunctionFlag;
}

tdstFunctionPointer_ fn_p_fn_pGetFunctionFunctionPtr(enum tdeFuncId_ eFuncId)
{
    return a_stFunctionTable[eFuncId].p_fn_p_stFunctionFunction;
}
