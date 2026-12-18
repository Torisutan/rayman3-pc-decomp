#ifndef __AI_AIGAME_COND_H__
#define __AI_AIGAME_COND_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstNodeInterpret_;

unsigned char fn_bPerso1Point1IntersectPerso2Point2(struct HIE_tdstSuperObject_* hPerso1, struct MTH3D_tdstVector_* p_stVertex1, struct HIE_tdstSuperObject_* hPerso2, struct MTH3D_tdstVector_* p_stVertex2);
ACP_tdxBool fn_bThisZdeFromOneVsThisZdeFromTwo(struct HIE_tdstSuperObject_* _hCharacterONE, unsigned char _ucModuleOrCharacterForONE, unsigned char _ucChannelNumberForONE, struct HIE_tdstSuperObject_* _hCharacterTWO, unsigned char _ucModuleOrCharacterForTWO, unsigned char _ucChannelNumberForTWO);
struct tdstNodeInterpret_* fn_p_stAlw_IsMine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stAlwaysActiveCond(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stBooleanCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stButtonCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCineIsPlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stComparisonCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stComparisonOfObjectsCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stDummyCondition(int lUnused, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stInputCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stLightCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stListCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stMiscCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stRLITransitionCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stReportOnSurfaceCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stReportOnZDMSurfaceCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stReportThisPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stSAV2Condition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stScreenCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stSectorCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stTimeCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stValidityCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stZDDCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stZDECondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_st_ActivationCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_st_HandledCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_st_UserEvent_IsSet(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* _p_lValue);

#endif
