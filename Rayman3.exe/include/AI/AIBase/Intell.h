#ifndef __AI_AIBASE_INTELL_H__
#define __AI_AIBASE_INTELL_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstIntelligence_;
struct tdstNodeInterpret_;

extern unsigned char bSomethingDone;
extern unsigned char g_ucNRule;
extern unsigned char ucIsInSchedule;
extern unsigned char ucProcedureActionReturn;
extern struct tdstIntelligence_* g_p_stIntelligence;

ACP_tdxBool fn_bIntelligenceEngine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstIntelligence_* p_stIntelligence);
struct tdstNodeInterpret_* fn_p_stEvalActionRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalBeginMacro(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalButton(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalCaps(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalCineRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalColor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalComportRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalConstant(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalConstantVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalDsgVarId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalEndMacro(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalEndOfTree(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalFamilyRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalField(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalGameMaterialRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalLight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalLipsSynchroRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalMacro(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalMask(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalMetaAction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalModelRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalModuleRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalNULL(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalObjectTableRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalParticleGenerator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalPersoRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalReal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalSOLinksRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalSoundEventRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalString(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalSuperObjectRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalTextRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalTree(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalVisualMaterialRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEvalWayPointRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stIntelligenceEvalTreeEngine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stSkipThisArgument(struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSwapNextParameter(struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSwapNextParameter2(struct tdstNodeInterpret_* p_stTree);
unsigned char fn_ucIntelligenceRulesEngine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstIntelligence_* p_stIntelligence);
unsigned char fn_ucIntelligenceScheduleEngine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstIntelligence_* p_stIntelligence);
void fn_vSetFieldTypeComport(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vSetProcedureActionReturn(unsigned char ucActionReturn);

#define M_EvalNextParameter(p_stValue) \
		M_EvalOneParameter(p_SuperObjPerso,p_stTree,p_stTree,(p_stValue))
#define M_EvalOneParameter(p_SuperObjPerso,p_stTreeOut,p_stTreeIn,p_stParam) \
        (p_stTreeOut) = fn_p_stEvalTree( (p_SuperObjPerso), (p_stTreeIn), (p_stParam) );
#define M_vEvalNextVarId(p_stResultMind, ucResultVarId) \
{ \
  struct HIE_tdstSuperObject_ *p_stResultOwnerPerso; \
  if ( M_GetTypeInterpret(p_stTree) == E_ti_Operator ) \
  { \
      \
    p_stTree ++; \
      \
    p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso,p_stTree,&p_stResultOwnerPerso); \
  } \
  else \
      \
    p_stResultOwnerPerso = p_SuperObjPerso; \
\
    \
  p_stResultMind = AI_M_stGetMindOfSuperObj(p_stResultOwnerPerso); \
    \
  ucResultVarId = M_ucVarIdInterpret(p_stTree); \
  p_stTree ++; \
}

#endif
