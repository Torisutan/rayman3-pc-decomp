#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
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
#include "PLD.h"
#include "LST.h"
#include "SND.h"

extern unsigned int DAT_005be710;

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)

void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void);
void GAM_fn_vAddActorsFromNewlyActiveSectors(void);
void GAM_fn_vAddAlwaysActiveActors(unsigned char _bIsAnInit);

static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

__inline int GAM_bCounterDiffers(struct HIE_tdstSuperObject_* hSector, char cCounter)
{
    return cCounter != hSector->hLinkedObject.p_stSector->cCounter;
}

__inline void GAM_vSetSectorActivity(struct HIE_tdstSuperObject_* hSector, char cActivity)
{
    int i;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hActivityList;

    SECT_fn_cSetWantedActivity(hSector, cActivity);
    for (i = hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityList = hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, hActivityList++)
        SECT_fn_cSetWantedActivity(hActivityList->hPointerOfSectorSO, cActivity);
}

__inline int GAM_fn_lGetNbPersoActiveInSector(struct SECT_tdstSector_* hSector)
{
    struct SECT_tdstListOfSOCharacters_* hCharList;
    int lCount;

    lCount = 0;
    for (hCharList = hSector->stListOfCharacters.hFirstElementDyn; hCharList != NULL; hCharList = hCharList->hNextBrotherDyn)
    {
        if (((unsigned char)((hCharList->hPointerOfCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & 2) ? 1 : 0)) == 1)
            lCount++;
    }
    return lCount;
}

