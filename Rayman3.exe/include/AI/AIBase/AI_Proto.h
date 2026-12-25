#ifndef __AI_AIBASE_AI_PROTO_H__
#define __AI_AIBASE_AI_PROTO_H__

#include "GAM/InitEnum.h"
#include "acp_base.h"

struct AI_tdstMind_;
struct HIE_tdstSuperObject_;
struct tdstActionTable_;

void AI_fn_vFirstInit(void);
void AI_fn_vInsertDsgVarInSAI(struct AI_tdstMind_* p_stMind);
void ReinitDesignerVariables(struct AI_tdstMind_* p_stMind);
ACP_tdxBool fn_bDoIntelligencePerso(struct HIE_tdstSuperObject_* p_SuperObjPerso);
ACP_tdxBool fn_bDoReflexPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso);
struct tdstActionTable_* fn_p_stSimulateAllocActionTable(char** p_ptr, unsigned char ucActionTableNbEntry);
struct AI_tdstMind_* fn_pstAllocMind(void);
void fn_vReinitAI(struct AI_tdstMind_* p_stMind);
void fn_vReinitAIWithFlags(struct AI_tdstMind_* p_stMind, enum tdeObjectTreeInit_ eObjIniType);
void fn_vReinitDesignerVariablesWithFlags(struct AI_tdstMind_* p_stMind, enum tdeObjectTreeInit_ eObjIniType);
void fn_vSecondPassOfMindLoading(struct AI_tdstMind_* p_stMind, ACP_tdxBool _bPersoInFix, enum tdeObjectTreeInit_ _eObjectInit);
void fn_vSimulateMindAllocationFromAnotherMind(struct AI_tdstMind_* p_stMindSrc, struct AI_tdstMind_* p_stMindDst);
void fn_vTestUnusedComport(void);

#endif
