#ifndef __AI_AIGAME_CONVCOND_H__
#define __AI_AIGAME_CONVCOND_H__

#include "AI/AIGame/EnumCond.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* fn_p_stEvalCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId);

#endif
