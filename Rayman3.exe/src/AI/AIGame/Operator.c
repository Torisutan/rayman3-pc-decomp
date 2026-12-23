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
typedef enum e_uwAIErrNumber_{
	E_uwAIFatalErr = 0,
#ifdef __FATAL_ERR_AI__
		E_uwAIFatalNotAFatalError,
		E_uwAIFatalTooMuchCond,
		E_uwAIFatalTooMuchAction,
		E_uwAIFatalTooMuchParamCond,
		E_uwAIFatalTooMuchParamAction,
		E_uwAIFatalNoEltInStackCond,
		E_uwAIFatalTooMuchEltInStackCond,
		E_uwAIFatalWrongParamCond,
		E_uwAIFatalWrongParamAction,
		E_uwAIFatalNotValidField,
		E_uwAIFatalInvalidAction,
		E_uwAIFatalFailedAllocationMem,
		E_uwAIFatalWrongTypeVar,
		E_uwAIFatalPersoListFull,
		E_uwAIFatalPbPersoListInsert,
		E_uwAIFatalPbDeleteInPersoList,
		E_uwAIFatalUnknownFieldName,
		E_uwAIFatalUnknownFunc,
		E_uwAIFatalUnknownProcedure,
		E_uwAIFatalUnknownCond,
		E_uwAIFatalNotValidPriority,
		E_uwAIFatalUnknownKeyWord,
		E_uwAIFatalTooMuchNode,
		E_uwAIActionTableTooSmall,
		E_uwAIBadLeftInAffectation,
		E_uwAIFatalBadComportNumber,
		E_uwAIFatalBadNodeNumber,
		E_uwAIFatalBadRuleNumber,
		E_uwAIFatalNodeNotInRule,
		E_uwAIFatalRuleNotInComport,
		E_uwAIFatalComportNotInIntelligence,
		E_uwAIFatalCantFindPerso,
		E_uwAIFatalUnknownNode,
		E_uwAIFatalInvalidAccessToField,
		E_uwAIFatalInvalidAccessToDsgVar,
		E_uwAIFatalInvalidAccessToFieldOrDsgVar,
		E_uwAIFatalNotAGoodAction,
		E_uwAIFatalWrongTypeParamAction,
		E_uwAIFatalNotValidFunction,
		E_uwAIFatalNotValidProcedure,
		E_uwAIFatalNotValidDsgVarId,
		E_uwAIFatalNotValidOperator,
		E_uwAIFatalNotValidCondition,
		E_uwAIFatalUnknownOperator,
		E_uwAIFatalInvalidParameter,
		E_uwAIFatalInvalidWPValue,
		E_uwAIFatalArrayAlreadyFull,
		E_uwAIFatalArrayEmpty,
		E_uwAIFatalAssertionFailure,
		E_uwAIFatalTypeLinkInvalid,
		E_uwAIFatalDynTypeLinkInvalid,
		E_uwAIFatalWayPositionInvalid,
		E_uwAIFatalWayFirstLinkMustBeLine,
		E_uwAIFatalNullVectorNotAllowed,
		E_uwAIFatalBadEntryAIModel,
		E_uwAIWrongOperatorInLeftAffect,
		E_uwAIDivisionByZero,
		E_uwAIFatalUnknown_42,
		E_uwAIFatalNoDynamics,
		E_uwAIFatalUnknownButton,
		E_uwAIFatalReferenceNotLoaded,
		E_uwAIFatalScriptError,
		E_uwAIFatalNotMSCamera,
		E_uwAIFatalInvalidUseOfUltraOperator,
		E_uwAIFatalInvalidModelCast,
		E_uwAIFatalInvalidDsgvarSaveType,
#endif
		E_uwAIStartOfWarning,
#ifdef __WARNING_ERR_AI__
		E_uwAIWarningCanNotFree,
		E_uwAIWarningTruncateAffectation,
		E_uwAIWarningBadType,
		E_uwAIWarningChangeToCurrentComport,
        E_uwAIWarningCycleComport,
		E_uwAIWarningArrayCyclingComportTooSmall,
		E_uwAIWarningExecuteActionInt,
		E_uwAIWarningComportOfAnotherPerso,
	    E_uwAIDebugDynamicAllocation,
		E_uwAIWarningScriptError,
		E_uwAIWarningEngineGoto,
		E_uwAIWarningChannelNotControlled,
#if defined(ACTIVE_EDITOR)
		E_uwAIWarningUnknownCond,
		E_uwAIWarningUnknownFieldName,
		E_uwAIWarningUnknownOperator,
		E_uwAIWarningUnknownFunc,
	    E_uwAIWarningUnknownProcedure,
		E_uwAIWarningUnknownKeyWord,
		E_uwAIWarningInvalidAction,
		E_uwAIWarningUnknownNode,
		E_uwAIWarningReferenceNotLoaded,
		E_uwAIWarningWrongParamAction,
		E_uwAIWarningInvalidUseOfUltraOperator,
		E_uwAIWarningWrongTypeVar,
#endif
#endif
		E_uwAIErrNumber
} e_uwAIErrNumber;
#define M_AIFatalError(FatalErrorNum) M_AIFatalErrorMsg(FatalErrorNum,NULL)
#define M_AIFatalErrorMsg(FatalErrorNum,szMsg) fn_vOnAIErm_M_UpdateLastError(FatalErrorNum,szMsg)
void __cdecl fn_vOperatorGetField(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stValue);

typedef struct tdstBrain_* MS_tdxHandleToBrain;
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

struct tdstNodeInterpret_* fn_p_stModelCastOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hSuperObjPersoToCast;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &hSuperObjPersoToCast);

    p_stValue->uDummy.uParam.p_stEngObjValue = hSuperObjPersoToCast == 0 ? 0 : (hSuperObjPersoToCast->ulTypeOfLinkedObject != 2 ? 0 : hSuperObjPersoToCast->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
    return p_stTree;
}
