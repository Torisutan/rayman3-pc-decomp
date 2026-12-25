#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"

#define ACTIVE_EDITOR

void __cdecl fn_vOperatorGetField(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue);
void __cdecl fn_vOperatorSetField(enum tdeFieldId_ eFieldId,struct HIE_tdstSuperObject_ *hSuperObjPerso,struct tdstGetSetParam_ *p_stValue);

static __inline
struct AI_tdstMind_ *fn_p_stBrainGetMind(struct tdstBrain_* h_Brain)
{
	return(h_Brain->p_stMind);
}

__inline float MTH_xAbsInPlace(float xValue)
{
    xValue = (float)fabs((double)(xValue));
    return xValue;
}

struct tdstNodeInterpret_* fn_p_stVectorScalarOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;
    enum tdeOperatorId_ eOperatorId;
    struct MTH3D_tdstVector_* p_stVector1;
    float xFactor;
    struct MTH3D_tdstVector_* p_stResult;

    eOperatorId = p_stTree[-1].uDummy.uId.eOperatorId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
    if (stParam1.eType != E_vt_Vector)
    {
        p_stVector1 = &stParam2.uDummy.uParam.stVectorValue;
        xFactor = (stParam1.eType == E_vt_Float) ? stParam1.uDummy.uParam.xValue : (float)stParam1.uDummy.uParam.lValue;
    }
    else
    {
        p_stVector1 = &stParam1.uDummy.uParam.stVectorValue;
        xFactor = (stParam2.eType == E_vt_Float) ? stParam2.uDummy.uParam.xValue : (float)stParam2.uDummy.uParam.lValue;
    }
    p_stResult = &p_stValue->uDummy.uParam.stVectorValue;
    p_stValue->eType = E_vt_Vector;
    switch (eOperatorId)
    {
    case eOperator_VectorMulScalar:
        MTH3D_M_vMulScalarVector(p_stResult, xFactor, p_stVector1);
        return p_stTree;
    case eOperator_VectorDivScalar:
        if (MTH_M_xAbs(xFactor) > 1.1754951e-38f)
        {
            MTH3D_M_vDivScalarVector(p_stResult, p_stVector1, xFactor);
        }
        else
        {
            MTH3D_M_vNullVector(p_stResult);
        }
        return p_stTree;
    default:
        MTH3D_M_vNullVector(p_stResult);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stVectorOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;
    enum tdeOperatorId_ eOperatorId;
    struct MTH3D_tdstVector_* p_stVector1;
    struct MTH3D_tdstVector_* p_stVector2;
    struct MTH3D_tdstVector_* p_stResult;

    eOperatorId = p_stTree[-1].uDummy.uId.eOperatorId;
    p_stVector2 = NULL;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stVector1 = &stParam1.uDummy.uParam.stVectorValue;
    if (eOperatorId != eOperator_VectorUnaryMinus)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        p_stVector2 = &stParam2.uDummy.uParam.stVectorValue;
    }
    p_stResult = &p_stValue->uDummy.uParam.stVectorValue;
    p_stValue->eType = E_vt_Vector;
    switch (eOperatorId)
    {
    case eOperator_VectorPlusVector:
        MTH3D_M_vAddVector(p_stResult, p_stVector1, p_stVector2);
        return p_stTree;
    case eOperator_VectorMinusVector:
        MTH3D_M_vSubVector(p_stResult, p_stVector1, p_stVector2);
        return p_stTree;
    case eOperator_VectorUnaryMinus:
        MTH3D_M_vNegVector(p_stResult, p_stVector1);
        return p_stTree;
    default:
        p_stResult->xX = 0;
        p_stResult->xY = 0;
        p_stResult->xZ = 0;
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stOperatorGetPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct HIE_tdstSuperObject_** hSuperObjPersoFound)
{
    struct { struct tdstEngineObject_* p_stEngObjValue; unsigned char pad[12]; } stValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, (struct tdstGetSetParam_ *)&stValue);
    *hSuperObjPersoFound = fn_h_StandardGameGetSuperObject(stValue.p_stEngObjValue->h_StandardGame);
    return p_stTree;
}

void __cdecl fn_vOperatorGetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                   struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue)
{
   if (fn_ucGetDsgVar(ucVarId, ucIndex, AI_M_stGetMindOfSuperObj(hSuperObjPerso), p_stValue)==C_INVALID_GET)
   {
   }
}

struct tdstNodeInterpret_ *fn_p_stDotOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct HIE_tdstSuperObject_* hSuperObjPerso;
	enum tdeTypeInterpret_ eTypeInterpret;
	unsigned char ucIndex=0;

    p_stTree=fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree,&hSuperObjPerso);

	eTypeInterpret = M_GetTypeInterpret(p_stTree);

    if (eTypeInterpret==E_ti_DsgVarRef)
    {
       unsigned char ucVarId = (unsigned char) M_ucVarIdInterpret(p_stTree);
			 p_stTree ++;
       fn_vOperatorGetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
    }
	else if (eTypeInterpret==E_ti_Field)
    {
       enum tdeFieldId_ eFieldId = M_eFieldIdInterpret(p_stTree);
			 p_stTree ++;
       fn_vOperatorGetField(eFieldId,hSuperObjPerso,p_stValue);
	}
	else if ( (eTypeInterpret==E_ti_Operator) && (M_eOperatorIdInterpret(p_stTree)==eOperator_ModelCast) )
	{

		p_stTree=fn_p_stEvalTree(p_SuperObjPerso,p_stTree,p_stValue);
	}
    return(p_stTree);
}

