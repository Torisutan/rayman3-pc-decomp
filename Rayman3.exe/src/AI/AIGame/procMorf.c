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
#include "SPO.h"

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

struct tdstNodeInterpret_* fn_p_stPrepareMorphMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    short xStartIndexInObjectTable;
    int iNbMillisecond;
    unsigned char ucMorphType;
    short xChannelIndex;
    short axEndIndexInObjectTable[10];
    float axStart[10];
    float axEnd[10];
    struct tdstGetSetParam_ stValue[4];
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    unsigned char iMaxArraySize;
    enum tdeProcedureId_ eProcedureId;
    short i;
    struct AI_tdstMind_* p_stMind;
    unsigned char ucArrayId_EndObject;
    unsigned char ucArrayId_Ratios;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stValue[0]);

    M_vEvalNextVarId(p_stMind, ucArrayId_EndObject);
    M_vEvalNextVarId(p_stMind, ucArrayId_Ratios);
    M_EvalNextParameter(&stValue[1]);
    M_EvalNextParameter(&stValue[2]);
    M_EvalNextParameter(&stValue[3]);

    xStartIndexInObjectTable = stValue[0].uDummy.uParam.wValue;
    iNbMillisecond = stValue[1].uDummy.uParam.lValue;
    ucMorphType = stValue[2].uDummy.uParam.ucValue;
    xChannelIndex = stValue[3].uDummy.uParam.wValue;

    iMaxArraySize = (unsigned char)(M_ARRAY_SIZE((struct tdstArray_ *)M_GetDsgVarAddr(p_stMind, ucArrayId_EndObject)));

    if (iMaxArraySize > 10)
    {
        iMaxArraySize = 10;
    }

    for (i = 0; i < iMaxArraySize; i++)
    {
        axStart[i] = 0.0f;

        if (fn_ucGetDsgVar(ucArrayId_EndObject, i, p_stMind, &stParam) == 1)
        {
            axEndIndexInObjectTable[i] = stParam.uDummy.uParam.wValue;
        }

        if (fn_ucGetDsgVar(ucArrayId_Ratios, i, p_stMind, &stParam) == 1)
        {
            axEnd[i] = 0.01f * stParam.uDummy.uParam.lValue;
        }
    }

    if (MOR_fn_xPrepareMorph(p_SuperObjPerso, xStartIndexInObjectTable, &axEndIndexInObjectTable[0], iMaxArraySize, iNbMillisecond, &axStart[0], &axEnd[0], ucMorphType, xChannelIndex) == -1)
    {
        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIWarningScriptError, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucNeverStopForDebug, "Multi target Morphing failed"); Erm_M_ClearLastError(C_ucErmDefaultChannel);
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

struct tdstNodeInterpret_* fn_p_stMorphingMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    short xStartIndexInObjectTable;
    short axEndIndexInObjectTable[10];
    float axRatio[10];
    short xChannelIndex;
    struct tdstGetSetParam_ stValue[2];
    unsigned char ucArrayId1;
    unsigned char ucArrayId2;
    unsigned char iMaxArraySize;
    unsigned char i;
    struct AI_tdstMind_* p_stMind1;
    struct AI_tdstMind_* p_stMind2;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    M_EvalNextParameter(&stValue[0]);
    M_vEvalNextVarId(p_stMind1, ucArrayId1);
    M_vEvalNextVarId(p_stMind2, ucArrayId2);
    M_EvalNextParameter(&stValue[1]);
    xStartIndexInObjectTable = (short)(stValue[0].uDummy.uParam.lValue - 1);
    xChannelIndex = stValue[1].uDummy.uParam.wValue;
    iMaxArraySize = (unsigned char)(M_ARRAY_SIZE((struct tdstArray_ *)M_GetDsgVarAddr(p_stMind1, ucArrayId1)));
    if (iMaxArraySize > 10)
        iMaxArraySize = 10;

    for (i = 0; i < iMaxArraySize; i++)
    {
        if (fn_ucGetDsgVar(ucArrayId1, i, p_stMind1, &stParam) == 1)
            axEndIndexInObjectTable[i] = (short)(stParam.uDummy.uParam.lValue - 1);
        if (fn_ucGetDsgVar(ucArrayId2, i, p_stMind2, &stParam) == 1)
            axRatio[i] = 0.01f * stParam.uDummy.uParam.lValue;
    }
    if (MOR_fn_xMorphing(p_SuperObjPerso, xStartIndexInObjectTable, &axEndIndexInObjectTable[0], iMaxArraySize, &axRatio[0], xChannelIndex, 2) == -1)
    {
        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIWarningScriptError, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucNeverStopForDebug, "Morphing requires objects with the same number of points"); Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }
    return p_stTree;
}
