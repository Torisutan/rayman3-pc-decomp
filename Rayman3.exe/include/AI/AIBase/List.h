#ifndef __AI_AIBASE_LIST_H__
#define __AI_AIBASE_LIST_H__

#include "acp_base.h"

struct AI_tdstAIModel_;
struct HIE_tdstSuperObject_;
struct tdstFamilyList_;
struct tdstGetSetParam_;
struct tdstMacro_;
struct tdstNodeInterpret_;

struct tdstList_ {
    unsigned char ucNbElt;
    unsigned char ucMaxSize;
    struct HIE_tdstSuperObject_** p_hTabElt;
};

extern unsigned char g_ucIsInMacro;
extern int g_a_hPersoInZone[256];
extern struct tdstNodeInterpret_* g_p_stTreeMacro;

char fn_bFindFamilyInList(struct tdstList_* p_List, struct tdstFamilyList_* hFamily);
char fn_bFindModelInList(struct tdstList_* p_List, struct AI_tdstAIModel_* _p_stModel);
char fn_bFindPersoAndDeleteInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso);
char fn_bFindPersoInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso);
struct tdstNodeInterpret_* fn_p_stEvalSubRoutine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue, struct tdstMacro_* p_stMacro);
struct HIE_tdstSuperObject_* fn_p_stGetPersoInList(struct tdstList_* p_List, unsigned char ucPosition);
struct tdstNodeInterpret_* fn_p_stListSelect(struct tdstList_* p_List, char b_cInverse, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stListSort(struct tdstList_* p_List, unsigned char ucWantedNbElt, char b_cIncrease, struct tdstNodeInterpret_* p_stTree);
unsigned char fn_ucAtLeastOnePersoInZdd(struct HIE_tdstSuperObject_* p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId);
unsigned char fn_ucAtLeastOnePersoInZde(struct HIE_tdstSuperObject_* p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId, unsigned short xMask);
void fn_vAddList(struct tdstList_* p_ListA, struct tdstList_* p_ListB);
void fn_vAffectTypeZdeWithTypeZdeInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_stPerso, unsigned short xPersoMask, unsigned short xOthersMask);
void fn_vAffectZddInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_stPerso, unsigned char ucModulOrCharact, short xZoneId);
void fn_vAffectZdeInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_stPerso, unsigned char ucModulOrCharact, short xZoneId, unsigned short xMask);
void fn_vDeletePersoAtPositionInList(struct tdstList_* p_List, unsigned char ucPosition);
void fn_vDiffList(struct tdstList_* p_ListA, struct tdstList_* p_ListB, struct tdstList_* p_ListC);
void fn_vInsertPersoAtPositionInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso, unsigned char ucPosition);
void fn_vInterList(struct tdstList_* p_ListA, struct tdstList_* p_ListB, struct tdstList_* p_ListC);
void fn_vSortListByFamily(struct tdstList_* p_List, struct tdstFamilyList_* hFamily);
void fn_vSortListByModel(struct tdstList_* p_stList, struct AI_tdstAIModel_* _p_stModel);
void fn_vUnionList(struct tdstList_* p_ListA, struct tdstList_* p_ListB, struct tdstList_* p_ListC);
void fn_vPutInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso);

#define M_Min(a,b) (((a)>(b)) ? (b) : (a))

#define M_ClearList(p_List) (p_List)->ucNbElt = 0;
#define M_ucGetMaxSizeOfList(p_List) ((p_List)->ucMaxSize)
#define M_ucNbEltInList(p_List) ((p_List)->ucNbElt)

#endif