__inline void fn_vDestructFatherSonLinksOfWorld(struct HIE_tdstSuperObject_* hWorld)
{
    struct HIE_tdstSuperObject_* hChild;
    struct HIE_tdstSuperObject_* hNextChild;
    struct HIE_tdstSuperObject_* hGrandChild;
    struct HIE_tdstSuperObject_* hNextGrandChild;

    for (hChild = hWorld->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
    {
        if (hChild->ulTypeOfLinkedObject == 2)
        {
            if (!hChild->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
                break;
            for (hGrandChild = hChild->hFirstElementDyn, hNextGrandChild = HIE_fn_hForceGetSuperObjectNextBrother(hGrandChild); hGrandChild != NULL; hGrandChild = hNextGrandChild, hNextGrandChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextGrandChild))
            {
                if (hGrandChild->ulTypeOfLinkedObject == 2)
                    HIE_fn_vChangeFather(hGrandChild, hWorld, 0);
            }
        }
    }
}

static __inline int fn_bDynamicEndFlag2(struct DNM_stDynamics* p_stDyn)
{
    return (p_stDyn->m_tdstDynamicsBaseBlock.ulEndFlags & 2) ? 1 : 0;
}

static __inline int fn_bDynamicFlag2(struct DNM_stDynamics* p_stDyn)
{
    return (p_stDyn->m_tdstDynamicsBaseBlock.ulFlags & 2) ? 1 : 0;
}

static __inline int fn_hGetFixedCamera(void)
{
    int hCamera;
    if (g_stEngineStructure.stCineManager == NULL)
        hCamera = 0;
    else
        hCamera = (int)g_stEngineStructure.stCineManager->gp_stSPOHandleCamera;
    return hCamera;
}

static __inline void GAM_vCopyCurrentSector(struct tdstEngineObject_* p_stDest, struct HIE_tdstSuperObject_* hSource)
{
    fn_vSectInfoSetCurrentSector(p_stDest->h_SectInfo, fn_h_SectInfoGetCurrentSector(hSource->hLinkedObject.p_stCharacter->h_SectInfo));
}

__inline unsigned char GAM_ucTestMiscFlag(struct tdstStandardGame_* p_stGame, unsigned char ucMask)
{
    return (p_stGame->ucMiscFlags & ucMask) ? 1 : 0;
}

__inline float GAM_xAbs(float x)
{
    float r;
    r = (float)fabs((double)(x));
    return r;
}

void fn_vToggleCinemascope(int bValue)
{
    if (bValue && (g_bCinemascopeOn != 1))
    {

        g_bCinemascopeOn = bValue;
        g_a2_ulSize[0] = 100;
        g_a2_ulSize[1] = 100;
        g_a2_ulPos[0] = 0;
        g_a2_ulPos[1] = 0;
    }

    else if (!bValue && (g_bCinemascopeOn == 1))
        g_bCinemascopeOn = -1;
}

void FUN_00447130(void)
{
    if (g_bCinemascopeOn)
    {
        g_a2_ulSize[1] = (unsigned int)((float)g_a2_ulSize[1] - (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * g_bCinemascopeOn * 0.1);
        if (g_a2_ulSize[1] < DAT_005be710)
            g_a2_ulSize[1] = DAT_005be710;
        if (g_a2_ulSize[1] > 100)
            g_a2_ulSize[1] = 100;
        g_a2_ulPos[1] = (100 - g_a2_ulSize[1]) / 2;
        if (g_a2_ulPos[1] > (100 - DAT_005be710) / 2)
            g_a2_ulPos[1] = (100 - DAT_005be710) / 2;
        GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(0, g_a2_ulSize, g_a2_ulPos);
        if ((g_bCinemascopeOn == -1) && (g_a2_ulSize[1] == 100))
            g_bCinemascopeOn = 0;
    }
}

void fn_vTreatDynamicHierarchy(struct HIE_tdstSuperObject_* hSuperObj, struct HIE_tdstSuperObject_* hMainChar, struct MTH3D_tdstVector_* p_stMainCharTranslation)
{
    struct tdstStandardGame_* hStdGame;
    struct tdstEngineObject_* p_stObj;
    struct HIE_tdstSuperObject_* hPrevChild;
    struct HIE_tdstSuperObject_* hNextChild;
    struct HIE_tdstSuperObject_* hChild;

    if (hSuperObj->ulTypeOfLinkedObject == 2)
    {
        p_stObj = hSuperObj->hLinkedObject.p_stCharacter;
        hStdGame = hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame;
        if (hStdGame == NULL
            || (!hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType
                && ((p_stObj->h_StandardGame->ucMiscFlags & 4) != 4
                    || p_stObj->h_StandardGame->ulLastTrame == g_stEngineStructure.stEngineTimer.ulTrameNumber)))
        {
            return;
        }
        HIE_fn_vPushMatrix(hSuperObj);
        if (!hStdGame->ucPlatFormType)
        {
            if (!g_stEngineStructure.bEngineFrozen || (hStdGame->ulCustomBits & 0x100000))
            {
                if (hSuperObj == hMainChar)
                    hStdGame->ucMiscFlags &= ~0x80;
                else if (hStdGame->ulCustomBits & 0x4C0000)
                    GAM_fn_vUpdateTooFarFlag(hSuperObj);
                fn_vTreatCharactersInSector(hSuperObj);
            }
            HIE_fn_bPopMatrix();
            HIE_fn_vPushMatrix(hSuperObj);
            if (hSuperObj == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()))
            {
                for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
                {
                    if (hChild->ulTypeOfLinkedObject == 2)
                    {
                        if (!CAM_fn_bSuperObjectIsACamera(hChild))
                            fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
                    }
                }
            }
        }
        else
        {
            for (hChild = hSuperObj->hLastElementDyn, hPrevChild = HIE_fn_hForceGetSuperObjectPrevBrother(hChild); hChild != NULL; hChild = hPrevChild, hPrevChild = HIE_fn_hForceGetSuperObjectPrevBrother(hPrevChild))
            {
                if (hChild->ulTypeOfLinkedObject == 2)
                {
                    if (!CAM_fn_bSuperObjectIsACamera(hSuperObj))
                        fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
                }
            }
        }
    }
    else
    {
        HIE_fn_vPushMatrix(hSuperObj);
        for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
        {
            if (hChild->ulTypeOfLinkedObject == 2)
            {
                if (!CAM_fn_bSuperObjectIsACamera(hChild))
                    fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
            }
        }
    }
    HIE_fn_bPopMatrix();
}

void fn_vTreatDynamicHierarchyOfPlatForms(struct HIE_tdstSuperObject_* hSuperObj)
{
    struct HIE_tdstSuperObject_* hSprObjCamera;
    struct HIE_tdstSuperObject_* hNextChild;
    struct HIE_tdstSuperObject_* hMainChar;
    struct tdstEngineObject_* p_stObj;
    struct tdstStandardGame_* hStdGame;
    struct HIE_tdstSuperObject_* hChild;

    hMainChar = NULL;
    hSprObjCamera = CAM_fn_hGetActiveCamera(0);
    if (hSprObjCamera != NULL)
        hMainChar = CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);
    HIE_fn_vPushMatrix(hSuperObj);
    for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) == HIE_C_ulActor)
        {
            hStdGame = M_GetMSHandle(hChild, StandardGame);
            p_stObj = (struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild);
            if (hStdGame && M_ObjectIsActive(p_stObj)
                && (!g_stEngineStructure.bEngineFrozen || !(fn_ulStandardGameGetCustomBits(hStdGame) ^ GAM_C_CustBitUnfreezable)))
            {
                if (!hStdGame->ucPlatFormType)
                    break;
                if (!M_ObjectIsAlreadyTreated(p_stObj))
                {
                    if (hChild == hMainChar)
                        fn_vStandardGameSetTooFar(hStdGame, FALSE);
                    else if (fn_ulStandardGameGetCustomBits(hStdGame) & (GAM_C_CustBitNoAnimPlayerWhenTooFar | GAM_C_CustBitNoAIWhenTooFar | GAM_C_CustBitNoMecaWhenTooFar))
                        GAM_fn_vUpdateTooFarFlag(hChild);
                    HIE_fn_vPushMatrix(hChild);
                    fn_vTreatCharactersInSector(hChild);
                    HIE_fn_bPopMatrix();
                }
            }
        }
    }
    HIE_fn_bPopMatrix();
}

