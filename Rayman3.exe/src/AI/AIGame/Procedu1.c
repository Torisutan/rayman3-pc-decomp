#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "FMN.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "SPO.h"
#include "SVG.h"
#include "TXT.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"
#include "GLI/Specif/InitRast.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

#define AI_M_SetOption(_ulFlags, _ulMask) \
    { \
        unsigned int _ulResult; \
        if (stValue.uDummy.uParam.lValue ? 1 : 0) _ulResult = (_ulFlags |= (_ulMask)); \
        else _ulResult = (_ulFlags &= ~(_ulMask)); \
        _ulFlags = _ulResult; \
    }

unsigned short AI_gs_uwNbrBatchOrder;

struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20];

union AI_tduFloatBits_ { float f; unsigned int u; };

void AI_vProcessSetPersoWithPerso(struct AI_tdstBatchOrder_* p_stBatchOrder);

__inline float AI_xSquareNorm(float _xX, float _xY, float _xZ)
{
    float _xResult;
    _xResult = _xX * _xX + _xY * _xY + _xZ * _xZ;
    return _xResult;
}

__inline unsigned char AI_M_bDynamicsIsBase(struct DNM_stDynamics* _p_stDynamic)
{
    int _bResult = _p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard != 0;
    if (_bResult) _bResult = DNM_fn_eIdentityCardGetType((void*)_p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard) == 1;
    return (unsigned char)_bResult;
}

