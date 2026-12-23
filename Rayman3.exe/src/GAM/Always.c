#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "HMU.h"
#include "PLD.h"
#include "LDR/Specif/u_memory.h"
#include "SND.h"

static __inline struct HIE_tdstSuperObject_ *HIE_fn_hGetElementFromSuperObjectTab(struct HIE_tdstSuperObject_ *_hTab, long _lIndex)
{
	return _hTab+_lIndex;
}
typedef struct tdstSectInfo_* MS_tdxHandleToSectInfo;
void FUN_00453490(int otPersonalType);

static int g_swAlwaysNumber;

void fn_vKillAllAlwaysModel(void)
{
    struct tdstAlwaysModelList_* h_AlwaysModelChild;
    struct tdstAlwaysModelList_* h_AlwaysModelNextChild;

    h_AlwaysModelChild = g_stAlways.ALW_h_LstAlwaysModel.hFirstElementDyn;
    h_AlwaysModelNextChild = (h_AlwaysModelChild != NULL) ? h_AlwaysModelChild->hNextBrotherDyn : NULL;
    while (h_AlwaysModelChild != NULL)
    {
        if (g_bMinimalLoading == 0 && fn_bIsInFix(h_AlwaysModelChild->p_stAlwaysObject))
        {
            fn_vDesinitOneObject(h_AlwaysModelChild->p_stAlwaysObject, 1);
        }
        h_AlwaysModelChild = h_AlwaysModelNextChild;
        h_AlwaysModelNextChild = (h_AlwaysModelChild != NULL) ? h_AlwaysModelChild->hNextBrotherDyn : NULL;
    }
}

void fn_vInitAlwaysModel(enum tdeObjectTreeInit_ eObjIniType)
{
    struct tdstAlwaysModelList_* h_AlwaysModelChild;

    for (h_AlwaysModelChild = g_stAlways.ALW_h_LstAlwaysModel.hFirstElementDyn; h_AlwaysModelChild != NULL; h_AlwaysModelChild = h_AlwaysModelChild->hNextBrotherDyn)
    {
        fn_vInitOneObject(h_AlwaysModelChild->p_stAlwaysObject, eObjIniType);
    }
}

static __inline unsigned char fn_bStandardGameIsAlways(struct tdstStandardGame_* h_StdGame)
{
    return (unsigned char)(h_StdGame->ucMiscFlags & GAM_C_Always ? 1 : 0);
}

unsigned char fn_ucIsAnAlwaysObject(struct tdstEngineObject_* p_stEngineObject)
{
    return fn_bStandardGameIsAlways(p_stEngineObject->h_StandardGame);
}

unsigned char fn_ucIsAnAlwaysModel(struct tdstEngineObject_* p_stEngineObject)
{
    struct tdstAlwaysModelList_* h_AlwaysModelChild;

    if (p_stEngineObject->h_StandardGame->otObjectPersonalType >= 0x10000)
        return 1;

    for (h_AlwaysModelChild = g_stAlways.ALW_h_LstAlwaysModel.hFirstElementDyn; h_AlwaysModelChild; h_AlwaysModelChild = h_AlwaysModelChild->hNextBrotherDyn)
    {
        if (p_stEngineObject->h_StandardGame->otObjectPersonalType == h_AlwaysModelChild->p_stAlwaysObject->h_StandardGame->otObjectPersonalType)
            return 1;
    }

    return 0;
}

struct HIE_tdstSuperObject_* fn_p_stDemoAllocateAlways(int otObjectModelType, struct HIE_tdstSuperObject_* p_stFatherSuperObject, struct HIE_tdstSuperObject_* _hGenerator, unsigned short uwAction, struct MAT_tdstTransformation_* p_stMatrix, short wAlwaysNumber)
{
    g_swAlwaysNumber = wAlwaysNumber;
    return fn_p_stAllocateAlways(otObjectModelType, p_stFatherSuperObject, _hGenerator, uwAction, p_stMatrix);
}