void fn_vTreatCameraHierarchy(struct HIE_tdstSuperObject_* hSuperObj, ACP_tdxBool bForcedActivity)
{
    struct HIE_tdstSuperObject_* hSprObjCamera;
    struct tdstStandardGame_* hStdGame;
    ACP_tdxBool bTmp = FALSE;
    struct tdstEngineObject_* p_stObj;
    struct HIE_tdstSuperObject_* hChild;
    long i;

    HIE_fn_vPushMatrix(hSuperObj);
    if ((HIE_fn_ulGetSuperObjectType(hSuperObj) == HIE_C_ulActor)
        &&
        (
          !g_stEngineStructure.bEngineFrozen
          || (fn_ulStandardGameGetCustomBits(M_GetMSHandle(hSuperObj, StandardGame)) & GAM_C_CustBitUnfreezable)
        ))
    {
        p_stObj = (struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hSuperObj);
        if (bForcedActivity)
            bTmp = TRUE;
        if (M_ObjectIsActivable(p_stObj) && (!M_ObjectIsAlreadyTreated(p_stObj)))
        {
            hSprObjCamera = CAM_fn_hGetActiveCamera(0);
            if (hSprObjCamera != NULL)
                CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);

            hStdGame = M_GetMSHandle(hSuperObj, StandardGame);
            if (hStdGame)
            {
                if (fn_ulStandardGameGetCustomBits(hStdGame) & (GAM_C_CustBitNoAnimPlayerWhenTooFar | GAM_C_CustBitNoAIWhenTooFar | GAM_C_CustBitNoMecaWhenTooFar))
                    GAM_fn_vUpdateTooFarFlag(hSuperObj);
            }
            fn_vTreatCharactersInSector(hSuperObj);
            bTmp = TRUE;
        }
        HIE_fn_bPopMatrix();
        HIE_fn_vPushMatrix(hSuperObj);
    }
    HIE_M_ForEachChildOf(hSuperObj, hChild, i)
    {
        fn_vTreatCameraHierarchy(hChild, bTmp);
    }
    HIE_fn_bPopMatrix();
}

void fn_vReputCharacterSuperObjectAtTheWorld(struct HIE_tdstSuperObject_* h_SupObject)
{
    struct HIE_tdstSuperObject_* h_Character = h_SupObject->hLinkedObject.p_stSuperObject;
    HIE_fn_vChangeFather(h_SupObject,
                         gp_stDynamicWorld,
                         *(unsigned char*)((char*)h_Character->hLinkedObject.p_stSuperObject + 0x28));
}

