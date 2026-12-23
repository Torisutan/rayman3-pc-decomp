#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "FMN.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "SAI.h"

enum tdeObjectinitInit_
{
	OI_WhenPlayerGoOutOfActionZone = 0,
	OI_Always,
	OI_WhenPlayerIsDead,
	OI_WhenMapJustLoaded,
	OI_WhenSavedGameJustLoaded,
	OI_NeverBackWhenTaken,
	OI_NumberOfObjectInit,
	OI_WhenGeneratorIsDesactivated
};
void __cdecl fn_vKillEngineObjectNotAlways(struct tdstEngineObject_ *p_stObject);

void fn_vInitAllObjectsWorld(int eObjIniType);

struct stListOfFamiliesToLoad_ {
    unsigned char a_ucId[16];
    unsigned int u32NbElements;
};

struct stListOfFamiliesToLoad_ GAM_g_stTheListOfActorsToLoad;

struct stListOfFamiliesToLoad_ GAM_g_stTheListOfFamiliesToLoad;

static __inline unsigned char fn_ucGetInitFlagWhenDeadOrTaken(struct tdstStandardGame_* h_StdGame)
{
    return h_StdGame->eInitFlagWhenDeadOrTaken;
}

static __inline void HIE_vChangeFatherAsFirstChild(struct HIE_tdstSuperObject_* hFatherSupObj, struct HIE_tdstSuperObject_* hSupObj)
{
    LST2_M_DynamicAddHead(hFatherSupObj, hSupObj);
}

static __inline void HIE_vChangeFatherAsLastChild(struct HIE_tdstSuperObject_* hFatherSupObj, struct HIE_tdstSuperObject_* hSupObj)
{
    LST2_M_DynamicAddTail(hFatherSupObj, hSupObj);
}

static __inline struct tdstFrame3d_* fn_p_stGetFrame3d(struct tdst3dData_* h_3dData)
{
    return &h_3dData->stFrame3d;
}

static __inline void fn_vFreeOneObject(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    int i;
    struct tdstEngineObject_* p_stObject;

    if (p_stSuperObject->ulTypeOfLinkedObject == 2)
    {
        p_stObject = p_stSuperObject->hLinkedObject.p_stCharacter;
        for (i = 10; i >= 0; i--)
        {
            if (((void**)p_stObject)[i] != 0)
            {
                g_a_stStructureHandleFunction[i].p_fn_vFreeFunction(p_stObject);
            }
        }
    }
    else
    {
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x39, -1, 0xFF, 0xFF, NULL);
    }
}

static __inline void fn_vKillEngineObject(struct tdstEngineObject_* p_stObject)
{
    PLA_fn_vDesInitAllChildOfCharacter(fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame), p_stObject);
    if (!(unsigned char)((p_stObject->h_StandardGame->ucMiscFlags & 1) ? 1 : 0))
    {
        p_stObject->h_StandardGame->ucMiscFlags |= 1;
        if (p_stObject->h_StandardGame->eInitFlagWhenDeadOrTaken == 5)
            p_stObject->h_StandardGame->ucMiscFlags &= 0xFD;
        else
            p_stObject->h_StandardGame->ucMiscFlags |= 2;
        if (p_stObject->h_StandardGame->eInitFlagWhenDeadOrTaken == 1)
            fn_vInitOneObject(p_stObject, 4);
        else
            p_stObject->h_StandardGame->ucMiscFlags &= 0xFB;
    }
    SND_fn_vKillObjectSound2(fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame), g_lSoundObjectTypeAnim);
}

void fn_vInitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType)
{
    int i;

    if (!p_stObject->h_3dData || !p_stObject->h_StandardGame)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0xC, -1, 0xFF, 0xFF, NULL);
    }
    if (p_stObject->h_StandardGame->otObjectFamilyType == -1)
    {
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x47, -1, 0, 0, NULL); Erm_fn_ClearLastError(0);
    }
    for (i = 0; i < sizeof(struct tdstEngineObject_) / sizeof(void*); i++)
    {
        if (((void**)p_stObject)[i] != 0)
            g_a_stStructureHandleFunction[i].p_fn_vInitFunction(p_stObject, eObjIniType);
    }
    if (eObjIniType == OTI_MapLoaded)
        p_stObject->h_StandardGame->ucMiscFlags |= 8;
}

