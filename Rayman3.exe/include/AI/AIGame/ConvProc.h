#ifndef __AI_AIGAME_CONVPROC_H__
#define __AI_AIGAME_CONVPROC_H__

#include "AI/AIGame/EnumProc.h"

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

typedef struct tdstNodeInterpret_ *(*tdstProcedureFunction_)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *);

tdstProcedureFunction_ fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId);
unsigned char fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId);

#endif
