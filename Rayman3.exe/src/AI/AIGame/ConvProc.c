#include "AI.h"
#include "SCT.h"

struct tdstProcedureEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stProcedureFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*);
    unsigned char bUltraProcedureFlag;
};

struct tdstProcedureEntry_ a_stProcedureTable[876];

unsigned char fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId)
{
    return a_stProcedureTable[eProcId].bUltraProcedureFlag;
}

tdstProcedureFunction_ fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId)
{
    return a_stProcedureTable[eProcedureId].p_fn_p_stProcedureFunction;
}
