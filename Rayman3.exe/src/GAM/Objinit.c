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
#include "SND.h"
#include "GLI.h"

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj);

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

struct stListOfFamiliesToLoad_ {
    unsigned char a_ucId[16];
    unsigned int u32NbElements;
};

struct stListOfFamiliesToLoad_ GAM_g_stTheListOfActorsToLoad;

struct stListOfFamiliesToLoad_ GAM_g_stTheListOfFamiliesToLoad;

struct HIE_tdstSuperObject_* fn_p_stFreeEngineSuperObject(struct HIE_tdstSuperObject_* p_stSuperObject);
struct tdstEngineObject_* FUN_00448b90(struct tdstEngineObject_* p_stObject);
void fn_vInitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType);
void fn_vDesinitOneObject(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjIniType);
void __cdecl fn_vKillEngineObjectNotAlways(struct tdstEngineObject_ *p_stObject);
void fn_vInitAllObjectTree(enum tdeObjectTreeInit_ eObjIniType, struct HIE_tdstSuperObject_* p_stSupObject);

static __inline
struct tdstFrame3d_ *fn_p_st3dDataGetCurrentFrame(MS_tdxHandleTo3dData h_3dData)
{
	return(&h_3dData->stFrame3d);
}

static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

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

void __cdecl fn_vDestroyAllHierarchy(struct HIE_tdstSuperObject_ *p_stSuperObject)
{
    struct HIE_tdstSuperObject_ *p_stChild;
    struct HIE_tdstSuperObject_ *p_stNextChild;

    p_stChild     = HIE_M_hFirstChild(p_stSuperObject);
    p_stNextChild = HIE_fn_hForceGetSuperObjectNextBrother(p_stChild);
    while (p_stChild != NULL)
    {
        fn_vDestroyAllHierarchy(p_stChild);
        p_stChild     = p_stNextChild;
        p_stNextChild = HIE_fn_hForceGetSuperObjectNextBrother(p_stNextChild);
    }

    HIE_fn_vIsolate(p_stSuperObject);

	switch (HIE_fn_ulGetSuperObjectType(p_stSuperObject))
	{
	case HIE_C_ulActor:
		if (!fn_ucIsAnAlwaysObject(M_GetEngineObject(p_stSuperObject)))
		{

			if (fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
				fn_vDesinitOneObject(M_GetEngineObject(p_stSuperObject),OTI_MapLoaded);
			else
				fn_p_stFreeEngineSuperObject(p_stSuperObject);
		}
		break;
	}
}

void fn_vRemoveCharactersFromTransitionSector(struct HIE_tdstSuperObject_* _hSprObjSector)
{
    struct SECT_tdstListOfSOCharacters_* hCharacter;
    struct SECT_tdstListOfSOCharacters_* hPrevChar;
    struct HIE_tdstSuperObject_* hCharacterSO;

    hPrevChar = NULL;
    for (hCharacter = _hSprObjSector->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn; hCharacter; hCharacter = hCharacter->hNextBrotherDyn)
    {
        if (hPrevChar)
        {
            LST2_M_DynamicIsolate(hPrevChar);
        }
        hPrevChar = hCharacter;
        hCharacterSO = hCharacter->hPointerOfCharacter;
        if (fn_bIsInFix(M_GetEngineObject(hCharacterSO)))
            hPrevChar = NULL;
        else
            fn_vKillEngineObjectNotAlways(M_GetEngineObject(hCharacterSO));
    }
    if (hPrevChar)
    {
        LST2_M_DynamicIsolate(hPrevChar);
    }
}

void fn_vRemoveWorldSectInfo(void)
{
    struct HIE_tdstSuperObject_* hNextCharacter;
    struct HIE_tdstSuperObject_* hCharacter;
    struct tdstEngineObject_* p_stObject;
    hCharacter = gp_stDynamicWorld->hFirstElementDyn; hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); while (hCharacter)
    {
        if (hCharacter->ulTypeOfLinkedObject == 2)
        {
            p_stObject = hCharacter->hLinkedObject.p_stCharacter;
            if (p_stObject->h_StandardGame->otObjectFamilyType == fn_otFindFamilyTypeOfFamilyTypeName("World"))
            {
                fn_vRemoveObjectInSectorList(hCharacter);
            }
        }
        hCharacter = hNextCharacter; hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); }
}