void fn_vDesinitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType)
{
    int i;

    if (!p_stObject->h_3dData || !p_stObject->h_StandardGame)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0xC, -1, 0xFF, 0xFF, NULL);
    }
    if (p_stObject->h_StandardGame->otObjectFamilyType == -1)
    {
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x47, -1, 0, 0, NULL); Erm_fn_ClearLastError(0);
    }
    for (i = 0; i < sizeof(struct tdstEngineObject_) / sizeof(void*); i++)
    {
        if (((void**)p_stObject)[i] != 0)
            g_a_stStructureHandleFunction[i].p_fn_vDesinitFunction(p_stObject, eObjIniType);
    }
}

void fn_vInitAllObjectsWhenNewGameStart(void)
{
}

void __cdecl fn_vDesactiveAnObject(struct tdstEngineObject_ *p_stObject)
{
    PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject), p_stObject);
    SND_fn_vKillObjectSound2((long)M_GetSuperObject(p_stObject), g_lSoundObjectTypeAnim);

    if (!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame) && M_ObjectIsActivable(p_stObject))
    {
        fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 0);
        fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame, 0);
        M_UnactivateObject(p_stObject);
    }
}

void __cdecl fn_vKillEngineObjectNotAlways(struct tdstEngineObject_ *p_stObject)
{
    PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject), p_stObject);

    if (!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame))
    {

        fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame, 1);

        if (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == OI_NeverBackWhenTaken)
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 0);
        else
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);

        if (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == OI_Always)
            fn_vInitOneObject(p_stObject,OTI_Always);
        else
            M_UnactivateObject(p_stObject);
    }

    SND_fn_vKillObjectSound2((long)M_GetSuperObject(p_stObject), g_lSoundObjectTypeAnim);
}

void fn_vKillEngineObjectOrAlwaysByPointer(struct tdstEngineObject_ *p_stEngObj)
{
    struct tdstStandardGame_* hStdGame = p_stEngObj->h_StandardGame;

    if (hStdGame->otObjectFamilyType != C_InvalidObjectType)
    {
        if (hStdGame->otObjectPersonalType >= C_AlwaysObjectType)
            fn_vKillAlwaysByPersonalType(hStdGame->otObjectPersonalType);
        else
            fn_vKillEngineObjectNotAlways(p_stEngObj);
    }
    else
    {
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x38, -1, 0xff, 0xff, NULL);
    }
}

void fn_vInitAllObjectsWhenMapJustLoaded(void)
{
    HIE_fn_vInitMatrixStack();
    if (!fn_bLevelHadTransitionMemory()) {
        fn_vInitAllObjectTree(OTI_MapLoaded, (struct HIE_tdstSuperObject_*)gp_stDynamicWorld);
    } else {
        fn_vInitAllObjectTree(OTI_MapLoaded, (struct HIE_tdstSuperObject_*)gp_stNewDynamicWorld);
    }
    fn_vInitAlwaysModel(OTI_MapLoaded);
}

void fn_vInitAllObjectsWorld(int eObjIniType)
{
    fn_vInitAllObjectTree(eObjIniType, gp_stDynamicWorld);
    fn_vInitAllObjectTree(eObjIniType, gp_stInactiveDynamicWorld);
}