void fn_vKillAlwaysByPersonalType(int otPersonalType)
{
    struct tdstEngineObject_* p_stEngineObject;
    unsigned int ulRank;
    struct HIE_tdstSuperObject_* h_NextChild;
    struct HIE_tdstSuperObject_* h_Child;
    struct HIE_tdstSuperObject_* p_stAlwaysSuperObject;

    ulRank = (unsigned int)otPersonalType - 0x10000;
    p_stAlwaysSuperObject = &g_stAlways.d_stAlwaysSuperObject[ulRank];
    TFMT_ucClearNumberOfCurrentTextAffiche(p_stAlwaysSuperObject);
    SND_fn_vKillObjectSound2(p_stAlwaysSuperObject, g_lSoundObjectTypeAnim);
    p_stEngineObject = p_stAlwaysSuperObject->hLinkedObject.p_stCharacter;
    if (p_stEngineObject->h_StandardGame->otObjectModelType == -1)
    {
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x48, -1, 0, 0, 0);
        Erm_fn_ClearLastError(0);
    }
    g_stAlways.d_hAlwaysGenerator[ulRank] = NULL;
    fn_vRemoveObjectInSectorList(p_stAlwaysSuperObject);
    p_stEngineObject->h_StandardGame->otObjectFamilyType = -1;
    p_stEngineObject->h_StandardGame->otObjectModelType = -1;
    p_stEngineObject->h_StandardGame->ucMiscFlags &= 0xFB;
    if (p_stEngineObject->h_Dynam != NULL)
    {
        fn_v_DynamicFree(p_stEngineObject->h_Dynam);
    }
    HIE_fn_vIsolate(p_stAlwaysSuperObject);
    if (p_stAlwaysSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType != 0)
    {
        h_Child = p_stAlwaysSuperObject->hFirstElementDyn;
        h_NextChild = HIE_fn_hForceGetSuperObjectNextBrother(h_Child);
        while (h_Child != NULL)
        {
            if (h_Child->ulTypeOfLinkedObject == 2)
            {
                fn_vReputCharacterSuperObjectAtTheWorld(h_Child);
            }
            h_Child = h_NextChild;
            h_NextChild = HIE_fn_hForceGetSuperObjectNextBrother(h_Child);
        }
    }
    if ((unsigned char)(p_stAlwaysSuperObject->ulFlags & 0x20))
    {
        HIE_fn_SO_vClearSuperimposedFlag(p_stAlwaysSuperObject);
    }
}

void FUN_00453490(int otPersonalType)
{
    struct HIE_tdstSuperObject_* p_stAlwaysSuperObject;
    struct tdstEngineObject_* p_stEngineObject;

    p_stAlwaysSuperObject = &g_stAlways.d_stAlwaysSuperObject[otPersonalType - 0x10000];
    p_stEngineObject = p_stAlwaysSuperObject->hLinkedObject.p_stCharacter;
    p_stEngineObject->h_StandardGame->otObjectPersonalType = 0x10000;
    PLA_fn_vDesInitAllChildOfCharacter(p_stAlwaysSuperObject, p_stAlwaysSuperObject->hLinkedObject.p_stCharacter);
    fn_vFreeMorphList(&p_stEngineObject->h_3dData->hMorphChannelList);
    PLA_fn_vCleanMorphTargets(p_stEngineObject);
    memset(p_stEngineObject, 0, sizeof(struct tdstEngineObject_));
}

