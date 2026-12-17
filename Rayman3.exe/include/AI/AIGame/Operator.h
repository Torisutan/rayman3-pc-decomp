#ifndef __AI_AIGAME_OPERATOR_H__
#define __AI_AIGAME_OPERATOR_H__

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

extern struct HIE_tdstSuperObject_ *g_hCurrentSuperObjPerso;

struct tdstNodeInterpret_* fn_p_stAffectOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stArrayOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stDotOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stModelCastOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stOperatorGetPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct HIE_tdstSuperObject_** hSuperObjPersoFound);
struct tdstNodeInterpret_* fn_p_stScalarOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stUltraOperator(struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorDotOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stVectorScalarOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
void fn_vGetUltraOperatorPerso(unsigned char bYouHaveRightToUseThisFunction, struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct HIE_tdstSuperObject_** hNewSuperObjPerso);
void fn_vSetUltraOperatorPerso(struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct HIE_tdstSuperObject_* hNewCurrentSuperObjPerso);
void fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, struct MTH3D_tdstVector_* p_stVector, float xReal);

#endif