void fn_vRecurseDestructChildLink(struct HIE_tdstSuperObject_ *_hSuperObjRoot)
{
    struct HIE_tdstSuperObject_ *hChild, *hNextChild, *hPlatformChild, *hPlatformNextChild;

    for (hChild = _hSuperObjRoot->hFirstElementDyn,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild);
         hChild != (struct HIE_tdstSuperObject_ *)0;
         hChild = hNextChild,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild))
    {
        if (hChild->ulTypeOfLinkedObject == 2  )
        {
            if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild, StandardGame)) == 0)
                break;

            for (hPlatformChild = hChild->hFirstElementDyn,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild);
                 hPlatformChild != (struct HIE_tdstSuperObject_ *)0;
                 hPlatformChild = hPlatformNextChild,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild))
            {
                if (hPlatformChild->ulTypeOfLinkedObject == 2  )
                    HIE_fn_vChangeFather(hPlatformChild, _hSuperObjRoot, 0  );
            }
        }
    }
}

void fn_vDestructAllFatherSonLinks(void)
{
	struct HIE_tdstSuperObject_ *hChild, *hNextChild, *hMainCharacter;
	long xI;

	hMainCharacter = MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode());
	HIE_M_ForEachMovingChildOf(hMainCharacter,hChild,hNextChild,xI)
	{
		if( HIE_fn_ulGetSuperObjectType(hChild)==HIE_C_ulActor )
		{
			HIE_fn_vChangeFather(hChild,gp_stDynamicWorld, fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild,StandardGame)));
		}
	}

	fn_vRecurseDestructChildLink(gp_stDynamicWorld);

	fn_vRecurseDestructChildLink(gp_stInactiveDynamicWorld);
}

long GAM_fn_lGetNbPersoActivableInSector(struct HIE_tdstSuperObject_ *hSector)
{
	long lNbPerso=0;
	struct SECT_tdstListOfSOCharacters_* hCharacterList;
	int i;

	SECT_M_ForEachCharListInSector(hSector,hCharacterList,i) {
		if( M_ObjectIsActivable((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(SECT_GetCharacterInList(hCharacterList))) )
			lNbPerso++;
	}

	return lNbPerso;
}

long GAM_fn_lGetNbPersoActive()
{
    struct HIE_tdstSuperObject_ *hActiveSector;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hActivityList;
    long lNbPerso;
    int i;

    hActiveSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo));
    lNbPerso = GAM_fn_lGetNbPersoActivableInSector(hActiveSector);
    for (i = hActiveSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityList = hActiveSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, hActivityList = hActivityList->hNextBrotherSLk)
    {
        lNbPerso += GAM_fn_lGetNbPersoActivableInSector(hActivityList->hPointerOfSectorSO);
    }
    return lNbPerso;
}

unsigned char GAM_fn_bIsCharacterActive(struct HIE_tdstSuperObject_* hSuperObj)
{
    return (unsigned char)((hSuperObj->hFatherDyn == gp_stDynamicWorld || hSuperObj->hFatherDyn->hFatherDyn == gp_stDynamicWorld) && ((unsigned char)((((hSuperObj->ulTypeOfLinkedObject != 2) ? NULL : hSuperObj->hLinkedObject.p_stCharacter)->h_StandardGame->ucMiscFlags & 4) ? 1 : 0) == 1));
}

void fn_vClearDynamicHierarchy(struct HIE_tdstSuperObject_* _hSOCurrentSector)
{
    char cCounter;
    struct HIE_tdstSuperObject_* hNextCharacter;
    int i;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* param0;
    struct HIE_tdstSuperObject_* hCharacter;

    i = 0;
    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); hCharacter != NULL; i++, hCharacter = hNextCharacter, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter))
    {
        if (hCharacter->ulTypeOfLinkedObject == 2 && !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            HIE_fn_vIsolate(hCharacter);
            if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
            {
                struct HIE_tdstSuperObject_* hWorld = gp_stInactiveDynamicWorld;
                LST2_M_DynamicAddHead(hWorld, hCharacter);
            }
            else
            {
                struct HIE_tdstSuperObject_* hWorld = gp_stInactiveDynamicWorld;
                LST2_M_DynamicAddTail(hWorld, hCharacter);
            }
        }
    }
    if (_hSOCurrentSector != NULL)
    {
        cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;
        _hSOCurrentSector->hLinkedObject.p_stSector->cCounter = cCounter;
        for (i = _hSOCurrentSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, param0 = _hSOCurrentSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, param0 = param0->hNextBrotherSLk)
            param0->hPointerOfSectorSO->hLinkedObject.p_stSector->cCounter = cCounter;
    }
}