void fn_vKillAllAlways(void)
{
    unsigned long i;
    struct tdstEngineObject_ *p_stEngineObject;
    struct HIE_tdstSuperObject_ *hSO;

    for (i = 0; i < g_stAlways.ulMaxNumberOfAlways; i++)
    {
        hSO = HIE_fn_hGetElementFromSuperObjectTab(g_stAlways.d_stAlwaysSuperObject, i);
        if (HIE_fn_SO_bIsSuperimposed(hSO))
        {
            HIE_fn_SO_vClearSuperimposedFlag(hSO);

            fn_vSectInfoSetCurrentSector(
                M_GetMSHandle(hSO,SectInfo),
                fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()),SectInfo)));
            fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSO,SectInfo)), hSO);
        }

        p_stEngineObject = (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hSO);

        if (p_stEngineObject->h_StandardGame != NULL)
        {
            if (g_stAlways.d_hAlwaysGenerator[i] != NULL || hSO->hNextBrotherDyn != NULL)
                fn_vKillAlwaysByPersonalType(M_ObjectGetPersonalType(p_stEngineObject));
            FUN_00453490(M_ObjectGetPersonalType(p_stEngineObject));
        }
    }
}

unsigned int fn_ulGetNumberOfAlwaysBelongingToMe(struct HIE_tdstSuperObject_* _hGenerator)
{
    struct tdstEngineObject_* hAlwaysObject;
    unsigned int ulReturn;
    int i;

    ulReturn = 0;

    for (i = 0; (int)i < g_stAlways.ulMaxNumberOfAlways; i++)
    {

        hAlwaysObject = g_stAlways.d_stAlwaysSuperObject[(unsigned int)i].hLinkedObject.p_stCharacter;
        if (hAlwaysObject != NULL && hAlwaysObject->h_3dData != NULL)
        {
            if (g_stAlways.d_hAlwaysGenerator[i] == _hGenerator)
            {
                if (1)
                {
                }
                ulReturn++;
            }
        }
    }
    return ulReturn;
}

void fn_vKillAllAlwaysInNonActiveSectors(void)
{
    struct tdstEngineObject_* p_stAlwaysEngObj;
    struct HIE_tdstSuperObject_** p_hGenerator;
    struct HIE_tdstSuperObject_** p_hLastGenerator;
    struct HIE_tdstSuperObject_* hAlwaysSuperObject;

    hAlwaysSuperObject = g_stAlways.d_stAlwaysSuperObject;
    p_hGenerator = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator = p_hGenerator + g_stAlways.ulMaxNumberOfAlways;
    while (p_hGenerator < p_hLastGenerator)
    {
        p_stAlwaysEngObj = hAlwaysSuperObject->hLinkedObject.p_stCharacter;
        if (p_stAlwaysEngObj->h_StandardGame != NULL && p_stAlwaysEngObj->h_StandardGame->otObjectFamilyType != -1)
        {

            if (((p_stAlwaysEngObj->h_StandardGame->eInitFlagWhenOutOfZone == 7) && ((unsigned char)(((*p_hGenerator)->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & 4) ? 1 : 0) != 1)) ||
                ((p_stAlwaysEngObj->h_StandardGame->ulCustomBits & 0x20000) && PLA_fn_bTestIfEndOfAction(hAlwaysSuperObject)))
            {
                fn_vKillEngineObjectOrAlwaysByPointer(p_stAlwaysEngObj);
            }
        }
        if (*p_hGenerator == NULL)
        {
            hAlwaysSuperObject->hNextBrotherDyn = NULL;
        }
        p_hGenerator++;
        hAlwaysSuperObject++;
    }
}

void fn_vClearUnusedAlwaysInDemoMode(void)
{
    struct HIE_tdstSuperObject_** param0;
    struct HIE_tdstSuperObject_** p_hLastGenerator;
    struct HIE_tdstSuperObject_* hAlwaysSuperObject;

    hAlwaysSuperObject = g_stAlways.d_stAlwaysSuperObject;
    param0 = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator = param0 + g_stAlways.ulMaxNumberOfAlways;
    while (param0 < p_hLastGenerator)
    {
        if (*param0 == NULL)
        {
            hAlwaysSuperObject->hNextBrotherDyn = NULL;
        }
        param0++; hAlwaysSuperObject++; }
}

struct HIE_tdstSuperObject_* fn_hGetCharacterInAlwaysActiveCharacterNode(struct tdstAlwaysActiveCharacter_* hCharNode)
{
    return *(struct HIE_tdstSuperObject_* *)((char *)hCharNode + 0xc);
}