void fn_vPartiallyDestroyHierarchy(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    unsigned long ulType;
    struct HIE_tdstSuperObject_* p_stChild;
    struct HIE_tdstSuperObject_* p_stNextChild;

    ulType = HIE_fn_ulGetSuperObjectType(p_stSuperObject);
    if (ulType == HIE_C_ulActor && fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
        return;
    if (p_stSuperObject->xTransition && ulType != HIE_C_ulSuperObject)
        return;
    if (ulType == HIE_C_ulActor && M_GetMSHandle(p_stSuperObject,StandardGame)->otObjectFamilyType == fn_otFindFamilyTypeOfFamilyTypeName("World"))
        fn_vRemoveObjectInSectorList(p_stSuperObject);

    p_stChild     = HIE_M_hFirstChild(p_stSuperObject);
    p_stNextChild = HIE_fn_hForceGetSuperObjectNextBrother(p_stChild);
    while (p_stChild != NULL)
    {
        fn_vPartiallyDestroyHierarchy(p_stChild);
        p_stChild     = p_stNextChild;
        p_stNextChild = HIE_fn_hForceGetSuperObjectNextBrother(p_stNextChild);
    }
    if (ulType == HIE_C_ulSuperObject)
        return;

    HIE_fn_vIsolate(p_stSuperObject);
    switch (HIE_fn_ulGetSuperObjectType(p_stSuperObject))
    {
    case HIE_C_ulActor:
        if (!fn_ucIsAnAlwaysObject(M_GetEngineObject(p_stSuperObject)))
        {
            if (fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
                fn_vDesinitOneObject(M_GetEngineObject(p_stSuperObject), OTI_MapLoaded);
            else
                fn_p_stFreeEngineSuperObject(p_stSuperObject);
        }
        break;
    }
    if (HIE_fn_ulGetSuperObjectType(p_stSuperObject) == HIE_C_ulActor)
    {
        if (fn_ucIsAnAlwaysObject(M_GetEngineObject(p_stSuperObject)))
            return;
        if (!fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
            return;
        fn_vDesinitOneObject(M_GetEngineObject(p_stSuperObject), OTI_MapLoaded);
    }
}

struct HIE_tdstSuperObject_* fn_p_stFreeEngineSuperObject(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    if (p_stSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor)
        FUN_00448b90(p_stSuperObject->hLinkedObject.p_stCharacter);
    else
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x39, -1, 0xFF, 0xFF, NULL);
    return p_stSuperObject;
}

struct tdstEngineObject_* FUN_00448b90(struct tdstEngineObject_* p_stObject)
{
    int i;

    for (i = sizeof(struct tdstEngineObject_) / sizeof(void*) - 1; i >= 0; i--)
    {
        if (((void**)p_stObject)[i])
            g_a_stStructureHandleFunction[i].p_fn_vFreeFunction(p_stObject);
    }
    return p_stObject;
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

void fn_vForceActiveAnObject(struct tdstEngineObject_* p_stObject)
{
    struct MTH3D_tdstVector_ hPosition;
    struct MAT_tdstTransformation_* hMatrix;
    struct HIE_tdstSuperObject_* hFather;

    hFather = HIE_fn_hGetSuperObjectFather(M_GetSuperObject(p_stObject));
    if (hFather == gp_stInactiveDynamicWorld)
    {
        if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(M_GetSuperObject(p_stObject), StandardGame)))
        {
            struct HIE_tdstSuperObject_* hChild = M_GetSuperObject(p_stObject);
            struct HIE_tdstSuperObject_* hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hChild);
            HIE_M_vAddHead(hWorld, hChild);
        }
        else
        {
            struct HIE_tdstSuperObject_* hChild = M_GetSuperObject(p_stObject);
            struct HIE_tdstSuperObject_* hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hChild);
            HIE_M_vAddTail(hWorld, hChild);
        }
    }

    hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(HIE_fn_hGetSuperObjectFather(M_GetSuperObject(p_stObject)));
    {
        struct MTH3D_tdstVector_* p_stTrans = POS_fn_vGetTranslationVectorReadOnly(HIE_fn_hGetSuperObjectMatrix(M_GetSuperObject(p_stObject)));
        MTH3D_M_vCopyVector(&hPosition, p_stTrans);
    }
    MAT_fn_vApplyOnVertex(&hPosition, hMatrix, &hPosition);
    fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject), &hPosition);
    fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);
    M_ActivateObject(p_stObject);
    fn_v3dDataSetStartTime(p_stObject->h_3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    fn_v3dDataSetTimePreviousFrame(p_stObject->h_3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);

    if (fn_p_st3dDataGetCurrentFrame(p_stObject->h_3dData)->p_stArrayOfElts3d == NULL)
    {
        struct tdstAnim3d_* p_stCurrentAnim;

        if (fn_h3dDataGetCurrentState(p_stObject->h_3dData))
        {
            p_stCurrentAnim = fn_h3dDataGetCurrentState(p_stObject->h_3dData)->p_stAnim;
            if (p_stCurrentAnim)
            {
                fn_p_st3dDataGetCurrentFrame(p_stObject->h_3dData)->p_stAnim = NULL;
                fn_vAllocArrayOfElts3d(p_stObject->h_3dData, p_stCurrentAnim->ucMaxNumberOfElements);
            }
        }
        fn_p_st3dDataGetCurrentFrame(p_stObject->h_3dData)->p_stAnim = NULL;
    }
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
        fn_vInitAllObjectTree(OTI_MapLoaded, gp_stDynamicWorld);
    } else {
        fn_vInitAllObjectTree(OTI_MapLoaded, gp_stNewDynamicWorld);
    }
    fn_vInitAlwaysModel(OTI_MapLoaded);
}

