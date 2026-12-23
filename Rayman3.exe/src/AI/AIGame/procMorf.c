#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "MOR.h"
#include "PO.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"

#define __FATAL_ERR_AI__
#define __WARNING_ERR_AI__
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
#endif
		E_uwAIErrNumber
} e_uwAIErrNumber;
#define M_AIWarningErrorAndNeverStopForDebug(ErrorNum, ucOpenInfoWindow, szMytxt)\
 \
{ \
 if (ErrorNum > E_uwAIStartOfWarning) \
 { \
    Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, ErrorNum, C_lErmNoDebugData, ucOpenInfoWindow, C_ucNeverStopForDebug, szMytxt);\
	Erm_M_ClearLastError(C_ucErmDefaultChannel);\
 } \
 else \
 { \
    M_AIFatalError(E_uwAIFatalNotAFatalError);\
 } \
}
#define M_AIFatalError(FatalErrorNum) M_AIFatalErrorMsg(FatalErrorNum,NULL)
#define M_AIFatalErrorMsg(FatalErrorNum,szMsg) fn_vOnAIErm_M_UpdateLastError(FatalErrorNum,szMsg)

struct tdstNodeInterpret_* fn_p_stPrepareMorph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue[5];
    float xStart;
    float xEnd;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    short xEndIndexInObjectTable;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[2]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[3]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[4]);

    xEndIndexInObjectTable = stValue[1].uDummy.uParam.wValue;

    xStart = 0.0f;
    xEnd = 1.0f;

    if (MOR_fn_xPrepareMorph(p_SuperObjPerso, stValue[0].uDummy.uParam.wValue, &xEndIndexInObjectTable, 1, stValue[2].uDummy.uParam.lValue, &xStart, &xEnd, stValue[3].uDummy.uParam.cValue, stValue[4].uDummy.uParam.wValue) == -1)
    {
        Erm_fn_v_UpdateLastError(0x43, g_ucAIModuleId, 0, 0x4D, -1, 0xFF, 0, "Morphing requires two objects with the same number of points"); Erm_fn_ClearLastError(0);
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stStopMorph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstMorphChannelList_* p_stMorph_Next;
    struct tdstMorphChannelList_* p_stMorph;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcId;
    struct tdstGetSetParam_ stValue;

    eProcId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcId)
    {

    case eProc_StopMorph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

        MOR_fn_xStopMorph(p_SuperObjPerso, stValue.uDummy.uParam.wValue);

        break;

    case eProc_StopAllMorph:
        for (p_stMorph = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList->hFirstElementDyn, p_stMorph_Next = p_stMorph ? p_stMorph->hNextBrotherDyn : NULL; p_stMorph; p_stMorph = p_stMorph_Next, p_stMorph_Next = p_stMorph ? p_stMorph->hNextBrotherDyn : NULL)
        {
            MOR_fn_xStopMorph(p_SuperObjPerso, p_stMorph->uwChannelNumber);
        }
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsMorphing(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stValue;
    enum tdeCondId_ eCondId = (p_stTree - 1)->uDummy.uId.eCondId;

    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    *p_lValue = (long)MOR_fn_bIsChannelMorphed(p_SuperObjPerso, stValue.uDummy.uParam.wValue);

    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stMorphing(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_       stValue[4];
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    long                  xStartIndexInObjectTable, xChannelIndex;
    ACP_tdxIndex          xEndIndexInObjectTable;
    MTH_tdxReal           xRatio;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[2]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[3]);
    xStartIndexInObjectTable = M_GetSetParam_lValue(&stValue[0]) - 1;
    xEndIndexInObjectTable   = M_GetSetParam_lValue(&stValue[1]);
    xRatio                   = M_GetSetParam_lValue(&stValue[2]);
    xChannelIndex            = M_GetSetParam_lModuleValue(&stValue[3]);

    xEndIndexInObjectTable = xEndIndexInObjectTable - 1;
    xRatio = xRatio / 100.0f;
    if (!PLA_bCheckDistForMorph(p_SuperObjPerso))
        MOR_fn_xStopMorph(p_SuperObjPerso, xChannelIndex);

    if (MOR_fn_xMorphing(p_SuperObjPerso, xStartIndexInObjectTable, &xEndIndexInObjectTable,
                         1, &xRatio, xChannelIndex, 2) == -1)
    {
        M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningScriptError, C_ucErmOpenInfoWindow,
                                             "Morphing requires two objects with the same number of points");
    }
    return p_stTree;
}
