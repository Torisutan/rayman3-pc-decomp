#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"

struct GAM_PC_tdstMapLinkPos_
{
    long                                 lSubMapNumber;
    struct MAT_tdstTransformation_    *p_stPosition;
    struct GAM_PC_tdstMapLinkPos_       *p_stNext;
};

struct tdstSectInfo_* __cdecl fn_h_SectInfoRealAlloc(void);
void fn_vSectInfoInitForSingleCharacter(struct HIE_tdstSuperObject_* hCharacter,struct MTH3D_tdstVector_ * hPosition);
void fn_vInsertObjectInSectorList(struct HIE_tdstSuperObject_* hSector, struct HIE_tdstSuperObject_* hCharacter);
void fn_vInsertLightInSectorList(struct HIE_tdstSuperObject_* hSector, struct HIE_tdstSuperObject_* hCharacter);
void fn_vRemoveObjectInSectorList(struct HIE_tdstSuperObject_* hCharacter);

static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

unsigned int fn_ulMicroSizeOf(void)
{
    return sizeof(struct tdstMicro_);
}

void __cdecl fn_vSectInfoAlloc(struct tdstEngineObject_ *p_stObject)
{
	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_SectInfo!=NULL)
		M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

	p_stObject->h_SectInfo = fn_h_SectInfoRealAlloc();
}

struct tdstSectInfo_* __cdecl fn_h_SectInfoRealAlloc(void)
{
	struct tdstSectInfo_* h_SectInfo;

	h_SectInfo = (struct tdstSectInfo_*)M_p_GameMallocInHLM(fn_ulSectInfoSizeOf());
	h_SectInfo->hNodeInSector = SECT_fn_hCreateElementLstCharacter();
	return(h_SectInfo);
}

void fn_vSectInfoFree(struct tdstEngineObject_* p_stObject)
{
    p_stObject->h_SectInfo = NULL;
}

void fn_vSectInfoInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    struct tdstMSLight_* hLight;
    struct HIE_tdstSuperObject_* h_SO;
    struct MTH3D_tdstVector_* p_stPosition;

    fn_vPushAllocModeAccordingToEngineObject(p_stObject);

    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_SectInfo) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    switch (eObjectInit)
    {
    case OTI_MapLoaded:
        p_stObject->h_SectInfo->hCurrentSector = NULL;
    case OTI_LoadSavedGame:
    case OTI_ReinitTheMap:
    case OTI_PlayerDead:
        if (fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame))
        {
            p_stObject->h_SectInfo->hSectorSynchroCharacter = NULL;
            fn_vSectInfoInitForSingleCharacter(fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame), p_stPosition = (struct MTH3D_tdstVector_*)&p_stObject->h_3dData->stGLIObjectMatrix.stTransformMatrix.stCol_3);
            MTH3D_M_vCopyVector(&p_stObject->h_SectInfo->stPreviousPosition, p_stPosition);
        }
        break;
    case OTI_AlwaysCreated:
        if (fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame))
        {
            p_stObject->h_SectInfo->hSectorSynchroCharacter = NULL;
            h_SO = fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame);
            p_stPosition = (struct MTH3D_tdstVector_*)&h_SO->hGlobalMatrix->stTransformMatrix.stCol_3;
            fn_vInsertObjectInSectorList(p_stObject->h_SectInfo->hCurrentSector, h_SO);
            SECT_fn_vSetCharacterPointerInCharacterList(p_stObject->h_SectInfo->hNodeInSector, h_SO);
            MTH3D_M_vCopyVector(&p_stObject->h_SectInfo->stPreviousPosition, p_stPosition);
            hLight = h_SO->hLinkedObject.p_stCharacter->h_MSLight;
            if (hLight)
                SECT_fn_vSetHandleOfLightsInDNMLightsList(fn_hMSLightGetLightNodeInSector(hLight), fn_p_stMSLightGetLight(hLight));
        }
        break;
    }

    GAM_fn_vPopAllocMode();
}

void fn_vSectInfoDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_SectInfo) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    switch (eObjectInit)
    {
    case OTI_MapLoaded:
    case OTI_ReinitTheMap:
    case OTI_LoadSavedGame:
    case OTI_AlwaysCreated:
    case OTI_PlayerDead:
        if (fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame))
            fn_vRemoveObjectInSectorList(fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame));
        break;
    }
}

