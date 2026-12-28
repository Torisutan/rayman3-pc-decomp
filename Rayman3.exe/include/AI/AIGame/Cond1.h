#ifndef __AI_AIGAME_COND1_H__
#define __AI_AIGAME_COND1_H__

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

struct tdstNodeInterpret_* fn_p_stAButtonPadJustPressed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stAJoypadIsConnected(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stAKeyJustPressed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckAnimEnd(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckAnimSmooth(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckCapabilities(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckCustomBitSubAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckMCStatus(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckSAV2LastError(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCheckSubAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCollisionWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stCustomBitsCond(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stDemoCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stHierarchySon(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stIsCollisionFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stIsOf(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stIsPersoActive(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stLoadInProgress(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stMechanicOption(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stNullVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stTooFarCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stZDMCollideWithObstacle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);

#endif
