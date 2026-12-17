#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "ago.h"
#include "AIMacros.h"
#include "AI/AIBase/Specif/ActTable.h"

struct tdstTypeEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stEvalTypePtr)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, struct tdstGetSetParam_*);
};

struct tdstTypeEntry_ a_stTypeTable[44];

static __inline void fn_vSetScheduleFromActionTable(struct tdstIntelligence_* p_stIntelligence)
{
    unsigned char ucIndTabAction;

    ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, 0);
    if (ucIndTabAction < p_stIntelligence->p_stActionTable->ucNbEntries)
    {
        p_stIntelligence->p_stCurrentSchedule = fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);
        fn_vUnuseAllRulesFromSchedule(p_stIntelligence);
    }
}

static __inline unsigned char fn_ucGetActionReturn(unsigned char ucActionReturn, struct tdstNodeInterpret_* p_stTree, unsigned char ucDepthInit)
{
    if ((g_ucNewActionReturn & 0x20) != 0x20)
    {
        if (!g_ucUseDefaultActionReturn)
        {
            if (!((ucActionReturn & 4) == 4 && (unsigned char)(p_stTree->ucDepth == ucDepthInit)))
            {
                ucActionReturn &= 0x1c;
                ucActionReturn |= g_ucNewActionReturn;
            }
            g_ucNewActionReturn = 0x20;
            g_ucUseDefaultActionReturn = 1;
        }
        else
            g_ucUseDefaultActionReturn = 0;
    }
    return ucActionReturn;
}

static __inline struct tdstNodeInterpret_* fn_p_stSkipArgumentInline(struct tdstNodeInterpret_* p_stTree)
{
    unsigned char ucDepth;
    p_stTree++;
    ucDepth = (p_stTree - 1)->ucDepth;
    while (p_stTree->ucDepth > ucDepth && p_stTree->eType != 8) {
        p_stTree++;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalField(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned char bResult;
    bResult = fn_ucGetFieldValue(p_stTree->uDummy.uId.eFieldId, p_SuperObjPerso, p_stValue);
    if (!bResult)
        fn_vOnAIErm_M_UpdateLastError(10, 0);
    return ++p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstNodeInterpret_* p_stTreeInit;
    float x;
    float y;
    float z;

    p_stTreeInit = p_stTree;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTreeInit + 1, p_stValue);
    if (p_stValue->eType == E_vt_Float)
        x = *(float *)&p_stValue->uDummy.uParam.ulValue;
    else
        x = (float)*(int *)&p_stValue->uDummy.uParam.ulValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    if (p_stValue->eType == E_vt_Float)
        y = *(float *)&p_stValue->uDummy.uParam.ulValue;
    else
        y = (float)*(int *)&p_stValue->uDummy.uParam.ulValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    if (p_stValue->eType == E_vt_Float)
        z = *(float *)&p_stValue->uDummy.uParam.ulValue;
    else
        z = (float)*(int *)&p_stValue->uDummy.uParam.ulValue;

    ((float *)&p_stValue->uDummy.uParam)[0] = x;
    ((float *)&p_stValue->uDummy.uParam)[1] = y;
    ((float *)&p_stValue->uDummy.uParam)[2] = z;
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalConstantVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    ((int *)&p_stValue->uDummy.uParam)[0] = ((int *)p_stTree->uDummy.uParam.p_stVectorValue)[0];
    ((int *)&p_stValue->uDummy.uParam)[1] = ((int *)p_stTree->uDummy.uParam.p_stVectorValue)[1];
    ((int *)&p_stValue->uDummy.uParam)[2] = ((int *)p_stTree->uDummy.uParam.p_stVectorValue)[2];
    p_stValue->eType = E_vt_Vector;
    return ++p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalDsgVarId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_DsgVarId;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalFamilyRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hFamily = p_stTree->uDummy.uParam.hFamily;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Family;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalNULL(void* p_stContext, struct tdstNodeInterpret_* p_stTree)
{
    (void)p_stContext;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstNodeInterpret_* (*p_fn_p_stFunctionFunctionPtr)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, struct tdstGetSetParam_*);

    p_fn_p_stFunctionFunctionPtr = fn_p_fn_pGetFunctionFunctionPtr(p_stTree->uDummy.uId.eFuncId);
    return p_fn_p_stFunctionFunctionPtr(p_SuperObjPerso, p_stTree + 1, p_stValue);
}

void fn_vSetProcedureActionReturn(unsigned char ucActionReturn)
{
    ucProcedureActionReturn = ucActionReturn;
}

struct tdstNodeInterpret_* fn_p_stSwapNextParameter(struct tdstNodeInterpret_* p_stTree)
{
    unsigned char ucDepth;
    ucDepth = p_stTree->ucDepth;
    p_stTree++;
    while (p_stTree->ucDepth >= ucDepth && p_stTree->eType != 8) {
        p_stTree++;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSwapNextParameter2(struct tdstNodeInterpret_* p_stTree)
{
    unsigned char ucDepth;
    ucDepth = (p_stTree - 1)->ucDepth;
    while (p_stTree->ucDepth > ucDepth && p_stTree->eType != 8) {
        p_stTree++;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSkipThisArgument(struct tdstNodeInterpret_* p_stTree)
{
    unsigned char ucDepth;
    ucDepth = p_stTree->ucDepth;
    p_stTree++;
    while (p_stTree->ucDepth > ucDepth && p_stTree->eType != 8) {
        p_stTree++;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalTree(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return a_stTypeTable[p_stTree->eType].p_fn_p_stEvalTypePtr(p_SuperObjPerso, p_stTree, p_stValue);
}

unsigned char fn_ucIntelligenceScheduleEngine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstIntelligence_* p_stIntelligence)
{
    unsigned char ucReturn;
    struct tdstGetSetParam_ stValue;
    unsigned char ucIndTabAction;
    struct tdstNodeInterpret_* p_stTree;

    g_p_stIntelligence = (int)p_stIntelligence;
    ucIsInSchedule = 1;

    p_stTree = p_stIntelligence->p_stCurrentSchedule;

    if (p_stTree == NULL)
    {
        return 0x10;
    }

    g_ucNRule = 0;
    ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, 0);
    if (ucIndTabAction < p_stIntelligence->p_stActionTable->ucNbEntries)
    {
        p_stTree = fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);
    }

    if (p_stTree->eType == 8)
    {
        p_stTree = p_stIntelligence->p_stCurrentComport->p_stSchedule->p_stNodeInterpret;
    }

    p_stTree = fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, &stValue);
    ucReturn = stValue.uDummy.uParam.ucValue;

    if ((ucReturn & 8) != 8 && (ucReturn & 2) != 2)
    {
        p_stIntelligence->p_stCurrentSchedule = p_stTree;
    }

    return ucReturn;
}

struct tdstNodeInterpret_* fn_p_stEvalCineRef(void* p_stContext, struct tdstNodeInterpret_* p_stTree)
{
    (void)p_stContext;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    return p_stTree;
}