void fn_vSectInfoInitForSingleCharacter(struct HIE_tdstSuperObject_* hCharacter,struct MTH3D_tdstVector_ * hPosition)
{
	struct HIE_tdstSuperObject_* testSO;
	struct tdstSectInfo_* hSectInfo;
	struct tdstMSLight_* hLight;

	hSectInfo = M_GetMSHandle(hCharacter,SectInfo);

	testSO = (struct HIE_tdstSuperObject_*)SECT_fn_hResearchInWhatSectorIAm(SECT_hFatherSector,hPosition);


	hSectInfo->hCurrentSector = testSO ? testSO : HIE_fn_hGetChildNumber(SECT_hFatherSector,HIE_fn_lGetNumberOfChildren(SECT_hFatherSector)-1);

	SECT_fn_vSetCharacterPointerInCharacterList(hSectInfo->hNodeInSector, hCharacter);

	if( (hLight = M_GetMSHandle(hCharacter,MSLight)) != 0 )
	{
		SECT_fn_vSetHandleOfLightsInDNMLightsList(
			fn_hMSLightGetLightNodeInSector(hLight),
			fn_p_stMSLightGetLight(hLight)
			);
	}


	fn_vInsertObjectInSectorList(hSectInfo->hCurrentSector,hCharacter);
}

void fn_vInsertObjectInSectorList(struct HIE_tdstSuperObject_* hSector, struct HIE_tdstSuperObject_* hCharacter)
{
    struct tdstSectInfo_* p_stSectInfo;

    p_stSectInfo = hCharacter->hLinkedObject.p_stCharacter->h_SectInfo;
    SECT_fn_vIsolateCharListNode(p_stSectInfo->hNodeInSector);

    if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
        SECT_fn_vAddHeadCharListNode(hSector, p_stSectInfo->hNodeInSector);
    else
        SECT_fn_vAddTailCharListNode(hSector, p_stSectInfo->hNodeInSector);

    if (hCharacter->hLinkedObject.p_stCharacter->h_MSLight)
        fn_vInsertLightInSectorList(hSector, hCharacter);
}

void fn_vInsertLightInSectorList(struct HIE_tdstSuperObject_* hSector, struct HIE_tdstSuperObject_* hCharacter)
{
    struct tdstMSLight_* hMSLight;

    hMSLight = hCharacter->hLinkedObject.p_stCharacter->h_MSLight;

    if (fn_bMSLightGetLocalLight(hMSLight))
    {
        if (fn_bMSLightGetOnlyLocalLight(hMSLight)) hCharacter->ulFlags |= 0x20000; else hCharacter->ulFlags &= ~0x20000;
        return;
    }

    SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(hMSLight));
    SECT_fn_vAddTailDNMLightsListNode(hSector, fn_hMSLightGetLightNodeInSector(hMSLight));
}

void fn_vRemoveObjectInSectorList(struct HIE_tdstSuperObject_* hCharacter)
{
    SECT_fn_vIsolateCharListNode(((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter))->h_SectInfo->hNodeInSector);
    if (((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter))->h_MSLight)
    {
        SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter))->h_MSLight));
    }
}

struct HIE_tdstSuperObject_* fn_h_SectInfoGetCurrentSector(struct tdstSectInfo_* h_SectInfo)
{
    return h_SectInfo->hCurrentSector;
}

void fn_vSectInfoSetCurrentSector(struct tdstSectInfo_* h_SectInfo, struct HIE_tdstSuperObject_* hCurrentSector)
{
    h_SectInfo->hCurrentSector = hCurrentSector;
}

struct HIE_tdstSuperObject_* GAM_fn_hGetCurrentSector(struct HIE_tdstSuperObject_* _hCharacter)
{
    if (_hCharacter->ulTypeOfLinkedObject != 2)
        return 0;
    else
        return _hCharacter->hLinkedObject.p_stCharacter->h_SectInfo ? fn_h_SectInfoGetCurrentSector(_hCharacter->hLinkedObject.p_stCharacter->h_SectInfo) : 0;
}

void fn_vSectInfoLaunchEventsFromS1ToS2(struct HIE_tdstSuperObject_* _hSector1,struct HIE_tdstSuperObject_* _hSector2)
{
	unsigned long  ulI;
	struct SCT_tdstListOfSoundEvent_* hSoundEventList;
	union _SND_tduRefEvt stEvent;

	SCT_M_ForEachSoundEventNodeInSoundEventList(_hSector2,hSoundEventList,ulI)
	{
		if( SCT_fn_hGetSectorInSoundEventList(hSoundEventList) == _hSector1 ||
			SCT_fn_hGetSectorInSoundEventList(hSoundEventList) == NULL)
		{


			stEvent.pstPtr = SCT_fn_uGetSoundEventInSoundEventList(hSoundEventList);
			SND_fn_s32SendRequestSound(-1,-1,g_lSoundObjectTypeMusic,stEvent,0,NULL);
		}
	}
}

