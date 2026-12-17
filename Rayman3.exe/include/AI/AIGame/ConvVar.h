#ifndef __AI_AIGAME_CONVVAR_H__
#define __AI_AIGAME_CONVVAR_H__

#include "AI/AIBase/VarType.h"
#include "AI/AIGame/EnumVar.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

enum tdeVariableType_ fn_GetDsgVarType(enum tdeDsgVarTypeId_ eDsgVarTypeId);
struct tdstNodeInterpret_* fn_p_stEvalDsgVarRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
