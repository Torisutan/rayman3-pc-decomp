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
