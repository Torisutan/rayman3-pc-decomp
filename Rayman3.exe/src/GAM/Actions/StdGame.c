#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "SAI.h"
#include "SCT.h"

__inline void fn_vStandardGameSetActive(struct tdstStandardGame_* h_StdGame, unsigned char bActive)
{
    if (bActive)
        h_StdGame->ucMiscFlags |= 2;
    else
        h_StdGame->ucMiscFlags &= ~2;
}

void fn_vStdGameDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_StandardGame) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    switch (eObjectInit)
    {
    case OTI_AlwaysCreated:
    case OTI_ReinitTheMap:
    case OTI_MapLoaded:
    case OTI_PlayerDead:
    case OTI_LoadSavedGame:
        p_stObject->h_StandardGame->ucMiscFlags &= ~2;
        break;
    }
}

void fn_vSetHitPointsToInitValue(struct tdstEngineObject_* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPoints = _p_stObject->h_StandardGame->ucSaveHitPoints;
}

void fn_vSetHitPointsMaxToInitValue(struct tdstEngineObject_* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _p_stObject->h_StandardGame->ucSaveHitPointsMax;
}

struct HIE_tdstSuperObject_* fn_h_StandardGameGetSuperObject(struct tdstStandardGame_* h_StdGame)
{
    return h_StdGame != NULL ? h_StdGame->h_SuperObject : NULL;
}

void fn_vStandardGameSetSuperObject(struct tdstStandardGame_* h_StdGame, struct HIE_tdstSuperObject_* h_SuperObject)
{
    h_StdGame->h_SuperObject = h_SuperObject;
    if (h_SuperObject != NULL)
    {
        h_SuperObject->hLinkedObject.p_stCharacter->h_3dData->p_stGLIObjectAbsoluteMatrix = h_SuperObject->hGlobalMatrix;
    }
}

unsigned int fn_ulStandardGameGetCustomBitsSO(struct HIE_tdstSuperObject_* hSupObj)
{
    return hSupObj->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits;
}

void fn_vStandardGameSetCustomBitsSO(struct HIE_tdstSuperObject_* hSupObj, unsigned int ulCustomBits)
{
    hSupObj->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits = ulCustomBits;
}

unsigned char fn_bStandardGameIsAPlatform(struct HIE_tdstSuperObject_* hSupObj)
{
    return (unsigned char)(hSupObj->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType == 1);
}

unsigned char fn_ucStandardGameGetTransparencyZoneMinSO(struct HIE_tdstSuperObject_* hSupObj)
{
    struct tdstStandardGame_* hStdGame;
    hStdGame = hSupObj->hLinkedObject.p_stCharacter->h_StandardGame;
    return hStdGame ? hStdGame->ucTransparencyZoneMin : 0x46;
}

unsigned char fn_ucStandardGameGetTransparencyZoneMaxSO(struct HIE_tdstSuperObject_* hSupObj)
{
    struct tdstStandardGame_* hStdGame;
    hStdGame = hSupObj->hLinkedObject.p_stCharacter->h_StandardGame;
    return hStdGame ? hStdGame->ucTransparencyZoneMax : 0x50;
}

unsigned char fn_ucStdGameCheckValidity(struct HIE_tdstSuperObject_* _h_SprObj)
{
    return (unsigned char)(_h_SprObj->hLinkedObject.p_stCharacter->h_StandardGame != 0);
}

unsigned int fn_ulSectInfoSizeOf(void)
{
    return(sizeof(struct tdstSectInfo_));
}