void fn_vDesinitInactivePerso(void)
{
    struct HIE_tdstSuperObject_* hCharacter;
    struct HIE_tdstSuperObject_* hChild;

    for (hCharacter = gp_stInactiveDynamicWorld->hFirstElementDyn; hCharacter != NULL; hCharacter = hCharacter->hNextBrotherDyn)
    {
        if (((unsigned char)((hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & 4) ? 1 : 0)) == 1)
        {
            if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
            {
                for (hChild = hCharacter->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
                {
                    if (hChild->ulTypeOfLinkedObject == 2)
                    {
                        PLA_fn_vDesInitAllChildOfCharacter(hChild, hChild->hLinkedObject.p_stCharacter);
                        hChild->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~4;
                        SND_fn_vKillObjectSound2(hChild, g_lSoundObjectTypeAnim);
                    }
                }
            }
            PLA_fn_vDesInitAllChildOfCharacter(hCharacter, hCharacter->hLinkedObject.p_stCharacter);
            hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~4;
            SND_fn_vKillObjectSound2(hCharacter, g_lSoundObjectTypeAnim);
        }
    }
}

void GAM_vActivateActor(struct HIE_tdstSuperObject_* hActor, unsigned char _bIsAnInit)
{
    struct tdstEngineObject_* p_stCharacter;
    struct tdstStandardGame_* p_stStandardGame;

    p_stCharacter = hActor->hLinkedObject.p_stCharacter;
    p_stStandardGame = p_stCharacter->h_StandardGame;
    if (fn_bf1StandardGameGetIsActivable(p_stStandardGame) == TRUE
        && p_stStandardGame->ucImportance <= g_stEngineStructure.ucCurrentImportance
        && !((!_bIsAnInit || (fn_bf1StandardGameGetIsDesactivateAtAll(p_stStandardGame) && p_stStandardGame->eInitFlagWhenDeadOrTaken >= 2)) && fn_bf1StandardGameGetIsDesactivateAtAll(p_stStandardGame))
        && hActor->hFatherDyn == gp_stInactiveDynamicWorld)
    {
        if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hActor, StandardGame)))
        {
            struct HIE_tdstSuperObject_* hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hActor);
            HIE_M_vAddHead(hWorld, hActor);
        }
        else
        {
            struct HIE_tdstSuperObject_* hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hActor);
            HIE_M_vAddTail(hWorld, hActor);
        }
        p_stCharacter->h_StandardGame->ucMiscFlags |= 4;
    }
}

void FUN_004529f0(struct HIE_tdstSuperObject_* hSectorSO)
{
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hNode;
    long i;

    SECT_fn_cSetWantedActivity(hSectorSO, 0);
    SECT_M_ForEachActivityNodeInActivityInteractionList(hSectorSO, hNode, i)
        SECT_fn_cSetWantedActivity(hNode->hPointerOfSectorSO, 0);
}

void FUN_00452a30(struct HIE_tdstSuperObject_* hSectorSO)
{
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hNode;
    long i;

    SECT_fn_cSetWantedActivity(hSectorSO, 1);
    SECT_M_ForEachActivityNodeInActivityInteractionList(hSectorSO, hNode, i)
        SECT_fn_cSetWantedActivity(hNode->hPointerOfSectorSO, 1);
}

void FUN_00452a70(void)
{
    struct HIE_tdstSuperObject_ *p_stNode;

    for (p_stNode = SECT_fn_hGetActiveSectorListHead(); p_stNode; p_stNode = SECT_fn_hResolveSectorNextActivity(p_stNode))
        ;
}