void fn_vInitObjectsWhenPlayerChangeSector(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* hCurrentSector, struct HIE_tdstSuperObject_* hPreviousSector)
{
    int j;
    int i;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hActivityListInActiveSector;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hActivityListInPreviousSector;
    unsigned char bSectorWasAndIsActive;

    for (i = hCurrentSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityListInActiveSector = hCurrentSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, hActivityListInActiveSector = hActivityListInActiveSector->hNextBrotherSLk)
    {
        bSectorWasAndIsActive = 0;
        if (hActivityListInActiveSector->hPointerOfSectorSO == hPreviousSector)
        {
            bSectorWasAndIsActive = 1;
        }
        else
        {
            for (j = hPreviousSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityListInPreviousSector = hPreviousSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; j > 0; j--, hActivityListInPreviousSector = hActivityListInPreviousSector->hNextBrotherSLk)
            {
                if (hActivityListInPreviousSector->hPointerOfSectorSO == hActivityListInActiveSector->hPointerOfSectorSO)
                    bSectorWasAndIsActive = 1;
            }
        }
        if (bSectorWasAndIsActive == 0)
            fn_vReInitActorsWhenSectorBecomesActive(hActivityListInActiveSector->hPointerOfSectorSO);
    }

    bSectorWasAndIsActive = 0;
    for (j = hPreviousSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityListInPreviousSector = hPreviousSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; j > 0; j--, hActivityListInPreviousSector = hActivityListInPreviousSector->hNextBrotherSLk)
    {
        if (hActivityListInPreviousSector->hPointerOfSectorSO == hCurrentSector)
            bSectorWasAndIsActive = 1;
    }
    if (bSectorWasAndIsActive == 0)
        fn_vReInitActorsWhenSectorBecomesActive(hCurrentSector);
}

void __cdecl fn_vForceReinitAllObjects(void)
{
    HIE_fn_vInitMatrixStack();
    fn_vInitAllObjectsWorld(OTI_ReinitTheMap);
    fn_vInitAlwaysModel(OTI_ReinitTheMap);
    CAM_fn_vReInitCameras();
}

void fn_vSnifThePlayerIsDead(void)
{
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    SND_fn_vKillAllObjectSound();
    fn_vChangeEngineMode(8);
}

static void FUN_00449530(struct stListOfFamiliesToLoad_* pList)
{
    pList->u32NbElements = 0;
}

static void GAM_vAddIdToLoad(struct stListOfFamiliesToLoad_* pList, unsigned char ucId)
{
    unsigned int i;
    for (i = 0; i < pList->u32NbElements; i++) {
        if (pList->a_ucId[i] == ucId)
            return;
    }
    pList->a_ucId[pList->u32NbElements++] = ucId;
}

static unsigned char GAM_bIsIdToLoad(struct stListOfFamiliesToLoad_* pList, unsigned char ucId)
{
    unsigned char bFound = 0;
    unsigned int i = 0;
    for (; !bFound && i < pList->u32NbElements; i++) {
        bFound = pList->a_ucId[i] == ucId;
    }
    return bFound;
}

void GAM_fn_vInitFamiliesToLoad(void)
{
    FUN_00449530(&GAM_g_stTheListOfFamiliesToLoad);
}

void GAM_fn_vSetFamilyToLoad(struct tdstFamilyList_* h_Family)
{
    unsigned char ucFamilyPermanentId;

    ucFamilyPermanentId = fn_ucFindFamilyIdOfFamilyType(h_Family->otObjectFamilyType);

    GAM_vAddIdToLoad(&GAM_g_stTheListOfFamiliesToLoad, ucFamilyPermanentId);
}

unsigned char GAM_fn_bIsFamilyToLoad(unsigned char ucFamilyId)
{
    return GAM_bIsIdToLoad(&GAM_g_stTheListOfFamiliesToLoad, ucFamilyId);
}

void GAM_fn_vInitActorsToLoad(void)
{
    FUN_00449530(&GAM_g_stTheListOfActorsToLoad);
}

void GAM_fn_vSetActorToLoad(struct tdstEngineObject_* p_stEngineObject)
{
    unsigned char ucActorPermanentId;

    ucActorPermanentId = fn_ucFindPersonalIdOfPersonalType(p_stEngineObject->h_StandardGame->otObjectPersonalType);

    GAM_vAddIdToLoad(&GAM_g_stTheListOfActorsToLoad, ucActorPermanentId);
}

unsigned char GAM_fn_bIsActorToLoad(unsigned char ucActorId)
{
    return GAM_bIsIdToLoad(&GAM_g_stTheListOfActorsToLoad, ucActorId);
}
