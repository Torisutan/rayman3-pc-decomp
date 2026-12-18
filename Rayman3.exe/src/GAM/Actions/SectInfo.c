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
            *(int*)&p_stObject->h_SectInfo->stPreviousPosition.xX = *(int*)&p_stPosition->xX;
            *(int*)&p_stObject->h_SectInfo->stPreviousPosition.xY = *(int*)&p_stPosition->xY;
            *(int*)&p_stObject->h_SectInfo->stPreviousPosition.xZ = *(int*)&p_stPosition->xZ;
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
            *(int*)&p_stObject->h_SectInfo->stPreviousPosition.xX = *(int*)&p_stPosition->xX;
            *(int*)&p_stObject->h_SectInfo->stPreviousPosition.xY = *(int*)&p_stPosition->xY;
            *(int*)&p_stObject->h_SectInfo->stPreviousPosition.xZ = *(int*)&p_stPosition->xZ;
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

static __inline void* HIE_fn_hGetSuperObjectObject(struct HIE_tdstSuperObject_* _hSprObj)
{
    return _hSprObj->hLinkedObject.p_stCharacter;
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

void GAM_fn_vSetObjectSectorSynchro(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* hSynchroCharacter)
{
    struct MTH3D_tdstVector_* p_stPosition;

    hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hSectorSynchroCharacter = hSynchroCharacter;

    if (hSynchroCharacter == NULL)
    {
        p_stPosition = POS_fn_p_stGetTranslationVector(&hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix);
        fn_vSectInfoInitForSingleCharacter(hCharacter, p_stPosition);
        *(int*)&hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->stPreviousPosition.xX = *(int*)&p_stPosition->xX;
        *(int*)&hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->stPreviousPosition.xY = *(int*)&p_stPosition->xY;
        *(int*)&hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->stPreviousPosition.xZ = *(int*)&p_stPosition->xZ;
    }
}

unsigned int fn_ulMicroSizeOf(void)
{
    return sizeof(struct tdstMicro_);
}
