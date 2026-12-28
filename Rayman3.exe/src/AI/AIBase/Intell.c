#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "ago.h"
#include "AIMacros.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "SPO.h"

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stConditionFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, long *);
typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stOperatorFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, struct tdstGetSetParam_ *);

#define M_ActionTableCurrentEntry(p_stInt)    (M_ActionTable(p_stInt)->ucCurrentEntry)

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stKeyWordFunctionPtr)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_ *, struct tdstGetSetParam_ *);

#define M_ActionTableNbEntries(p_stInt)       (M_TableNbEntries(M_ActionTable(p_stInt)))
#define M_ActionTable(p_stInt)                ((p_stInt)->p_stActionTable)
#define M_TableNbEntries(p_stTable)           ((p_stTable)->ucNbEntries)

struct tdstTypeEntry_ {
    struct tdstNodeInterpret_* (*p_fn_p_stEvalTypePtr)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, struct tdstGetSetParam_*);
};

struct tdstTypeEntry_ a_stTypeTable[E_ti_NbTypes] =
{
    { fn_p_stEvalKeyWord },
    { fn_p_stEvalCondition },
    { fn_p_stEvalOperator },
    { fn_p_stEvalFunction },
    { fn_p_stEvalProcedure },
    { fn_p_stEvalMetaAction },
    { fn_p_stEvalBeginMacro },
    { fn_p_stEvalEndMacro },
    { fn_p_stEvalEndOfTree },
    { fn_p_stEvalField },
    { fn_p_stEvalDsgVarRef },
    { fn_p_stEvalDsgVarRef },
    { fn_p_stEvalConstant },
    { fn_p_stEvalReal },
    { fn_p_stEvalButton },
    { fn_p_stEvalConstantVector },
    { fn_p_stEvalVector },
    { fn_p_stEvalMask },
    { fn_p_stEvalModuleRef },
    { fn_p_stEvalDsgVarId },
    { fn_p_stEvalString },
    { fn_p_stEvalLipsSynchroRef },
    { fn_p_stEvalFamilyRef },
    { fn_p_stEvalPersoRef },
    { fn_p_stEvalActionRef },
    { fn_p_stEvalSuperObjectRef },
    { fn_p_stEvalSOLinksRef },
    { fn_p_stEvalWayPointRef },
    { fn_p_stEvalTextRef },
    { fn_p_stEvalComportRef },
    { fn_p_stEvalModuleRef },
    { fn_p_stEvalSoundEventRef },
    { fn_p_stEvalObjectTableRef },
    { fn_p_stEvalGameMaterialRef },
    { fn_p_stEvalVisualMaterialRef },
    { fn_p_stEvalParticleGenerator },
    { fn_p_stEvalColor },
    { fn_p_stEvalModelRef },
    { fn_p_stEvalLight },
    { fn_p_stEvalCaps },
    { fn_p_stEvalGraph },
    { fn_p_stEvalMacro },
    { fn_p_stEvalNULL },
    { fn_p_stEvalCineRef },
};

static unsigned char fn_ucComputeActionNextPerso(struct HIE_tdstSuperObject_ *p_SuperObjPerso, enum tdeMetaActionId_ eMetaActionId);
struct tdstNodeInterpret_* fn_p_stEvalTree(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
unsigned char __cdecl fn_ucGetActionReturn(struct tdstGetSetParam_ *p_stValue, struct tdstNodeInterpret_ *p_stTree, unsigned char ucDepth);
unsigned char __cdecl fn_ucIntelligenceRulesEngine(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstIntelligence_ *p_stIntelligence);
unsigned char fn_ucIntelligenceScheduleEngine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstIntelligence_* p_stIntelligence);
void __cdecl fn_vComputeScheduleInterrupt(struct tdstIntelligence_ *p_stIntelligence);

unsigned char ucIsInSchedule = FALSE;
unsigned char g_ucIsInMacro = 0;
struct tdstNodeInterpret_* g_p_stTreeMacro = NULL;
unsigned char ucProcedureActionReturn = 0;
unsigned char bSomethingDone;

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