void fn_vInitAllObjectsWorld(int eObjIniType)
{
    fn_vInitAllObjectTree(eObjIniType, gp_stDynamicWorld);
    fn_vInitAllObjectTree(eObjIniType, gp_stInactiveDynamicWorld);
}

void __cdecl fn_vReInitActorsWhenSectorBecomesActive(struct HIE_tdstSuperObject_ *_hSector)
{
	struct SECT_tdstListOfSOCharacters_ *hCharacterList, *hNextCharacterList;
	struct HIE_tdstSuperObject_ *hTreatCharacter;
	struct tdstEngineObject_ *p_stTreatObject;
	long j;

	for
	(
		j=LST2_M_DynamicGetNumberOfElements( &((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSector))->stListOfCharacters),(hCharacterList)=SECT_fn_hGetFirstCharListInSector(_hSector),
		(hNextCharacterList)=(hCharacterList)?SECT_fn_hGetNextCharListInSector(hCharacterList):NULL;
		hCharacterList&&j;
		j--,hCharacterList=hNextCharacterList,hNextCharacterList?hNextCharacterList=SECT_fn_hGetNextCharListInSector(hNextCharacterList):NULL
	)
	{
		hTreatCharacter = SECT_GetCharacterInList(hCharacterList);
		p_stTreatObject = (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hTreatCharacter);
		if(
			(fn_bf1StandardGameGetIsDesactivateAtAll(p_stTreatObject->h_StandardGame)
			 && ((fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stTreatObject->h_StandardGame) == OI_WhenPlayerGoOutOfActionZone)
				 ||
				 (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stTreatObject->h_StandardGame) == OI_Always)
				)
			)
			||
			(!fn_bf1StandardGameGetIsDesactivateAtAll(p_stTreatObject->h_StandardGame)
			 && (fn_eStandardGameGetInitFlagWhenOutOfZone(p_stTreatObject->h_StandardGame) == OI_WhenPlayerGoOutOfActionZone)
			)
		   )
		{
			if( !fn_ucIsAnAlwaysObject(p_stTreatObject) && (g_DEMO_KeybTest != 2) )
				fn_vInitOneObject(p_stTreatObject,OTI_WhenGoOutOfZone);
		}
	}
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

void fn_vSnifThePlayerIsDeadWithResurrectionAt(struct HIE_tdstSuperObject_* _hCharacterPositionOne, struct HIE_tdstSuperObject_* _hCharacterPositionTwo)
{
    struct HIE_tdstSuperObject_* hMaincharacter = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());

    g_stEngineStructure.bResurection = FALSE;

    if (_hCharacterPositionOne && hMaincharacter)
    {

        g_stEngineStructure.stMainCharacterPosition = *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(hMaincharacter,3dData));

        *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(hMaincharacter,3dData)) = *HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacterPositionOne);
        g_stEngineStructure.bResurection = TRUE;
    }
    else if (hMaincharacter)
    {

        g_stEngineStructure.stMainCharacterPosition = *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(hMaincharacter,3dData));
        g_stEngineStructure.bResurection = TRUE;
    }

    if (_hCharacterPositionTwo && g_stEngineStructure.h_StdCamCaracter)
    {

        g_stEngineStructure.stMainCameraPosition = *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter,3dData));

        *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter,3dData)) = *HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacterPositionTwo);
        g_stEngineStructure.bResurection = TRUE;
    }
    else if (g_stEngineStructure.h_StdCamCaracter)
    {

        g_stEngineStructure.stMainCameraPosition = *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter,3dData));
        g_stEngineStructure.bResurection = TRUE;
    }

    SND_fn_vKillAllObjectTypeSound( g_lSoundObjectTypeAnim );
    fn_vChangeEngineMode(EM_ModePlayerDead);
}

