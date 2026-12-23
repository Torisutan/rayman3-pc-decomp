#ifndef __AI_AIBASE_SPECIF_ACTTABLE_H__
#define __AI_AIBASE_SPECIF_ACTTABLE_H__

#include "AI/AIBase/ActParam.h"

struct tdstIntelligence_;
struct tdstNodeInterpret_;

struct tdstActionTableEntry_ {
    struct tdstActionParam_ stActionParam;
    struct tdstNodeInterpret_* p_stNode;
    unsigned char bUsed;
    unsigned char ucNumRule;
    unsigned char bUseDefaultActionReturn;
    unsigned char ucNewActionReturn;
};

struct tdstActionTable_ {
    struct tdstActionTableEntry_* p_stEntry;
    unsigned char ucNbEntries;
    unsigned char ucNbEntriesUsed;
    unsigned char ucCurrentEntry;
};

unsigned char fn_ucIsRuleInActionTable(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNumRule);
struct tdstNodeInterpret_* fn_p_stGetTableAction(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNEntry);
unsigned char fn_ucFindPlaceInActionTable(struct tdstIntelligence_* p_stIntelligence);
unsigned char fn_ucIsRuleAndNodeInActionTable(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNumRule, struct tdstNodeInterpret_* p_stNode);
void fn_vInitActionTable(struct tdstIntelligence_* p_stIntelligence);
void fn_vUnuseAllRulesFromSchedule(struct tdstIntelligence_* p_stIntelligence);
void fn_vUnuseAllRulesWhichHaveGreaterNumRule(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNumRule);
void fn_vUnuseCurrentActionTableEntry(struct tdstIntelligence_* p_stIntelligence);
void fn_vUseCurrentActionTableEntry(struct tdstIntelligence_* p_stIntelligence, unsigned char ucNRule, struct tdstNodeInterpret_* p_stNode);

#endif