struct tdstNodeInterpret_* fn_p_stEvalMacro(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstMacro_* p_stMacro = p_stTree->uDummy.uParam.p_stMacro;

    return fn_p_stEvalSubRoutine(p_SuperObjPerso, p_stTree, p_stValue, p_stMacro);
}

struct tdstNodeInterpret_* fn_p_stEvalColor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Color;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalModelRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Model;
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

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalDsgVarRef(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    unsigned char ucId = (unsigned char)M_ucVarIdInterpret(p_stTree);

    (void)fn_ucGetDsgVar(ucId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue);

    return ++p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalConstant(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalButton(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Button;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalSuperObjectRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_SuperObject;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalSOLinksRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_SOLinks;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalObjectTableRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_ObjectTable;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalPersoRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Perso;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalActionRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Action;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalReal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    *(float *)&p_stValue->uDummy.uParam.ulValue = *(float *)&p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Float;
    return p_stTree;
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
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam, p_stTree->uDummy.uParam.p_stVectorValue);
    p_stValue->eType = E_vt_Vector;
    return ++p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalWayPointRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.m_hWayPoint = p_stTree->uDummy.uParam.m_hWayPoint;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_WayPoint;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalModuleRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.p_stModel = p_stTree->uDummy.uParam.p_stModel;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Module;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalDsgVarId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_DsgVarId;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalMask(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.uwValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Mask;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalString(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.szString = p_stTree->uDummy.uParam.szString;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_String;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalLipsSynchroRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hLipsSynchro = p_stTree->uDummy.uParam.hLipsSynchro;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_LipsSynchro;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalSoundEventRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.pSoundEvent = p_stTree->uDummy.uParam.pSoundEvent;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_SoundEvent;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalFamilyRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hFamily = p_stTree->uDummy.uParam.hFamily;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Family;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalEndOfTree(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 16;
    p_stValue->eType = E_vt_MetaActionReturn;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalBeginMacro(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_MetaActionReturn;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalEndMacro(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_MetaActionReturn;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalComportRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.pComport = p_stTree->uDummy.uParam.pComport;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Comport;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalTextRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hText = p_stTree->uDummy.uParam.hText;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Text;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalParticleGenerator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hParticleGenerator = p_stTree->uDummy.uParam.hParticleGenerator;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_ParticleGenerator;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalGameMaterialRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hGameMaterial = p_stTree->uDummy.uParam.hGameMaterial;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_GameMaterial;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalVisualMaterialRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hVisualMaterial = p_stTree->uDummy.uParam.hVisualMaterial;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_VisualMaterial;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalLight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.p_stLight = p_stTree->uDummy.uParam.p_stLight;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Light;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalCaps(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.ulValue = p_stTree->uDummy.uParam.ulValue;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.hGraph = p_stTree->uDummy.uParam.hGraph;
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    p_stValue->eType = E_vt_Graph;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalNULL(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalKeyWord(
    struct HIE_tdstSuperObject_  *p_SuperObjPerso,
    struct tdstNodeInterpret_ *p_stTree,
    struct tdstGetSetParam_   *p_stValue)
{

    enum tdeKeyWordId_ eKeyWordId = M_eKeyWordIdInterpret(p_stTree++);
    tdp_fn_p_stKeyWordFunctionPtr p_fn_p_stKeyWordFunctionPtr =
        fn_p_fn_pGetKeyWordFunctionPtr(eKeyWordId);

    return p_fn_p_stKeyWordFunctionPtr(p_SuperObjPerso, p_stTree, p_stValue);
}

struct tdstNodeInterpret_* fn_p_stEvalCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    long lValue = (long)FALSE;
    enum tdeCondId_ eCondId = M_eCondIdInterpret(p_stTree++);
    tdp_fn_p_stConditionFunctionPtr p_fn_p_stConditionFunctionPtr = fn_p_fn_pGetConditionFunctionPtr(eCondId);

    p_stTree = p_fn_p_stConditionFunctionPtr(p_SuperObjPerso, p_stTree, &lValue);

    M_Full_GetSetParam_Integer(p_stValue, ((lValue != FALSE) ? TRUE : FALSE));
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstNodeInterpret_* (*p_fn_p_stFunctionFunctionPtr)(struct HIE_tdstSuperObject_*, struct tdstNodeInterpret_*, struct tdstGetSetParam_*);

    p_fn_p_stFunctionFunctionPtr = fn_p_fn_pGetFunctionFunctionPtr(p_stTree->uDummy.uId.eFuncId);
    return p_fn_p_stFunctionFunctionPtr(p_SuperObjPerso, p_stTree + 1, p_stValue);
}

struct tdstNodeInterpret_* fn_p_stEvalOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeOperatorId_ eOperatorId = M_eOperatorIdInterpret(p_stTree++);
    tdp_fn_p_stOperatorFunctionPtr p_fn_p_stOperatorFunctionPtr =
        fn_p_fn_pGetOperatorFunctionPtr(eOperatorId);

    return p_fn_p_stOperatorFunctionPtr(p_SuperObjPerso, p_stTree, p_stValue);
}

void fn_vSetProcedureActionReturn(unsigned char ucActionReturn)
{
    ucProcedureActionReturn = ucActionReturn;
}

unsigned char fn_ucGetProcedureActionReturn(void)
{
    return ucProcedureActionReturn;
}

struct tdstNodeInterpret_ *fn_p_stEvalProcedure(
    struct HIE_tdstSuperObject_  *p_SuperObjPerso,
    struct tdstNodeInterpret_ *p_stTree,
    struct tdstGetSetParam_   *p_stValue)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree);
    tdstProcedureFunction_ p_fn_p_stProcedureFunctionPtr;

    p_fn_p_stProcedureFunctionPtr = fn_p_fn_pGetProcedureFunctionPtr(eProcedureId);

    fn_vSetProcedureActionReturn(C_ACTION_ENGINE_CONTINUE);

    p_stTree = p_fn_p_stProcedureFunctionPtr(p_SuperObjPerso, ++p_stTree);

    M_Full_GetSetParam_ActionReturn(p_stValue,
        fn_ucGetProcedureActionReturn() & ~C_ACTION_FINISHED);

    return p_stTree;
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

struct tdstNodeInterpret_ *fn_p_stComputeActionStartPerso(struct HIE_tdstSuperObject_ *p_SuperObjPerso,
                                                     struct tdstNodeInterpret_ *p_stTree,
                                                     enum tdeMetaActionId_ eMetaActionId,
                                                     struct tdstGetSetParam_ *p_stValue)
{
    tdfn_MetaActionInitFunction_ p_fn_ucMetaActionInitFunctionPtr = fn_p_fn_pGetMetaActionInitFunctionPtr(eMetaActionId);
    p_stTree = p_fn_ucMetaActionInitFunctionPtr(p_SuperObjPerso, p_stTree);

    M_Full_GetSetParam_ActionReturn(p_stValue, (long) fn_ucComputeActionNextPerso(p_SuperObjPerso, eMetaActionId));
    return p_stTree;
}

static unsigned char fn_ucComputeActionNextPerso(struct HIE_tdstSuperObject_ *p_SuperObjPerso, enum tdeMetaActionId_ eMetaActionId)
{
    tdfn_MetaActionFunction_ p_fn_ucMetaActionFunctionPtr = fn_p_fn_pGetMetaActionFunctionPtr(eMetaActionId);
    return(p_fn_ucMetaActionFunctionPtr(p_SuperObjPerso));
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalMetaAction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstNodeInterpret_ *p_stTreeForActionTable = (g_ucIsInMacro != 0)?g_p_stTreeMacro:p_stTree;
    enum tdeMetaActionId_ eMetaActionId;

    if ((M_ActionTableCurrentEntry(g_p_stIntelligence)
        =
        fn_ucIsRuleAndNodeInActionTable(g_p_stIntelligence, g_ucNRule, p_stTreeForActionTable))<M_ActionTableNbEntries(g_p_stIntelligence))
    {
        eMetaActionId = M_eMetaActionIdInterpret(p_stTree);

     	if(M_NodeToSkip(p_stTree))
		{
		  p_stTree+=M_NodeToSkip(p_stTree);
		}
		else
		{
		  struct tdstNodeInterpret_ *p_stTreeInit=p_stTree;
		  p_stTree = fn_p_stSwapNextParameter2(p_stTree+1);
   		  M_NodeToSkip(p_stTreeInit)=(unsigned short) (p_stTree-p_stTreeInit);
		}

        M_Full_GetSetParam_ActionReturn(p_stValue, (long) fn_ucComputeActionNextPerso(p_SuperObjPerso, eMetaActionId) );
        bSomethingDone = TRUE;
        return p_stTree;
    }
    else
    {

        fn_vUnuseAllRulesWhichHaveGreaterNumRule(g_p_stIntelligence, g_ucNRule);

        if ((M_ActionTableCurrentEntry(g_p_stIntelligence)
            =fn_ucFindPlaceInActionTable(g_p_stIntelligence))<M_ActionTableNbEntries(g_p_stIntelligence))
        {

            fn_vUseCurrentActionTableEntry(g_p_stIntelligence, g_ucNRule, p_stTree);

            eMetaActionId = M_eMetaActionIdInterpret(p_stTree);
            p_stTree++;

            bSomethingDone = TRUE;
            return(fn_p_stComputeActionStartPerso(p_SuperObjPerso, p_stTree, eMetaActionId, p_stValue));
        }
        else
        {

            M_AIFatalError(E_uwAIActionTableTooSmall);
            M_Full_GetSetParam_ActionReturn(p_stValue, 0);
            return 0;
        }
    }
}

struct tdstNodeInterpret_* fn_p_stEvalTree(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return a_stTypeTable[p_stTree->eType].p_fn_p_stEvalTypePtr(p_SuperObjPerso, p_stTree, p_stValue);
}

unsigned char fn_ucIsThereAnotherCommand(struct tdstNodeInterpret_ *p_stTree, unsigned char ucDepth)
{
	return (M_DepthInterpret(p_stTree) == ucDepth);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stIntelligenceEvalTreeEngine(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree,
    struct tdstGetSetParam_ *p_stValue)
{
    unsigned char ucActionReturn;
    unsigned char ucDepthInit;

ComputeActionReturn:
    ucDepthInit = p_stTree->ucDepth;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    ucActionReturn = fn_ucGetActionReturn(p_stValue, p_stTree, ucDepthInit);

    if (M_TestActionReturn(ucActionReturn, C_TREE_FINISHED)
        || M_TestActionReturn(ucActionReturn, C_ACTION_CHANGE_COMPORT))
    {
        M_Full_GetSetParam_ActionReturn(p_stValue, ucActionReturn);
        return p_stTree;
    }

    if (M_TestActionReturn(ucActionReturn, C_ACTION_FINISHED))
        fn_vUnuseCurrentActionTableEntry(g_p_stIntelligence);

    if (M_TestActionReturn(ucActionReturn, C_ACTION_ENGINE_STOP))
    {
        fn_vUnuseAllRulesWhichHaveGreaterNumRule(g_p_stIntelligence, g_ucNRule);
    }
    else
    {

        if (M_IsTheEndOfTree(p_stTree))
            ucActionReturn = C_TREE_FINISHED;
        else if (!M_TestActionReturn(ucActionReturn, C_ACTION_ENGINE_STOP_RULE))
        {
            if (ucIsInSchedule)
                M_GetCurrentSchedule(g_p_stIntelligence) = p_stTree;
            goto ComputeActionReturn;
        }
    }

    M_Full_GetSetParam_ActionReturn(p_stValue, ucActionReturn);
    return p_stTree;
}

unsigned char __cdecl fn_ucGetActionReturn(struct tdstGetSetParam_ *p_stValue,
                                           struct tdstNodeInterpret_ *p_stTree, unsigned char ucDepth)
{
    unsigned char ucActionReturn = (unsigned char)M_GetSetParam_ActionReturnValue(p_stValue);

    if (!M_TestActionReturn(g_ucNewActionReturn, C_ACTION_ENGINE_NOTDEFINED))
    {
        if (!g_ucUseDefaultActionReturn)
        {

            if (!(M_TestActionReturn(ucActionReturn, C_ACTION_FINISHED)
                  && fn_ucIsThereAnotherCommand(p_stTree, ucDepth)))
            {
                ucActionReturn &= (C_ACTION_CHANGE_COMPORT | C_TREE_FINISHED | C_ACTION_FINISHED);
                ucActionReturn |= g_ucNewActionReturn;
            }
            g_ucNewActionReturn = C_ACTION_ENGINE_NOTDEFINED;
            g_ucUseDefaultActionReturn = TRUE;
        }
        else
            g_ucUseDefaultActionReturn = FALSE;
    }
    return ucActionReturn;
}

ACP_tdxBool __cdecl fn_bIntelligenceEngine(struct HIE_tdstSuperObject_ *p_SuperObjPerso,
                                           struct tdstIntelligence_ *p_stIntelligence)
{
    ACP_tdxBool   ReturnValue = FALSE;
    unsigned char ucReturn;

    do
    {

        bSomethingDone = FALSE;
        ucReturn = fn_ucIntelligenceRulesEngine(p_SuperObjPerso, p_stIntelligence);
        if (!M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT))
        {

            if (M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP) || bSomethingDone)
                fn_vComputeScheduleInterrupt(p_stIntelligence);
            else

                ucReturn = fn_ucIntelligenceScheduleEngine(p_SuperObjPerso, p_stIntelligence);
        }
        ReturnValue |= bSomethingDone;
    }
    while (M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT)
           && !M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP));

    return ReturnValue;
}

unsigned char __cdecl fn_ucIntelligenceRulesEngine(struct HIE_tdstSuperObject_ *p_SuperObjPerso,
                                                    struct tdstIntelligence_ *p_stIntelligence)
{
    char                  cNRule;
    unsigned char         ucIndTabAction;
    struct tdstGetSetParam_    stValue;
    unsigned char         ucReturn;
    struct tdstNodeInterpret_ *p_stTree;
    char                  cNIntelligenceRule;
    unsigned char         ucTableNbEntries;

    g_p_stIntelligence = p_stIntelligence;
    ucIsInSchedule = FALSE;

BeginComport:
    cNIntelligenceRule = (char)(M_GetNbRules(p_stIntelligence) - 1);
    ucTableNbEntries   = M_ActionTableNbEntries(p_stIntelligence);

    for (cNRule = 0; cNRule <= cNIntelligenceRule; cNRule++)
    {
        g_ucNRule = (unsigned char)(cNRule + 1);

        ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, g_ucNRule);
        if (ucIndTabAction < ucTableNbEntries)
            p_stTree = fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);
        else
            p_stTree = M_GetNodeInterpretN(M_GetRuleN(p_stIntelligence, cNRule), 0);

        p_stTree = fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, &stValue);
        ucReturn = (unsigned char)M_GetSetParam_ActionReturnValue(&stValue);

        if (M_TestActionReturn(ucReturn, C_ACTION_ENGINE_STOP))
            return C_ACTION_ENGINE_STOP;

        if (M_TestActionReturn(ucReturn, C_ACTION_CHANGE_COMPORT))
        {
            bSomethingDone = FALSE;
            goto BeginComport;
        }
        if (!M_TestActionReturn(ucReturn, C_TREE_FINISHED))
            return C_ACTION_ENGINE_CONTINUE;

    }
    return C_ACTION_ENGINE_CONTINUE;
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

void __cdecl fn_vComputeScheduleInterrupt(struct tdstIntelligence_ *p_stIntelligence)
{
    unsigned char ucIndTabAction = fn_ucIsRuleInActionTable(p_stIntelligence, 0);

    if (ucIndTabAction < M_ActionTableNbEntries(p_stIntelligence))
    {

        M_GetCurrentSchedule(p_stIntelligence) =
            fn_p_stGetTableAction(p_stIntelligence, ucIndTabAction);

        fn_vUnuseAllRulesFromSchedule(p_stIntelligence);
    }
}

struct tdstNodeInterpret_* fn_p_stEvalCineRef(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stTree = (struct tdstNodeInterpret_*)((char*)p_stTree + 8);
    return p_stTree;
}
