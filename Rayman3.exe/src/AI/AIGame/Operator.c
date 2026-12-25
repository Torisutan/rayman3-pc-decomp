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

#define M_Operator_Arith(ucIsThereFloat,Func,p_stParam1,p_stParam2,p_stValue) \
if ((ucIsThereFloat)) \
{ \
    M_Full_GetSetParam_Float(p_stValue, \
      AI_MTH_M_x##Func( \
      M_GetSetParam_xValue(p_stParam1), \
      M_GetSetParam_xValue(p_stParam2)  \
      ) \
    ); \
} \
else \
{ \
    M_Full_GetSetParam_Integer(p_stValue, \
      AI_MTH_M_l##Func(  \
      M_GetSetParam_lValue(p_stParam1), \
      M_GetSetParam_lValue(p_stParam2)  \
      ) \
    ); \
}
#define AI_MTH_M_xAdd(A,B) MTH_M_xAdd(A,B)
#define AI_MTH_M_lAdd(A,B) ( (A)+(B) )
#define AI_MTH_M_xSub(A,B) MTH_M_xSub(A,B)
#define AI_MTH_M_lSub(A,B) ( (A)-(B) )
#define AI_MTH_M_xMul(A,B) MTH_M_xMul(A,B)
#define AI_MTH_M_lMul(A,B) ( (A)*(B) )
#define AI_MTH_M_xDiv(A,B) MTH_M_xDiv(A,B)
#define AI_MTH_M_lDiv(A,B) ( (A)/(B) )

void __cdecl fn_vOperatorGetDsgVar(unsigned char ucVarId, unsigned char ucIndex, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue);
void __cdecl fn_vOperatorGetField(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue);
void __cdecl fn_vOperatorSetDsgVar(unsigned char ucVarId, unsigned char ucIndex, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue);
void __cdecl fn_vGetFieldOrDsgVarForAffectOperator(struct HIE_tdstSuperObject_ *hSuperObjPerso,enum tdeTypeInterpret_ eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,enum tdeFieldId_ eFieldId,struct tdstGetSetParam_ *p_stValue);
void __cdecl fn_vSetFieldOrDsgVarForAffectOperator(struct HIE_tdstSuperObject_ *hSuperObjPerso,enum tdeTypeInterpret_ eTypeInterpret,unsigned char ucVarId,unsigned char ucIndex,enum tdeFieldId_ eFieldId,struct tdstGetSetParam_ *p_stValue);
void __cdecl fn_vOperatorSetField(enum tdeFieldId_ eFieldId,struct HIE_tdstSuperObject_ *hSuperObjPerso,struct tdstGetSetParam_ *p_stValue);
void fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, struct MTH3D_tdstVector_* p_stVector, float xReal);
void __cdecl fn_vBuildVectorForAffectOperator(unsigned char ucXYZflag, struct tdstGetSetParam_ *p_stParam, MTH_tdxReal xReal);

__inline float MTH_xAbsInPlace(float xValue)
{
    xValue = (float)fabs((double)(xValue));
    return xValue;
}

struct tdstNodeInterpret_* fn_p_stScalarOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_    stParam2;
    enum tdeOperatorId_         eOperatorId = M_eOperatorIdInterpret(p_stTree-1);
    unsigned char         ucIsThereFloat;

    if (eOperatorId == eOperator_ScalarUnaryMinus)
    {
        M_Full_GetSetParam_Integer(p_stValue, 0);
    }
    else
    {

        M_EvalNextParameter(p_stValue);

        if ((eOperatorId == eOperator_ScalarMulScalar) || (eOperatorId == eOperator_ScalarDivScalar))
        {

            if (MTH_M_bIsNull(M_ReturnParam_xValue(p_stValue)))
            {

                return fn_p_stSkipThisArgument(p_stTree);
            }
        }
    }

    M_EvalNextParameter(&stParam2);

    ucIsThereFloat = fn_ucAreThereFloatIfYesConvertThem(p_stValue, &stParam2);

    switch (eOperatorId)
    {
    case eOperator_ScalarModulo:
        M_Full_GetSetParam_Integer(p_stValue, M_GetSetParam_lValue(p_stValue) % M_GetSetParam_lValue(&stParam2));
        return p_stTree;

    case eOperator_ScalarPlusScalar:
        M_Operator_Arith(ucIsThereFloat, Add, p_stValue, &stParam2, p_stValue);
        return p_stTree;

    case eOperator_ScalarUnaryMinus:
    case eOperator_ScalarMinusScalar:
        M_Operator_Arith(ucIsThereFloat, Sub, p_stValue, &stParam2, p_stValue);
        return p_stTree;

    case eOperator_ScalarMulScalar:
        M_Operator_Arith(ucIsThereFloat, Mul, p_stValue, &stParam2, p_stValue);
        return p_stTree;

    case eOperator_ScalarDivScalar:
        if (((ucIsThereFloat) && (MTH_M_bDifferentWithEpsilon(M_GetSetParam_xValue(&stParam2), MTH_C_ZERO, 1.17549505e-38f)))
            || ((!ucIsThereFloat) && (M_GetSetParam_lValue(&stParam2) != 0)))
        {
            M_Operator_Arith(ucIsThereFloat, Div, p_stValue, &stParam2, p_stValue);
        }
        else
        {
            M_Full_GetSetParam_Integer(p_stValue, 0);
        }
        return p_stTree;

    default:
        break;
    }
    M_Full_GetSetParam_Integer(p_stValue, 0);
    return p_stTree;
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