void GAM_fn_vSectInfoTestChangeSectorForCharacter(struct HIE_tdstSuperObject_ * _hCharacter)
{
    struct tdstSectInfo_ * p_stSectInfo;
    struct MTH3D_tdstVector_ stCurrentPosition;
    struct HIE_tdstSuperObject_ * hSector;
    struct HIE_tdstSuperObject_ * hPreviousSector;
    struct MTH3D_tdstVector_ stCurrentRaisedPosition;
    struct MTH3D_tdstVector_ stPreviousRaisedPosition;
    struct MTH3D_tdstVector_ stAdding;
    struct MTH3D_tdstVector_ a2_stColons[2];

    p_stSectInfo = _hCharacter->hLinkedObject.p_stCharacter->h_SectInfo;

    if (p_stSectInfo->hSectorSynchroCharacter)
    {
        hSector = p_stSectInfo->hSectorSynchroCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hCurrentSector;
        hPreviousSector = p_stSectInfo->hCurrentSector;
        POS_fn_vGetTranslationVector(_hCharacter->hGlobalMatrix, &stCurrentPosition);
    }
    else
    {
        MAT_fn_vGetRotationVectors(_hCharacter->hGlobalMatrix, a2_stColons, a2_stColons + 1, &stAdding);
        MTH3D_M_vMulScalarVector(&stAdding, 0.2f, &stAdding);

        POS_fn_vGetTranslationVector(_hCharacter->hGlobalMatrix, &stCurrentPosition);
        hSector = p_stSectInfo->hCurrentSector;
        hPreviousSector = p_stSectInfo->hCurrentSector;
        MTH3D_M_vCopyVector(&stCurrentRaisedPosition, &stCurrentPosition);
        MTH3D_M_vCopyVector(&stPreviousRaisedPosition, &p_stSectInfo->stPreviousPosition);
        MTH3D_M_vAddVector(&stCurrentRaisedPosition, &stCurrentRaisedPosition, &stAdding);
        MTH3D_M_vAddVector(&stPreviousRaisedPosition, &stPreviousRaisedPosition, &stAdding);
        SCT_fn_vTestChangeSectorWithHistory(&stPreviousRaisedPosition, &stCurrentRaisedPosition, &hSector);
    }

    if (hSector != p_stSectInfo->hCurrentSector)
    {
        if (_hCharacter == g_hCharacterLauchingSoundEvents)
            fn_vSectInfoLaunchEventsFromS1ToS2(p_stSectInfo->hCurrentSector, hSector);
        p_stSectInfo->hCurrentSector = hSector;

        if (!fn_ucIsAnAlwaysObject((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(_hCharacter)) &&
            !fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(_hCharacter) &&
            p_stSectInfo->hCurrentSector->hLinkedObject.p_stSector->cCurrentActivity != 1)
        {
            HIE_fn_vIsolate(_hCharacter);
            if (_hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
            {
                HIE_fn_vSuperObjectAddHead(gp_stInactiveDynamicWorld, _hCharacter);
            }
            else
            {
                HIE_fn_vSuperObjectAddTail(gp_stInactiveDynamicWorld, _hCharacter);
            }
            _hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~0x4;
        }

        fn_vInsertObjectInSectorList(p_stSectInfo->hCurrentSector, _hCharacter);
        if (MC_fn_ucIsCharacterInMainCharacterList(_hCharacter))
            fn_vInitObjectsWhenPlayerChangeSector(_hCharacter, p_stSectInfo->hCurrentSector, hPreviousSector);
    }
    MTH3D_M_vCopyVector(&p_stSectInfo->stPreviousPosition, &stCurrentPosition);
}

void GAM_fn_vSetObjectSectorSynchro(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* hSynchroCharacter)
{
    struct MTH3D_tdstVector_* p_stPosition;

    hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hSectorSynchroCharacter = hSynchroCharacter;

    if (hSynchroCharacter == NULL)
    {
        p_stPosition = POS_fn_p_stGetTranslationVector(&hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix);
        fn_vSectInfoInitForSingleCharacter(hCharacter, p_stPosition);
        MTH3D_M_vCopyVector(&hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->stPreviousPosition, p_stPosition);
    }
}

struct MAT_tdstTransformation_ *__cdecl GAM_fn_hGetSubMapPosition(long lSubMap, long lEntry)
{
    long lSubMapNumber;
    struct GAM_PC_tdstMapLinkPos_ *p_stLink;

    lSubMapNumber = GAM_M_MakeSubMapNumber(lSubMap, lEntry);
    for (p_stLink = gs_hFirstSubMapPosition; p_stLink != NULL; p_stLink = p_stLink->p_stNext)
    {
        if (p_stLink->lSubMapNumber == lSubMapNumber)
            return p_stLink->p_stPosition;
    }
    return NULL;
}
