#ifndef __AI_AIGAME_CONVFUNC_H__
#define __AI_AIGAME_CONVFUNC_H__

#include "AI/AIGame/EnumFunc.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

typedef struct tdstNodeInterpret_* (*tdstFunctionPointer_)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, struct tdstGetSetParam_*);

tdstFunctionPointer_ fn_p_fn_pGetFunctionFunctionPtr(enum tdeFuncId_ eFuncId);
unsigned char fn_ucGetFunctionUltraOperator(enum tdeFuncId_ eFuncId);

#endif