__inline float AI_xSign(float _xValue)
{
    union AI_tduFloatBits_ uValue;
    union AI_tduFloatBits_ uSign;
    uValue.f = _xValue;
    if ((uValue.u & 0x7FFFFFFF) == 0)
        return 0.0f;
    uSign.u = uValue.u;
    uSign.u &= 0x80000000;
    uSign.u |= 0x3F800000;
    return uSign.f;
}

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
    xR = (float)stParam.uDummy.uParam.lValue / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xG = (float)stParam.uDummy.uParam.lValue / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    TXT_ChangeDefaultColor(xR, xG, (float)stParam.uDummy.uParam.lValue / 255.0f);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIntToText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    char* pszString;
    struct tdstGetSetParam_ stParam;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pszString = fn_szGetStringFromTextOrStringParam(&stParam);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    itoa(lValue, pszString, 10);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stRealToText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    long lPrecision;
    float xValue;
    struct tdstGetSetParam_ stParam;
    char* pszString;
    char cFormater[32];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pszString = fn_szGetStringFromTextOrStringParam(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xValue = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lPrecision = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;
    sprintf(cFormater, "%%.%uf", lPrecision);
    sprintf(pszString, cFormater, xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCollideCommunicationProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct tdstEngineObject_* p_stEngineObject;
    struct tdstCollSet_* hCollSet;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    unsigned char ucPriority;
    short wIndex;
    wIndex = -1;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stEngineObject = (struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter;
    hCollSet = p_stEngineObject->h_CollSet;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPriority = stParam.uDummy.uParam.ucValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_SetColliderType:
        break;
    case eProc_SetColliderActor:
    case eProc_SetColliderVector:
    case eProc_SetColliderReal:
        wIndex = (short)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        return p_stTree;
    }
    if (hCollSet) {
    if (ucPriority >= fn_ucCollSetGetColliderPriority(hCollSet)) {
    fn_vCollSetSetColliderPriority(hCollSet, ucPriority);
    switch ((int)eProcedureId) {
    case eProc_SetColliderType:
        fn_vCollSetSetColliderType(hCollSet, stParam.uDummy.uParam.ucValue);
        break;
    case eProc_SetColliderActor:
        fn_vCollSetSetColliderActor(hCollSet, wIndex, stParam.uDummy.uParam.lValue ? fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame) : 0);
        break;
    case eProc_SetColliderVector:
        fn_vCollSetSetColliderVector(hCollSet, wIndex, &stParam.uDummy.uParam.stVectorValue);
        break;
    case eProc_SetColliderReal:
        fn_vCollSetSetColliderReal(hCollSet, wIndex, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    }
    }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCollideReinitCommunicationProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct tdstCollSet_* hCollSet;
    short wIndex;
    struct MTH3D_tdstVector_ stV;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hCollSet = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_CollSet;
    fn_vCollSetSetColliderType(hCollSet, 0);
    fn_vCollSetSetColliderPriority(hCollSet, 0);
    for (wIndex = 0; wIndex < 2; wIndex++)
        fn_vCollSetSetColliderActor(hCollSet, wIndex, 0);
    for (wIndex = 0; wIndex < 2; wIndex++) {
        stV.xX = 0.0f; stV.xY = 0.0f; stV.xZ = 0.0f;
        fn_vCollSetSetColliderVector(hCollSet, wIndex, &stV);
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
    for (uwCpt = 0; uwCpt < AI_gs_uwNbrBatchOrder; uwCpt++) {
        p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[uwCpt];
        switch (p_stBatchOrder->ucBatchOrderType) {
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

void AI_vProcessSetPersoWithPerso(struct AI_tdstBatchOrder_* p_stBatchOrder)
{
    struct HIE_tdstSuperObject_* hRefSPO;
    struct HIE_tdstSuperObject_* hPersoToMove;
    struct HIE_tdstSuperObject_* hChild;
    struct tdstDynam_* h_Dynam;
    struct MAT_tdstTransformation_* hGlobalMatrix;
    hRefSPO = p_stBatchOrder->u.SetPersoAtModPos.hRefPerso;
    if (hRefSPO == NULL)
        return;
    hPersoToMove = p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove;
    HIE_fn_vUpdateGlobalMatrix(hRefSPO);
    if (hPersoToMove->hFatherDyn != NULL)
        HIE_fn_vUpdateGlobalMatrix(hPersoToMove->hFatherDyn);
    h_Dynam = ((struct tdstEngineObject_*)hPersoToMove->hLinkedObject.p_stCharacter)->h_Dynam;
    hGlobalMatrix = hPersoToMove->hGlobalMatrix;
    *hGlobalMatrix = *hRefSPO->hGlobalMatrix;
    if (h_Dynam != NULL && fn_p_stDynamGetDynamics(h_Dynam) != NULL)
        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(h_Dynam), hGlobalMatrix);
    if (hPersoToMove->hFatherDyn != NULL)
        HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
    for (hChild = hPersoToMove->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        HIE_fn_vInvalidateHierarchy(hChild);
    }
    HIE_fn_vRefreshHierarchy(hPersoToMove);
}

struct tdstNodeInterpret_* fn_p_stOptionChangerProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    char* p_szString;
    struct IPT_tdstEntryElement_* IPT_xHandle;
    unsigned char ucWhichTest;
    struct IPT_tdstEntryElement_* IPT_xHandleToChange;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch ((int)eProcedureId) {
    case eProc_OptionGetCurrentKeyValue:
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        strcpy(p_szString, IPT_fn_szGetStringOf((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue));
        break;
    case eProc_OptionChangeKeyValue:
        IPT_xHandle = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucWhichTest = stParam.uDummy.uParam.ucValue;
        IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        while (!IPT_fn_bChangeIPTValue(IPT_xHandle, ucWhichTest))
            IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        break;
    case eProc_OptionResetKeyValueToDefault:
        IPT_fn_vResetIPTValueToDefault((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue);
        break;
    case eProc_OptionConfigureKey:
        IPT_xHandleToChange = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_bModifyIPTAction(IPT_xHandleToChange, (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue);
        break;
    case eProc_OptionChangeActionKey:
        IPT_fn_bChangeIPTValue((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue, 1);
        break;
    case eProc_OptionChangeDetailsValue:
        fn_vChangeDetailsValue(stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeScreen(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned int ulMode;
    int lVal1;
    int lVal2;
    int lVal3;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    unsigned int ulChangeScreenPositionInPercent = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulMode = stParam.uDummy.uParam.lValue;
    switch ((int)eProcedureId) {
    case eProc_ChangeScreenClip:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal2 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal3 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewPortPercent(0, ulMode, 2, 0, 0, lVal1, lVal2, lVal3, stParam.uDummy.uParam.lValue, 0, 0);
        break;
    case eProc_ChangeScreenSize:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal2 = stParam.uDummy.uParam.lValue;
        if (lVal1 < 0) lVal1 = 0;
        if (lVal1 > 100) lVal1 = 100;
        if (lVal2 < 0) lVal2 = 0;
        if (lVal2 > 100) lVal2 = 100;
        fn_vChangeViewPortPercent(0, ulMode, 1, lVal1, lVal2, 0, 0, 0, 0, 0, 0);
        break;
    case eProc_ChangeScreenPosPercent:
        ulChangeScreenPositionInPercent = 1;
    case eProc_ChangeScreenPos:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewPortPercent(0, ulMode, ulChangeScreenPositionInPercent + 3, 0, 0, 0, 0, 0, 0, lVal1 * 10, stParam.uDummy.uParam.lValue * 10);
        break;
    case eProc_ChangeScreenPosPerThousand:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewPortPercent(0, ulMode, 3, 0, 0, 0, 0, 0, 0, lVal1, stParam.uDummy.uParam.lValue);
        break;
    case eProc_ChangeScreenRatio:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewportRatio(0, ulMode, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeGameMaterialZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    int lZoneNumber;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPerso = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_ChangeGameMaterialZDE:
        fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x28, 0);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicOption(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (h_Dynam == 0) return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (pstDynamic == 0) return p_stTree;
    switch ((int)eProcedureId) {
    case eProc_SetMechanicAnimation:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x1);
        break;
    case eProc_SetMechanicCollide:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x2);
        if (stValue.uDummy.uParam.lValue) {
            MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stCollisionTranslation, &pstDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
        }
        break;
    case eProc_SetMechanicGravity:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x4);
        break;
    case eProc_SetMechanicTilt:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x8);
        break;
    case eProc_SetMechanicGi:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x10);
        break;
    case eProc_SetMechanicClimb:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x40);
        break;
    case eProc_SetMechanicOnGround:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x20);
        break;
    case eProc_SetMechanicSpider:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x100);
        break;
    case eProc_SetMechanicShoot:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x200);
        break;
    case eProc_SetMechanicSwim:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x100000);
        break;
    case eProc_SetMechanicNeverFall:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x200000);
        break;
    case eProc_SetMechanicCollisionControl:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x80);
        break;
    case eProc_SetMechanicKeepSpeedZ:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x100);
        break;
    case eProc_SetMechanicSpeedLimit:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x200);
        break;
    case eProc_SetMechanicInertia:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x400);
        break;
    case eProc_SetMechanicStream:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x800);
        break;
    case eProc_SetMechanicStickOnPlatform:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x1000);
        break;
    case eProc_SetMechanicScale:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x2000);
        break;
    case eProc_SetMechanicNewMechanic:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x4000000);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeLigthIntensity(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct tdstMSLight_* h_MSLight;
    float xR;
    float xG;
    float xB;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    h_MSLight = (stParam.uDummy.uParam.p_stEngObjValue)->h_MSLight;
    if (!h_MSLight)
        return p_stTree;
    if (eProcedureId == eProc_ChangeLightIntensity) {
        float xFactor;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xR = stParam.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xG = stParam.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xB = stParam.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xFactor = stParam.uDummy.uParam.xValue;
        fn_vMSLightSetColorRGBA(h_MSLight, xR * xFactor, xG * xFactor, xB * xFactor, 0.0f);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanic3RealParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    float xValue1;
    float xValue2;
    float xValue3;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue1 = stValue.uDummy.uParam.xValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue2 = stValue.uDummy.uParam.xValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue3 = stValue.uDummy.uParam.xValue;
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return p_stTree;
    switch (eProcedureId) {
    case eProc_SetMechanicInertiaXYZ:
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_xInertiaX = xValue1;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_xInertiaY = xValue2;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_xInertiaZ = xValue3;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicSpeedVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct MTH3D_tdstVector_* p_stVector;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    p_stVector = &stValue.uDummy.uParam.stVectorValue;
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (h_Dynam == 0) return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (pstDynamic == 0) return p_stTree;
    switch ((int)eProcedureId) {
    case eProc_ProposeSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed, p_stVector);
        break;
    case eProc_ImposeSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed, p_stVector);
        break;
    case eProc_AddSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed, p_stVector);
        break;
    case eProc_ProposeAbsoluteSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed, p_stVector);
        break;
    case eProc_ImposeAbsoluteSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed, p_stVector);
        break;
    case eProc_AddAbsoluteSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed, p_stVector);
        break;
    case eProc_MoveLimit:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit, p_stVector);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicSpeedReal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    float xValueX;
    float xValueY;
    float xValueZ;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (h_Dynam == 0) return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (pstDynamic == 0) return p_stTree;
    switch ((int)eProcedureId) {
    case eProc_ImposeSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        break;
    case eProc_ImposeSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueX;
        break;
    case eProc_ImposeSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueX;
        break;
    case eProc_ImposeSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        break;
    case eProc_ImposeSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueZ;
        break;
    case eProc_ProposeSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        break;
    case eProc_ProposeSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueX;
        break;
    case eProc_ProposeSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueX;
        break;
    case eProc_ProposeSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        break;
    case eProc_ProposeSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueZ;
        break;
    case eProc_ImposeAbsoluteSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        break;
    case eProc_ImposeAbsoluteSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueX;
        break;
    case eProc_ImposeAbsoluteSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueX;
        break;
    case eProc_ImposeAbsoluteSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        break;
    case eProc_ImposeAbsoluteSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueZ;
        break;
    case eProc_ProposeAbsoluteSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        break;
    case eProc_ProposeAbsoluteSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueX;
        break;
    case eProc_ProposeAbsoluteSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueX;
        break;
    case eProc_ProposeAbsoluteSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        break;
    case eProc_ProposeAbsoluteSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueZ;
        break;
    case eProc_AddSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xX = xValueX;
        break;
    case eProc_AddSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xY = xValueX;
        break;
    case eProc_AddSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xZ = xValueX;
        break;
    case eProc_AddSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xY = xValueY;
        break;
    case eProc_AddSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xZ = xValueZ;
        break;
    case eProc_AddAbsoluteSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        break;
    case eProc_AddAbsoluteSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueX;
        break;
    case eProc_AddAbsoluteSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueX;
        break;
    case eProc_AddAbsoluteSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        break;
    case eProc_AddAbsoluteSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueZ;
        break;
    case eProc_MoveLimitX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xX = xValueX;
        break;
    case eProc_MoveLimitY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xY = xValueX;
        break;
    case eProc_MoveLimitXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xX = xValueX;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xY = xValueY;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xZ = xValueZ;
        break;
    case eProc_MoveLimitZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xZ = xValueX;
        break;
    case eProc_StopMoveLimitX:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000000);
        break;
    case eProc_StopMoveLimitY:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000000);
        break;
    case eProc_StopMoveLimitZ:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000000);
        break;
    case eProc_StopMoveLimitXYZ:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000000);
        break;
    case eProc_MecSetHangingOff:
        pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags &= ~0x400000);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_SPO_p_stChangeFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hSPO;
    struct HIE_tdstSuperObject_* param0;
    int lFlag;
    int lSet;
    unsigned int ulFlags;
    unsigned int ulMask;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hSPO = stValue.uDummy.uParam.hSuperObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lFlag = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lSet = stValue.uDummy.uParam.lValue;
    switch (eProcedureId) {
    case eProc_SPO_ChangeFlagRecursively:
        param0 = hSPO->hFirstElementDyn;
        if (param0) {
            ulMask = 1 << lFlag;
            do {
                ulFlags = param0->ulFlags;
                if (lSet)
                    ulFlags |= ulMask;
                else
                    ulFlags &= ~ulMask;
                param0->ulFlags = ulFlags;
                param0 = param0->hNextBrotherDyn;
            } while (param0);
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

struct tdstNodeInterpret_* fn_p_PlatformLink(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* hPlatform;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return p_stTree;
    switch (eProcedureId) {
    case eProc_SetPlatformLink:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        hPlatform = fn_h_StandardGameGetSuperObject((stValue.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
        MEC_fn_vForcePlatformLink(pstDynamic, hNewSuperObjPerso, hPlatform);
        break;
    case eProc_FreePlatformLink:
        MEC_fn_vFreePlatformLink(pstDynamic, hNewSuperObjPerso);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stResetLastCollisionActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct DNM_stReport* p_stDynamReport;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eProcedureId) {
    case eProc_ResetLastCollisionActor:
        if (((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_StandardGame)
            fn_vSuperObjectSetLastCollidedCharacter(hNewSuperObjPerso, 0);
        break;
    case eProc_ClearCollisionReport:
        p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
        if (p_stDynamReport)
            p_stDynamReport->m_ulCurrSurfaceState = 0;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetComputationFrequency(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    unsigned char ucFrequency;
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucFrequency = stParam.uDummy.uParam.ucValue;
    switch (eProcedureId) {
    case eProc_SetBrainComputeFrequency:
        fn_v3dDataSetBrainComputationFrequency(((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_3dData, ucFrequency);
        break;
    case eProc_SetCollComputeFrequency:
        fn_vCollSetSetCollComputeFrequency(((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_CollSet, ucFrequency);
        break;
    case eProc_SetLightComputeFrequency:
        fn_v3dDataSetLightComputationFrequency(((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_3dData, ucFrequency);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x28, 0);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stActivationZDR(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    unsigned int ulFlags;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if (stParam.uDummy.uParam.lValue)
    { ulFlags = hPerso->ulFlags; hPerso->ulFlags = ulFlags & ~1; }
    else
    { ulFlags = hPerso->ulFlags; hPerso->ulFlags = ulFlags | 1; }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_LinkControl(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics* pstDynamic;
    unsigned char bValue;
    unsigned int ulFlags;
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    bValue = stParam.uDummy.uParam.ucValue;
    h_Dynam = ((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return p_stTree;
    if (bValue)
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags = pstDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x40000000;
    else
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags = pstDynamic->m_tdstDynamicsBaseBlock.ulFlags & ~0x40000000;
    pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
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
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyUp = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyDown = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyLeft = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyRight = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyboardAxesForPadNumber(ucPadNumber, hKeyLeft, hKeyRight, hKeyUp, hKeyDown, (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInitKeyBoardPadButton(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    unsigned char ucButtonNumber;
    struct IPT_tdstEntryElement_* hPadButton;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucButtonNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucButtonNumber > 16) ucButtonNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPadButton = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyAndPadButtonForPadNumber(ucPadNumber, ucButtonNumber, hPadButton, stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCenterPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    struct IPT_tdstEntryElement_* hJoystickAxeX;
    struct IPT_tdstEntryElement_* hJoystickAxeY;
    signed char cJoystickXmin;
    signed char cJoystickXmax;
    signed char cJoystickYmin;
    signed char cJoystickYmax;
    signed char cJoystickXcenter;
    signed char cJoystickYcenter;
    int lX;
    int lY;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
    IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
    IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
    lX = hJoystickAxeX ? MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX)) : 0;
    lY = hJoystickAxeY ? MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY)) : 0;
    cJoystickXcenter = (signed char)lX;
    cJoystickYcenter = (signed char)lY;
    if (cJoystickXcenter >= cJoystickXmax) cJoystickXmax = cJoystickXcenter + 1;
    if (cJoystickXcenter <= cJoystickXmin) cJoystickXmin = cJoystickXcenter - 1;
    if (cJoystickYcenter >= cJoystickYmax) cJoystickYmax = cJoystickYcenter + 1;
    if (cJoystickYcenter <= cJoystickYmin) cJoystickYmin = cJoystickYcenter - 1;
    IPT_fn_vSetCenterForPadNumber(ucPadNumber, cJoystickXcenter, cJoystickYcenter);
    IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
    IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_InputProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct IPT_tdstEntryElement_* IPT_xHandle;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_PAD2_SetLongDescValue:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_xHandle = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vSetUniqueValueForHandle(IPT_xHandle, stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_PAD2_Procedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    unsigned char ucPadNumber;
    struct MTH3D_tdstVector_ stVector = { 0.0f, 0.0f, 0.0f };
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)stParam.uDummy.uParam.lValue;
    if (ucPadNumber > 15) ucPadNumber = 0;
    switch ((int)eProcedureId) {
    case eProc_PAD2_SetGlobalVector:
        MTH3D_M_vCopyVector(&stVector, &stParam.uDummy.uParam.stVectorValue);
        IPT_fn_vSetGlobalVectorForPadNumber(ucPadNumber, &stVector);
        break;
    case eProc_PAD2_SetHorizontalAxis:
        IPT_fn_vSetHAxisForPadNumber(ucPadNumber, (short)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetVerticalAxis:
        IPT_fn_vSetVAxisForPadNumber(ucPadNumber, (short)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetAnalogForce:
        IPT_fn_vSetAnalogForceForPadNumber(ucPadNumber, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetTrueAnalogForce:
        IPT_fn_vSetTrueAnalogForceForPadNumber(ucPadNumber, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetRotationAngle:
        IPT_fn_vSetRotationAngleForPadNumber(ucPadNumber, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetPadSector:
        IPT_fn_vSetSectorForPadNumber(ucPadNumber, stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSelectDriver(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stSelectResolution(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stChangeBrightness(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    GLI_fn_vSetBrightness(stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetVideoOptions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stSHWSetShadowMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    struct tdstNodeInterpret_* p_stResult;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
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
        fn_vOnAIErm_M_UpdateLastError(0x27, 0);
        return p_stTree;
    }
    return p_stResult;
}
