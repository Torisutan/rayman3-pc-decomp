#ifndef __AI_AIBASE_STRINTEL_H__
#define __AI_AIBASE_STRINTEL_H__

#include "AI/AIGame/EnumFild.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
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

#endif
