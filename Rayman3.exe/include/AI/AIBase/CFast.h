#ifndef __AI_AIBASE_CFAST_H__
#define __AI_AIBASE_CFAST_H__

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

extern char gcGlobAleat;

struct tdstNodeInterpret_* fn_p_stEvalVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