void GAM_fn_vUpdateDynamicHierarchy_New(unsigned char _bIsAnInit)
{
    GAM_fn_vRemoveActorsFromNewlyInactiveSectors();
    GAM_fn_vAddActorsFromNewlyActiveSectors();
    GAM_fn_vAddAlwaysActiveActors(_bIsAnInit);
    fn_vDesinitInactivePerso();
}

void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void)
{
    struct HIE_tdstSuperObject_* hNextCharacter;
    struct HIE_tdstSuperObject_* hCharacter;

    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); hCharacter != NULL; hCharacter = hNextCharacter, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter))
    {
        if (hCharacter->ulTypeOfLinkedObject == 2 && !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            if (SECT_fn_bIsSectorNewlyInactive(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter,SectInfo))))
            {
                HIE_fn_vIsolate(hCharacter);
                if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
                {
                    struct HIE_tdstSuperObject_* hWorld = gp_stInactiveDynamicWorld;
                    HIE_M_vIsolate(hCharacter);
                    HIE_M_vAddHead(hWorld, hCharacter);
                }
                else
                {
                    struct HIE_tdstSuperObject_* hWorld = gp_stInactiveDynamicWorld;
                    HIE_M_vIsolate(hCharacter);
                    HIE_M_vAddTail(hWorld, hCharacter);
                }
                hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~4;
            }
        }
    }
}

void GAM_fn_vAddActorsFromNewlyActiveSectors(void)
{
    struct SECT_tdstListOfSOCharacters_* hCharacterList;
    struct HIE_tdstSuperObject_* hSectorSO;

    for (hSectorSO = SECT_fn_hGetActiveSectorListHead(); hSectorSO != NULL; hSectorSO = SECT_fn_hGetActiveSectorListNext(hSectorSO))
    {
        if (SECT_fn_bIsSectorNewlyActive(hSectorSO))
        {
            for (hCharacterList = hSectorSO->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn; hCharacterList != NULL; hCharacterList = hCharacterList->hNextBrotherDyn)
                GAM_vActivateActor(hCharacterList->hPointerOfCharacter, 1);
        }
    }
}

void GAM_fn_vAddAlwaysActiveActors(unsigned char _bIsAnInit)
{
    struct HIE_tdstSuperObject_* hFixSPO;
    char cCounter;
    unsigned char bNewSector;
    short xIndex;
    short xFixIndex;
    struct tdstAlwaysActiveCharacter_* hCharAlwaysActiveNode;
    struct HIE_tdstSuperObject_** p_hGenerator;
    struct HIE_tdstSuperObject_** p_hLastGenerator;
    struct HIE_tdstSuperObject_* hCharacter;

    cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;
    for (hCharAlwaysActiveNode = fn_hGetFirstAlwaysActiveCharNode(); hCharAlwaysActiveNode != NULL; hCharAlwaysActiveNode = fn_hGetNextAlwaysActiveCharNode(hCharAlwaysActiveNode, 1))
    {
        hCharacter = fn_hGetCharacterInAlwaysActiveCharacterNode(hCharAlwaysActiveNode);
        GAM_vActivateActor(hCharacter, _bIsAnInit);
    }
    hCharacter = g_stAlways.d_stAlwaysSuperObject;
    p_hGenerator = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator = p_hGenerator + g_stAlways.ulMaxNumberOfAlways;
    for (; p_hGenerator < p_hLastGenerator; p_hGenerator++, hCharacter++)
    {
        if (M_GetMSHandle(hCharacter, StandardGame) != NULL)
        {
            bNewSector = _bIsAnInit
                || (M_GetMSHandle(hCharacter, SectInfo) != NULL
                    && fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo)) != NULL
                    && fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo))->hLinkedObject.p_stSector->cCounter != cCounter);
            GAM_vActivateActor(hCharacter, bNewSector);
        }
    }
    xFixIndex = g_xFixIndex;
    for (xIndex = 0; xIndex < xFixIndex; xIndex++)
    {
        hFixSPO = HIE_fn_hGetElementFormFixViewport(xIndex);
        GAM_vActivateActor(hFixSPO, _bIsAnInit);
    }
}