void __cdecl fn_vOperatorGetField(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue)
{
   if (fn_ucGetFieldValue(eFieldId, hSuperObjPerso, p_stValue) == C_INVALID_GET)
   {
	  M_AIFatalError(E_uwAIFatalInvalidAccessToField);
   }
}

struct tdstNodeInterpret_ *__cdecl fn_p_stVectorDotOperator(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeOperatorId_ eOperatorId=M_eOperatorIdInterpret(p_stTree-1);

    M_EvalNextParameter(p_stValue);
    if (M_IsVectorType(p_stValue))
	{
    	struct MTH3D_tdstVector_ *p_stVector=&M_GetSetParam_stVertexValue(p_stValue);

		switch(eOperatorId)
		{
			case eOperator_GetVectorX:
				M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xGetXofVector(p_stVector) );
				return(p_stTree);

			case eOperator_GetVectorY:
				M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xGetYofVector(p_stVector) );
				return(p_stTree);

			case eOperator_GetVectorZ:
				M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xGetZofVector(p_stVector) );
				return(p_stTree);
		default:
		  break;
		}
	}
    return(p_stTree);
}

void __cdecl fn_vOperatorSetDsgVar(unsigned char ucVarId, unsigned char ucIndex,
                                   struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue)
{
   if (fn_ucSetDsgVar(ucVarId, ucIndex, AI_M_stGetMindOfSuperObj(hSuperObjPerso), p_stValue)==C_INVALID_SET)
   {

   }
}

void __cdecl fn_vGetFieldOrDsgVarForAffectOperator(struct HIE_tdstSuperObject_ *hSuperObjPerso,enum tdeTypeInterpret_ eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,enum tdeFieldId_ eFieldId,struct tdstGetSetParam_ *p_stValue)
{
	if (eTypeInterpret==E_ti_DsgVarRef)
	{

        fn_vOperatorGetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
	}
	else if (eTypeInterpret==E_ti_Field)
	{

		fn_vOperatorGetField(eFieldId,hSuperObjPerso,p_stValue);
	}
}

void __cdecl fn_vSetFieldOrDsgVarForAffectOperator(struct HIE_tdstSuperObject_ *hSuperObjPerso,enum tdeTypeInterpret_ eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,enum tdeFieldId_ eFieldId,struct tdstGetSetParam_ *p_stValue)
{
  if (eTypeInterpret==E_ti_DsgVarRef)
  {

    fn_vOperatorSetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
  }
  else if (eTypeInterpret==E_ti_Field)
  {

	fn_vOperatorSetField(eFieldId,hSuperObjPerso,p_stValue);
  }
}

void __cdecl fn_vOperatorSetField(enum tdeFieldId_ eFieldId,struct HIE_tdstSuperObject_ *hSuperObjPerso,struct tdstGetSetParam_ *p_stValue)
{
   if (fn_ucSetFieldValue(eFieldId, hSuperObjPerso, p_stValue) == C_INVALID_SET)
   {
	  M_AIFatalError(E_uwAIFatalInvalidAccessToField);
   }
}

void fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, struct MTH3D_tdstVector_* p_stVector, float xReal)
{
    switch (ucXYZflag)
    {
    case 1:
        p_stVector->xX = xReal;
        break;
    case 2:
        p_stVector->xY = xReal;
        break;
    case 3:
        p_stVector->xZ = xReal;
        break;
    default:
        break;
    }
}

void __cdecl fn_vBuildVectorForAffectOperator(unsigned char ucXYZflag, struct tdstGetSetParam_ *p_stParam,
                                              MTH_tdxReal xReal)
{
	struct MTH3D_tdstVector_ *p_stVector=&M_GetSetParam_stVertexValue(p_stParam);
	MTH3D_M_vNullVector(p_stVector);
	fn_vSetVectorComponentForAffectOperator(ucXYZflag,p_stVector,xReal);
	M_GetSetParam_Type(p_stParam)=E_vt_Vector;
}

void fn_vSetUltraOperatorPerso(struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct HIE_tdstSuperObject_* hNewCurrentSuperObjPerso)
{
    if (hCurrentSuperObjPerso == hNewCurrentSuperObjPerso)
        g_hCurrentSuperObjPerso = 0;
    else
        g_hCurrentSuperObjPerso = hNewCurrentSuperObjPerso;
}

void fn_vGetUltraOperatorPerso(unsigned char bYouHaveRightToUseThisFunction, struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct HIE_tdstSuperObject_** hNewSuperObjPerso)
{
    if (g_hCurrentSuperObjPerso != 0)
    {
        if (bYouHaveRightToUseThisFunction != 0)
        {
            *hNewSuperObjPerso = g_hCurrentSuperObjPerso;
            g_hCurrentSuperObjPerso = 0;
        }
    }
    else
        *hNewSuperObjPerso = hCurrentSuperObjPerso;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stUltraOperator(struct HIE_tdstSuperObject_ *hCurrentSuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct HIE_tdstSuperObject_ *hNewCurrentSuperObjPerso;

    p_stTree=fn_p_stOperatorGetPerso(hCurrentSuperObjPerso,p_stTree,&hNewCurrentSuperObjPerso);

	fn_vSetUltraOperatorPerso(hCurrentSuperObjPerso,hNewCurrentSuperObjPerso);
	M_EvalOneParameter(hCurrentSuperObjPerso,p_stTree,p_stTree,p_stValue);
   	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stModelCastOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hSuperObjPersoToCast;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &hSuperObjPersoToCast);

    p_stValue->uDummy.uParam.p_stEngObjValue = hSuperObjPersoToCast == 0 ? 0 : (hSuperObjPersoToCast->ulTypeOfLinkedObject != 2 ? 0 : hSuperObjPersoToCast->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
    return p_stTree;
}
