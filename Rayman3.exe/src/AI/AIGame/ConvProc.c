#include "AI.h"
#include "IPT.h"

struct tdstProcedureEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stProcedureFunction)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*);
    unsigned char bUltraProcedureFlag;
};

struct tdstProcedureEntry_ a_stProcedureTable[876];

unsigned char fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId)
{
    return a_stProcedureTable[eProcId].bUltraProcedureFlag;
}