struct tdstNodeInterpret_* fn_p_stArrayOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
	unsigned char ucVarId=0;
	unsigned char ucIndex=0;
	struct HIE_tdstSuperObject_ *hSuperObjPerso=p_SuperObjPerso;
	enum tdeTypeInterpret_ eTypeInterpret = M_GetTypeInterpret(p_stTree);

	if (eTypeInterpret==E_ti_Operator)
	{
		p_stTree++;
		p_stTree=fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree,&hSuperObjPerso);
	}

	ucVarId= (unsigned char) M_ucVarIdInterpret(p_stTree);
	p_stTree++;

	M_EvalNextParameter(p_stValue);
	ucIndex=(unsigned char) M_lValueInterpret(p_stValue);

	fn_vOperatorGetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);

	return(p_stTree);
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

struct tdstNodeInterpret_ *fn_p_stAffectOperator(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
  struct tdstGetSetParam_ stParam1, stParam2;
  enum tdeFieldId_ eFieldId=eNbField;
  unsigned char ucVarId=0xFF;
  unsigned char ucIndex=0;
  unsigned char ucXYZflag=0;
  unsigned char ucNbParam=0;

  struct HIE_tdstSuperObject_ *hSuperObjPerso = p_SuperObjPerso;
  enum tdeOperatorId_ eOperatorId = M_eOperatorIdInterpret(p_stTree-1);
  enum tdeTypeInterpret_ eTypeInterpret = M_GetTypeInterpret(p_stTree);

  if ( eOperatorId == eOperator_AffectArray )
  {
		ucNbParam = fn_ucGetTreeNbParam(p_stTree)-1;
  }

  if ( eTypeInterpret == E_ti_Operator )
  {
		{
			register enum tdeOperatorId_ eOpId = M_eOperatorIdInterpret(p_stTree);
			if ( eOpId == eOperator_GetVectorX )
				ucXYZflag = 1;
			else if ( eOpId == eOperator_GetVectorY )
				ucXYZflag = 2;
			else if ( eOpId == eOperator_GetVectorZ )
				ucXYZflag = 3;
		}
		if ( ucXYZflag )
		{
			p_stTree ++;
			eTypeInterpret = M_GetTypeInterpret(p_stTree);
		}
  }

  if ( eTypeInterpret == E_ti_Operator )
  {
		if ( M_eOperatorIdInterpret(p_stTree) == eOperator_Dot )
		{
			p_stTree=fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree + 1,&hSuperObjPerso);
			eTypeInterpret = M_GetTypeInterpret(p_stTree);
		}
		else
		{
			p_stTree ++;
			if ( M_GetTypeInterpret(p_stTree) == E_ti_Operator )
			{
				if ( M_eOperatorIdInterpret(p_stTree) == eOperator_Dot )
				{
					p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hSuperObjPerso);
				}
			}
			ucVarId = (unsigned char) M_ucVarIdInterpret(p_stTree);
			p_stTree ++;
			eTypeInterpret = E_ti_Operator;
		}
  }

  if ( eTypeInterpret == E_ti_DsgVarRef )
  {
    ucVarId = (unsigned char) M_ucVarIdInterpret(p_stTree);
		p_stTree ++;
  }
  else if ( eTypeInterpret == E_ti_Field )
  {
    eFieldId = M_eFieldIdInterpret(p_stTree);
		p_stTree ++;
  }
  else if ( eTypeInterpret == E_ti_Operator )
  {
		M_EvalNextParameter(p_stValue);
		ucIndex = (unsigned char) M_ReturnParam_lValue(p_stValue);
		eTypeInterpret = E_ti_DsgVarRef;
  }

  if ( eOperatorId == eOperator_Affect )
  {
		if ( ucXYZflag )
		{

			fn_vGetFieldOrDsgVarForAffectOperator(hSuperObjPerso,eTypeInterpret,ucVarId,ucIndex,eFieldId,p_stValue);

			M_EvalNextParameter(&stParam1);

			fn_vSetVectorComponentForAffectOperator(ucXYZflag,&M_GetSetParam_stVertexValue(p_stValue),M_ReturnParam_xValue(&stParam1));
		}
		else if ( M_GetTypeInterpret(p_stTree) == E_ti_MacroRef )
		{
			M_GetSetParam_Type(p_stValue) = E_vt_Comport;
			M_GetSetParam_pComport(p_stValue) = M_GetSetParam_pComport(p_stTree);
			p_stTree ++;
		}
		else
		{

			M_EvalNextParameter(p_stValue);
		}
  }
  else if ( eOperatorId == eOperator_AffectArray )
  {
		if ( ucNbParam > 0 )
		{
			do
			{

				M_EvalNextParameter(p_stValue);
				fn_vOperatorSetDsgVar(ucVarId,ucIndex,hSuperObjPerso,p_stValue);
				ucIndex ++;
				ucNbParam --;
			}
			while ( ucNbParam );
	 }
	 M_Full_GetSetParam_ActionReturn(p_stValue,C_ACTION_ENGINE_CONTINUE);
	 return(p_stTree);
  }
  else
  {
		unsigned char ucIsVector=0;

		fn_vGetFieldOrDsgVarForAffectOperator(hSuperObjPerso,eTypeInterpret,ucVarId,ucIndex,eFieldId,&stParam2);

		if ( (eOperatorId == eOperator_MinusMinusAffect) || (eOperatorId == eOperator_PlusPlusAffect) )
		{
			if (!ucXYZflag)
			{
				M_Full_GetSetParam_Integer(&stParam1,1);
			}
			else
			{

				fn_vBuildVectorForAffectOperator(ucXYZflag,&stParam1,MTH_C_ONE);
			}
		}
		else
		{
			M_EvalNextParameter(&stParam1);

			if (ucXYZflag)
			{

				fn_vBuildVectorForAffectOperator(ucXYZflag,&stParam1,M_ReturnParam_xValue(&stParam1));
			}
		}

		ucIsVector = (unsigned char) M_IsVectorType(&stParam2);
		if ( ucIsVector )
		{
			ucIsVector=2;
			if (!M_IsVectorType(&stParam1))
			{
				if
				(
					(eOperatorId==eOperator_SetVectorX)
					||(eOperatorId==eOperator_SetVectorY)
					||(eOperatorId==eOperator_SetVectorZ)
					||(eOperatorId==eOperator_MulAffect)
					||(eOperatorId==eOperator_DivAffect)
					||(ucXYZflag)
				)
				{
					ucIsVector=1;
				}
				else
				{
					MTH3D_M_vNullVector(&M_GetSetParam_stVertexValue(&stParam1));
				}
			}
		}
		else
		{
			if (M_IsVectorType(&stParam1))
			{
				M_Full_GetSetParam_Float(&stParam1,MTH_C_ZERO);
			}
		}

		if ( ucIsVector )
		{
			struct MTH3D_tdstVector_ *p_stVector1=NULL,*p_stVector2;
			MTH_tdxReal xReal = MTH_C_ZERO;
			struct MTH3D_tdstVector_ *p_stVector=&M_GetSetParam_stVertexValue(p_stValue);
			M_GetSetParam_Type(p_stValue)=E_vt_Vector;

			p_stVector2=&M_GetSetParam_stVertexValue(&stParam2);
			if ( ucIsVector == 1 )
			{
				xReal=M_ReturnParam_xValue(&stParam1);
				MTH3D_M_vCopyVector(p_stVector,p_stVector2);
			}
			else
			{
				p_stVector1 = &M_GetSetParam_stVertexValue(&stParam1);
			}

			switch(eOperatorId)
			{
			case eOperator_SetVectorX :
				MTH3D_M_vSetXofVector(p_stVector,xReal);
				break;

			case eOperator_SetVectorY :
				MTH3D_M_vSetYofVector(p_stVector,xReal);
				break;

			case eOperator_SetVectorZ :
				MTH3D_M_vSetZofVector(p_stVector,xReal);
				break;

			case eOperator_MulAffect:
				if (!ucXYZflag)
				{
					MTH3D_M_vMulScalarVector(p_stVector, xReal, p_stVector2);
				}
				else
				{
					MTH3D_M_vCopyVector(p_stVector,p_stVector2);
					switch ( ucXYZflag )
					{
					case 1:
						xReal = MTH3D_M_xGetXofVector(p_stVector1);
						MTH3D_M_vSetXofVector(p_stVector,MTH_M_xMul(MTH3D_M_xGetXofVector(p_stVector2),xReal));
						break;

					case 2:
						xReal = MTH3D_M_xGetYofVector(p_stVector1);
						MTH3D_M_vSetYofVector(p_stVector,MTH_M_xMul(MTH3D_M_xGetYofVector(p_stVector2),xReal));
						break;

					case 3:
						xReal = MTH3D_M_xGetZofVector(p_stVector1);
						MTH3D_M_vSetZofVector(p_stVector,MTH_M_xMul(MTH3D_M_xGetZofVector(p_stVector2),xReal));
						break;
					}
				}
				break;

			case eOperator_DivAffect:
				if ( !ucXYZflag )
				{
					MTH3D_M_vDivScalarVector(p_stVector,p_stVector2,xReal);
				}
				else
				{
					MTH3D_M_vCopyVector(p_stVector,p_stVector2);
					switch ( ucXYZflag )
					{
					case 1:
						xReal = MTH3D_M_xGetXofVector(p_stVector1);
						MTH3D_M_vSetXofVector(p_stVector,MTH_M_xDiv(MTH3D_M_xGetXofVector(p_stVector2),xReal));
						break;

					case 2:
						xReal = MTH3D_M_xGetYofVector(p_stVector1);
						MTH3D_M_vSetYofVector(p_stVector,MTH_M_xDiv(MTH3D_M_xGetYofVector(p_stVector2),xReal));
						break;

					case 3:
						xReal = MTH3D_M_xGetZofVector(p_stVector1);
						MTH3D_M_vSetZofVector(p_stVector,MTH_M_xDiv(MTH3D_M_xGetZofVector(p_stVector2),xReal));
						break;
					}
				}
				break;

			case eOperator_PlusAffect:
			case eOperator_PlusPlusAffect:
				MTH3D_M_vAddVector(p_stVector,p_stVector2,p_stVector1);
				break;

			case eOperator_MinusAffect:
			case eOperator_MinusMinusAffect:
				MTH3D_M_vSubVector(p_stVector,p_stVector2,p_stVector1);
				break;

			default:
				MTH3D_M_vNullVector(p_stVector);
				break;
			}
		}
		else
		{

			unsigned char ucIsThereFloat = fn_ucAreThereFloatIfYesConvertThem(&stParam1,&stParam2);

			M_Full_GetSetParam_Integer(p_stValue,0);

			switch(eOperatorId)
			{
			case eOperator_PlusAffect:
			case eOperator_PlusPlusAffect:
				M_Operator_Arith(ucIsThereFloat,Add,&stParam2,&stParam1,p_stValue);
				break;

			case eOperator_MinusAffect:
			case eOperator_MinusMinusAffect:
				M_Operator_Arith(ucIsThereFloat,Sub,&stParam2,&stParam1,p_stValue);
				break;

			case eOperator_MulAffect:
				M_Operator_Arith(ucIsThereFloat,Mul,&stParam2,&stParam1,p_stValue);
				break;
			case eOperator_DivAffect:
				if
				(
					((ucIsThereFloat) && (MTH_M_bDifferentWithEpsilon(M_GetSetParam_xValue(&stParam1),MTH_C_ZERO,1.17549505e-38f)))
					||
					((!ucIsThereFloat) && ( M_GetSetParam_lValue(&stParam1) != 0))
				)
				{
				 	M_Operator_Arith(ucIsThereFloat,Div,&stParam2,&stParam1,p_stValue);
				}
				break;

			default:
				break;
			}
		}
  }

	fn_vSetFieldOrDsgVarForAffectOperator(hSuperObjPerso,eTypeInterpret,ucVarId,ucIndex,eFieldId,p_stValue);

  M_Full_GetSetParam_ActionReturn(p_stValue,C_ACTION_ENGINE_CONTINUE);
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
