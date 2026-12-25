#ifndef __AI_AIBASE_STRINTEL_H__
#define __AI_AIBASE_STRINTEL_H__

#include "AI/AIBase/GSParam.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
#include "AI/AIGame/EnumFild.h"
#include "AI/AIGame/EnumFunc.h"
#include "AI/AIGame/EnumKey.h"
#include "AI/AIGame/EnumOper.h"
#include "AI/AIGame/EnumProc.h"

struct IPT_tdstEntryElement_;
struct tdstActionTable_;

struct tdstComport_ {
    struct tdstTreeInterpret_* p_stRules;
    struct tdstTreeInterpret_* p_stSchedule;
    unsigned char ucNbRules;
};

struct tdstIntelligence_ {
    struct tdstScriptAI_** p_p_stScriptAI;
    struct tdstNodeInterpret_* p_stCurrentSchedule;
    struct tdstComport_* p_stCurrentComport;
    struct tdstComport_* p_stPrevComport;
    struct tdstActionTable_* p_stActionTable;
    unsigned int ulNoComportInit;
};

struct tdstListOfMacro_ {
    struct tdstMacro_* p_stMacro;
    unsigned char ucNbMacro;
};

struct tdstMacro_ {
    struct tdstTreeInterpret_* p_stInitTree;
    struct tdstTreeInterpret_* p_stCurrentTree;
};

union tduIdInterpret_ {
    enum tdeCondId_ eCondId;
    enum tdeKeyWordId_ eKeyWordId;
    enum tdeOperatorId_ eOperatorId;
    enum tdeFuncId_ eFuncId;
    enum tdeProcedureId_ eProcedureId;
    enum tdeFieldId_ eFieldId;
    enum tdeMetaActionId_ eMetaActionId;
    struct IPT_tdstEntryElement_* hInputAction;
};

struct tdstNodeInterpret_ {
    union {
        union tduIdInterpret_ uId;
        union tduGetSetParamForNode_ uParam;
    } uDummy;
    unsigned short uwNodeToSkip;
    unsigned char ucDepth;
    unsigned char eType;
};

struct tdstScriptAI_ {
    struct tdstComport_* p_stComport;
    unsigned int ulNbComport;
    unsigned int ulNoComportInitDefault;
    unsigned char ucActionTableNbEntry;
};

struct tdstTreeInterpret_ {
    struct tdstNodeInterpret_* p_stNodeInterpret;
};

unsigned char fn_ucChangeComportIntell(struct tdstIntelligence_* p_stIntelligence, struct tdstComport_* p_stComport);
unsigned char fn_ucGetTreeNbParam(struct tdstNodeInterpret_* p_stTree);
void fn_vReinitComport(struct tdstIntelligence_* p_stIntelligence);

#define M_DepthInterpret(p_Tree)           ((p_Tree)->ucDepth)
#define M_GetComportNbRules(p_stComp)      ((p_stComp)->ucNbRules)
#define M_GetComportRules(p_stComp)        ((p_stComp)->p_stRules)
#define M_GetCurrentComport(p_stInt)       ((p_stInt)->p_stCurrentComport)
#define M_GetCurrentSchedule(p_stInt)      ((p_stInt)->p_stCurrentSchedule)
#define M_GetNbRules(p_stInt)              (M_GetComportNbRules(M_GetCurrentComport(p_stInt)))
#define M_GetNoComportInit(p_stInt)        ((p_stInt)->ulNoComportInit)
#define M_GetNodeInterpret(p_Tree)          ((p_Tree)->p_stNodeInterpret)
#define M_GetNodeInterpretN(p_Tree, NNode)  (&(M_GetNodeInterpret(p_Tree)[NNode]))
#define M_GetPrevComport(p_stInt)		   ((p_stInt)->p_stPrevComport)
#define M_GetRuleN(p_stInt, NRule)         (&(M_GetRules(p_stInt)[(NRule)]))
#define M_GetRules(p_stInt)                (M_GetComportRules(M_GetCurrentComport(p_stInt)))
#define M_GetTypeInterpret(p_Tree)         (enum tdeTypeInterpret_) ((p_Tree)->eType)
#define M_IsTheEndOfTree(p_Tree)           (M_GetTypeInterpret(p_Tree) == E_ti_EndTree)
#define M_NodeToSkip(p_Tree)               ((p_Tree)->uwNodeToSkip)
#define M_TypeUnionInterpret(p_Tree)       (&((p_Tree)->uDummy.uId))
#define M_Verify2TypesOfParamAction(p_stParam, eType1, eType2)
#define M_VerifyNbParamAction(p_stTree, NParam)
#define M_VerifyTypeOfParamAction(p_stParam, eType)
#define M_eCondIdInterpret(p_Tree)				(M_TypeUnionInterpret(p_Tree)->eCondId)
#define M_eFieldIdInterpret(p_Tree)				(M_TypeUnionInterpret(p_Tree)->eFieldId)
#define M_eFuncIdInterpret(p_Tree)				(M_TypeUnionInterpret(p_Tree)->eFuncId)
#define M_eKeyWordIdInterpret(p_Tree)			(M_TypeUnionInterpret(p_Tree)->eKeyWordId)
#define M_eMetaActionIdInterpret(p_Tree)		(M_TypeUnionInterpret(p_Tree)->eMetaActionId)
#define M_eOperatorIdInterpret(p_Tree)			(M_TypeUnionInterpret(p_Tree)->eOperatorId)
#define M_eProcedureIdInterpret(p_Tree)			(M_TypeUnionInterpret(p_Tree)->eProcedureId)
#define M_lValueInterpret(p_Tree)				(M_GetSetParam_lValue(p_Tree))
#define M_ucVarIdInterpret(p_Tree)				(M_GetSetParam_ucValue(p_Tree))

#endif