void __cdecl fn_vInitAllObjectsWhenPlayerDead(void)
{
    HIE_fn_vInitMatrixStack();
    fn_vInitAllObjectsWorld(OTI_PlayerDead);
    fn_vInitAlwaysModel(OTI_PlayerDead);
}

void fn_vInitAllObjectTree(enum tdeObjectTreeInit_ eObjIniType, struct HIE_tdstSuperObject_* p_stSupObject)
{
    struct tdstEngineObject_* p_stObject;
    struct HIE_tdstSuperObject_* p_stChild;
    unsigned int ulType;

    HIE_fn_vPushMatrix(p_stSupObject);
    *p_stSupObject->hGlobalMatrix = *(struct MAT_tdstTransformation_*)g_p_stCurrentMatrix;
    HIE_fn_vInvalidateOneGlobalMatrix(p_stSupObject);

    for (p_stChild = p_stSupObject->hFirstElementDyn; p_stChild; p_stChild = p_stChild->hNextBrotherDyn)
    {
        fn_vInitAllObjectTree(eObjIniType, p_stChild);
    }

    HIE_fn_bPopMatrix();

    p_stObject = p_stSupObject->hLinkedObject.p_stCharacter;
    ulType = p_stSupObject->ulTypeOfLinkedObject;

    if (!p_stObject && !(ulType & 0x101))
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0xA, -1, 0xFF, 0xFF, NULL);
    }

    if (ulType == 2)
    {
        switch (eObjIniType)
        {
        case OTI_ReinitTheMap:
            fn_vInitOneObject(p_stObject, eObjIniType);
            break;
        case OTI_MapLoaded:
        case OTI_LoadSavedGame:
            if (fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 0 || fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 1 || fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 2 || fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 3 || fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 4 || (fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 5 && !(unsigned char)((p_stObject->h_StandardGame->ucMiscFlags & 1) ? 1 : 0)))
            {
                if (eObjIniType == OTI_LoadSavedGame && fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 4)
                    fn_vInitOneObject(p_stObject, OTI_ReinitTheMap);
                else
                    fn_vInitOneObject(p_stObject, eObjIniType);
            }
            else
            {
                fn_vDesinitOneObject(p_stObject, eObjIniType);
            }
            {
                struct tdstFamilyList_* h_Family = p_stSupObject->hLinkedObject.p_stCharacter->h_3dData->h_Family;

                p_stSupObject->hVisualBoundingVolume = h_Family->hBoundingSphere;
                p_stSupObject->hCollideBoundingVolume = h_Family->hBoundingSphere;
            }
            break;
        case OTI_AlwaysCreated:
        case OTI_PlayerDead:
            if (fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 0 || fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 1 || fn_ucGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == 2 || (p_stObject->h_StandardGame->eInitFlagWhenDeadOrTaken == 5 && !(unsigned char)((p_stObject->h_StandardGame->ucMiscFlags & 1) ? 1 : 0)) || (p_stObject->h_StandardGame->eInitFlagWhenDeadOrTaken == 3 && !(unsigned char)((p_stObject->h_StandardGame->ucMiscFlags & 1) ? 1 : 0)))
            {
                fn_vInitOneObject(p_stObject, eObjIniType);
            }
            else
            {
                fn_vDesinitOneObject(p_stObject, eObjIniType);
            }
            break;
        default:
            Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0xB, -1, 0xFF, 0xFF, NULL);
            break;
        }
        HIE_fn_vPushMatrix(p_stSupObject);
        HIE_fn_bPopMatrix();
        if (p_stSupObject->hLinkedObject.p_stCharacter->h_Dynam)
            fn_vDynamInit(p_stObject, eObjIniType);
    }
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
