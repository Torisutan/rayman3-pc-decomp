#include "AI.h"

#include "GAM.h"
#include "SPO.h"

#include "TXT.h"
#include "IPT.h"

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

typedef struct tdstCollSet_* MS_tdxHandleToCollSet;
struct AI_tdstBatchOrder_
{
	union
	{
		struct
		{
			struct HIE_tdstSuperObject_ *hPersoToMove;
			struct HIE_tdstSuperObject_ *hRefPerso;
			unsigned char ucRefChannel;
			struct MTH3D_tdstVector_ stShift;
		} SetPersoAtModPos;
		struct
		{
			struct HIE_tdstSuperObject_ *hPerso;
			struct MTH3D_tdstVector_ stImposedAxis;
			struct MTH3D_tdstVector_ stProposedAxis;
			unsigned short uwMode;
			unsigned char bGlobalVectors;
		} SetPersoOrientation;
	} u;
	unsigned char ucBatchOrderType;
};
extern struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20];
extern unsigned short AI_gs_uwNbrBatchOrder;
void AI_vProcessSetPersoAtModulePosition(struct AI_tdstBatchOrder_* p_stBatchOrder);
void AI_vProcessSetPersoOrientation(struct AI_tdstBatchOrder_* p_stBatchOrder);
void AI_vProcessSetPersoWithPerso(struct AI_tdstBatchOrder_* p_stBatchOrder);

struct tdstNodeInterpret_* fn_p_stCustomValuesProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    short xIndex;
    float xValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eProcedureId) {
    case eProc_ChangeOneCustomFloat:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xValue = M_GetSetParam_xValue(&stParam);
        fn_vStandardGameSetCustomFloatSO(hNewSuperObjPerso, xIndex, xValue);
        break;
    case eProc_ChangeOneCustomLong:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vStandardGameSetCustomLongSO(hNewSuperObjPerso, xIndex, M_GetSetParam_lValue(&stParam));
        break;
    case eProc_ChangeOneCustomVector: {
            struct MTH3D_tdstVector_ stTmpVec;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stTmpVec = M_GetSetParam_stVectorValue(&stParam);
        fn_vStandardGameSetCustomVectorSO(hNewSuperObjPerso, xIndex, &stTmpVec);
        } break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeTextDefaultColor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    float xR;
    float xG;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xR = (float)M_GetSetParam_lValue(&stParam) / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xG = (float)M_GetSetParam_lValue(&stParam) / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    TXT_ChangeDefaultColor(xR, xG, (float)M_GetSetParam_lValue(&stParam) / 255.0f);
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stCollideReinitCommunicationProc(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso = p_SuperObjPerso;
	struct tdstCollSet_* hCollSet;
	short wIndex;
	struct MTH3D_tdstVector_ stVector;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hCollSet = M_GetMSHandle(hNewSuperObjPerso, CollSet);
	fn_vCollSetSetColliderType(hCollSet, 0);
	fn_vCollSetSetColliderPriority(hCollSet, 0);
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderActor(hCollSet, wIndex, NULL);
	for (wIndex = 0; wIndex < 2; wIndex++)
	{
		MTH3D_M_vNullVector(&stVector);
		fn_vCollSetSetColliderVector(hCollSet, wIndex, &stVector);
	}
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderReal(hCollSet, wIndex, 0.0f);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBatchSetPersoAtModulePosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.hRefPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    if (p_stBatchOrder->u.SetPersoAtModPos.hRefPerso == hNewSuperObjPerso)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel = M_GetSetParam_cValue(&stParam);
    if (p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel == 0xff)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.stShift = M_GetSetParam_stVectorValue(&stParam);
    p_stBatchOrder->ucBatchOrderType = 0;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBatchSetPersoOrientation(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->u.SetPersoOrientation.hPerso = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.bGlobalVectors = M_GetSetParam_cValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.stImposedAxis = M_GetSetParam_stVectorValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.stProposedAxis = M_GetSetParam_stVectorValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.uwMode = M_GetSetParam_uwValue(&stParam);
    p_stBatchOrder->ucBatchOrderType = 1;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBatchSynchroPersoWithPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.hRefPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel = 0xff;
    p_stBatchOrder->ucBatchOrderType = 2;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

void AI_vBatchProccessOrder(void)
{
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    unsigned short uwCpt;
    for (uwCpt = 0; uwCpt < AI_gs_uwNbrBatchOrder; uwCpt++)
    {
        p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[uwCpt];
        switch (p_stBatchOrder->ucBatchOrderType)
        {
        case 0:
            AI_vProcessSetPersoAtModulePosition(p_stBatchOrder);
            break;
        case 1:
            AI_vProcessSetPersoOrientation(p_stBatchOrder);
            break;
        case 2:
            AI_vProcessSetPersoWithPerso(p_stBatchOrder);
            break;
        }
    }
    AI_gs_uwNbrBatchOrder = 0;
}

struct tdstNodeInterpret_* fn_p_stChangeGameMaterialZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    int lZoneNumber;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_ChangeGameMaterialZDE:
        fn_hGetGeometricZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_SPO_p_stChangeFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hSPO;
    struct HIE_tdstSuperObject_* hSuperObject;
    int lFlag;
    int lSet;
    unsigned int ulFlags;
    unsigned int ulMask;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hSPO = M_GetSetParam_SuperObjectValue(&stValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lFlag = M_GetSetParam_lValue(&stValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lSet = M_GetSetParam_lValue(&stValue);
    switch (eProcedureId) {
    case eProc_SPO_ChangeFlagRecursively:
        hSuperObject = hSPO->hFirstElementDyn;
        if (hSuperObject) {
            ulMask = 1 << lFlag;
            do {
                ulFlags = hSuperObject->ulFlags;
                if (lSet)
                    ulFlags |= ulMask;
                else
                    ulFlags &= ~ulMask;
                hSuperObject->ulFlags = ulFlags;
                hSuperObject = hSuperObject->hNextBrotherDyn;
            } while (hSuperObject);
        }
    case eProc_SPO_ChangeFlag:
        ulFlags = hSPO->ulFlags;
        ulMask = 1 << lFlag;
        if (lSet)
            ulFlags |= ulMask;
        else
            ulFlags &= ~ulMask;
        hSPO->ulFlags = ulFlags;
        break;
    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInitKeyBoardDirections(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    struct IPT_tdstEntryElement_* hKeyUp;
    struct IPT_tdstEntryElement_* hKeyDown;
    struct IPT_tdstEntryElement_* hKeyLeft;
    struct IPT_tdstEntryElement_* hKeyRight;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyUp = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyDown = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyLeft = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyRight = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyboardAxesForPadNumber(ucPadNumber, hKeyLeft, hKeyRight, hKeyUp, hKeyDown, (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam));
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInitKeyBoardPadButton(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    unsigned char ucButtonNumber;
    struct IPT_tdstEntryElement_* hPadButton;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucButtonNumber = (unsigned char)((stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
    if (ucButtonNumber > 16) ucButtonNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPadButton = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyAndPadButtonForPadNumber(ucPadNumber, ucButtonNumber, hPadButton, M_GetSetParam_lValue(&stParam));
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_InputProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct IPT_tdstEntryElement_* IPT_xHandle;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    switch (eProcedureId) {
    case eProc_PAD2_SetLongDescValue:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_xHandle = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vSetUniqueValueForHandle(IPT_xHandle, M_GetSetParam_lValue(&stParam));
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSHWSetShadowMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    struct tdstNodeInterpret_* p_stResult;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    switch (eProcedureId) {
    case eProc_SetModifierModeNormal:
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeRGB:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return p_stTree;
    }
    return p_stResult;
}
