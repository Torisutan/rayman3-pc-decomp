#ifndef __AI_AIGAME_CONVOPER_H__
#define __AI_AIGAME_CONVOPER_H__

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* fn_p_stEvalOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
