#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "acp_base.h"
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
#include "SAI.h"
#include "PLD.h"

struct tdstStandardGame_* __cdecl fn_h_StdGameRealAlloc(void);
void __cdecl fn_vStdGameInitValueSAI(struct tdstStandardGame_* h_StdGame);
void __cdecl fn_vStdGameSavedValueSAI(struct tdstStandardGame_* h_StdGame);
void __cdecl fn_vStdGamePlayerSavedValueSAI(struct tdstStandardGame_* h_StdGame);
void __cdecl fn_vStdGameFreeInitValueSAI(struct tdstStandardGame_* h_StdGame);
void __cdecl fn_vStdGamePlayerFreeInitValueSAI(struct tdstStandardGame_* h_StdGame);

#define C_TOOFARLIMIT_INIT          70
#define C_TRANSPARENCY_ZONE_MAX     80
#define C_TRANSPARENCY_ZONE_MIN     70
INLINE
void fn_vStandardGameSetAICustomBits(struct tdstStandardGame_* _hStdGame,unsigned long _ulAICustomBits)
    { _hStdGame->ulAICustomBits = _ulAICustomBits; }

static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
    struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
    MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

unsigned int fn_ulSectInfoSizeOf(void)
{
    return(sizeof(struct tdstSectInfo_));
}

void __cdecl fn_vStdGameAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_StandardGame!=NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_StandardGame = fn_h_StdGameRealAlloc();
    fn_vStdGameInitValueSAI(p_stObject->h_StandardGame);
}

struct tdstStandardGame_* __cdecl fn_h_StdGameRealAlloc(void)
{
    struct tdstStandardGame_* h_StdGame;

    h_StdGame = (struct tdstStandardGame_*)M_p_GameMallocInHLM(fn_ulStdGameSizeOf());
    fn_vStandardGameSetAICustomBits(h_StdGame,0);
    fn_vStandardGameSetTransparencyZoneMin(h_StdGame,C_TRANSPARENCY_ZONE_MIN);
    fn_vStandardGameSetTransparencyZoneMax(h_StdGame,C_TRANSPARENCY_ZONE_MAX);
    fn_vStandardGameSetIsDesactivateAtAll(h_StdGame,0);
    fn_vStandardGameSetIsActivable(h_StdGame,1);
    fn_vStandardGameSetHitPoints(h_StdGame,0);
    fn_vStandardGameSetHitPointsMax(h_StdGame,0);
    fn_vStandardGameSetTooFarLimit(h_StdGame,C_TOOFARLIMIT_INIT);
    fn_vStandardGameSetInitFlagWhenOutOfZone(h_StdGame,5);
    fn_vStandardGameSetInitFlagWhenDeadOrTaken(h_StdGame,2);
    return(h_StdGame);
}

void fn_vStdGameFree(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_StandardGame) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    fn_vStdGameFreeInitValueSAI(p_stObject->h_StandardGame);
    if (p_stObject == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->hLinkedObject.p_stCharacter)
        fn_vStdGamePlayerFreeInitValueSAI(p_stObject->h_StandardGame);
}

void fn_vStdGameInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
    struct MTH3D_tdstVector_ hPosition;
    struct MAT_tdstTransformation_* hMatrix;
    ACP_tdxBool                 bIsAnAlways;

    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_StandardGame==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_vStandardGameSetLastTrame(p_stObject->h_StandardGame,0);

    bIsAnAlways = (ACP_tdxBool)fn_ucIsAnAlwaysObject(p_stObject);

    if (eObjectInit == OTI_ReinitTheMap || eObjectInit == OTI_PlayerDead || (eObjectInit == OTI_MapLoaded && PLD_fn_bIsInFix(p_stObject)))
    {
        p_stObject->h_StandardGame->ulCustomBits = p_stObject->h_StandardGame->ulSaveCustomBits;
        p_stObject->h_StandardGame->ulAICustomBits = p_stObject->h_StandardGame->ulSaveAICustomBits;
    }

    switch(eObjectInit)
    {
    case OTI_ReinitTheMap:
        if(!fn_ucIsAnAlwaysModel(p_stObject))
        {
            fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame,0);
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,1);
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix,&hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject),&hPosition);
        }
        break;
    case OTI_AlwaysCreated:
        if(!fn_ucIsAnAlwaysModel(p_stObject))
        {
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,1);
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix,&hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject),&hPosition);
        }
        break;
    case OTI_PlayerDead:
        if( !fn_ucIsAnAlwaysModel(p_stObject) &&
            ( !fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame) || fn_bf1StandardGameGetIsActivable(p_stObject->h_StandardGame) )
          )
        {
            fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame,0);
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,1);
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix,&hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject),&hPosition);
        }
        break;
    case OTI_LoadSavedGame:
        if(!fn_ucIsAnAlwaysModel(p_stObject))
        {
            if (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == OI_NeverBackWhenTaken)
            {
                fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,(unsigned char)(!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame)));
            }
            hMatrix = fn_p_st3dDataGetAbsoluteMatrix(p_stObject->h_3dData);
            POS_fn_vGetTranslationVector(hMatrix,&hPosition);
            fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject),&hPosition);
        }
        break;
    case OTI_MapLoaded:
        fn_vStdGameSavedValueSAI(p_stObject->h_StandardGame);
        fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,1);
        if (fn_ulStandardGameGetCustomBits(p_stObject->h_StandardGame) & GAM_C_CustBitRayman)
            fn_vStdGamePlayerSavedValueSAI(p_stObject->h_StandardGame);
    case OTI_WhenGameStart:
        if (!fn_bIsAllSecondPassDone(p_stObject->h_StandardGame))
            fn_vStdGameInitValueSAI(p_stObject->h_StandardGame);
        break;
    }

    {
        struct tdstStandardGame_* h_StdGame = p_stObject->h_StandardGame;

        if (fn_ulStandardGameGetCustomBits(h_StdGame) & GAM_C_CustBitRayman)
        {
            if (eObjectInit == OTI_WhenGameStart)
            {
                h_StdGame->ucHitPoints = h_StdGame->ucSaveHitPoints;
            }
        }
        else
        {
            if (eObjectInit == OTI_ReinitTheMap || eObjectInit == OTI_PlayerDead || eObjectInit == OTI_WhenGameStart)
                h_StdGame->ucHitPoints = h_StdGame->ucSaveHitPoints;
        }

        if (eObjectInit == OTI_ReinitTheMap || eObjectInit == OTI_MapLoaded)
        {
            h_StdGame->ucMiscFlags = (unsigned char ) ( (h_StdGame->ucMiscFlags & ~GAM_C_SavedMiscFlags) | h_StdGame->ucSaveMiscFlags );
        }
    }
}

void fn_vStdGameDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_StandardGame==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_AlwaysCreated:
    case OTI_ReinitTheMap:
    case OTI_MapLoaded:
    case OTI_PlayerDead:
    case OTI_LoadSavedGame:
        fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame,0);
        break;
    }
}

void __cdecl fn_vStdGameInitValueSAI(struct tdstStandardGame_* h_StdGame)
{
    h_StdGame->ucSaveHitPoints    = h_StdGame->ucHitPoints;
    h_StdGame->ucSaveHitPointsMax = h_StdGame->ucHitPointsMax;
    h_StdGame->ucSaveMiscFlags    = (unsigned char)(h_StdGame->ucMiscFlags & GAM_C_SavedMiscFlags);
    h_StdGame->ulSaveCustomBits   = h_StdGame->ulCustomBits;
    h_StdGame->ulSaveAICustomBits = h_StdGame->ulAICustomBits;
}

void __cdecl fn_vStdGameSavedValueSAI(struct tdstStandardGame_* h_StdGame)
{

    if (h_StdGame->eInitFlagWhenDeadOrTaken == 5) {
        SAI_fn_bInsertBoolInTable(&h_StdGame->ucMiscFlags, 1, (SAI_tdeFlags)0x200);
    }
}

void __cdecl fn_vStdGamePlayerSavedValueSAI(struct tdstStandardGame_* h_StdGame)
{
    SAI_fn_bInsertCharInTable((void *)&h_StdGame->ucHitPoints, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bInsertCharInTable((void *)&h_StdGame->ucHitPointsMax, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bInsertCharInTable((void *)&h_StdGame->ucHitPointsMaxMax, SAI_ePlayerSaveCurrentValue);
}

void __cdecl fn_vStdGameFreeInitValueSAI(struct tdstStandardGame_* h_StdGame)
{

    if (h_StdGame->eInitFlagWhenDeadOrTaken == 5) {
        SAI_fn_bRemoveValueFromTable(&h_StdGame->ucMiscFlags, (SAI_tdeFlags)0x200);
    }
}

void __cdecl fn_vStdGamePlayerFreeInitValueSAI(struct tdstStandardGame_* h_StdGame)
{
    SAI_fn_bRemoveValueFromTable((void *)&h_StdGame->ucHitPoints, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bRemoveValueFromTable((void *)&h_StdGame->ucHitPointsMax, SAI_ePlayerSaveCurrentValue);
    SAI_fn_bRemoveValueFromTable((void *)&h_StdGame->ucHitPointsMaxMax, SAI_ePlayerSaveCurrentValue);
}

void fn_vSetHitPointsToInitValue(struct tdstEngineObject_* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPoints = _p_stObject->h_StandardGame->ucSaveHitPoints;
}

void fn_vSetHitPointsMaxToInitValue(struct tdstEngineObject_* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _p_stObject->h_StandardGame->ucSaveHitPointsMax;
}

void fn_vStdGameCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_StandardGame, _p_stObjectSrc->h_StandardGame, fn_ulStdGameSizeOf());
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

ACP_tdxBool fn_bStandardGameIsAPlatform(struct HIE_tdstSuperObject_* hSupObj)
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

float fn_xStandardGameGetCustomFloatSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex)
{
    struct tdstEngineObject_* p_stObject;
    float* p_xCustomFloat;
    struct tdstStandardGame_* p_stStandardGame;
    float xValue;
    if ((_lIndex < 2) && (_lIndex >= 0))

    { p_stObject = _hSO->hLinkedObject.p_stCharacter; p_stStandardGame = p_stObject->h_StandardGame; p_xCustomFloat = &p_stStandardGame->a_xCustomFloats[_lIndex]; xValue = *p_xCustomFloat; }

    else xValue = 0.0f; return xValue;
}

void fn_vStandardGameSetCustomFloatSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, float _xValue)
{
    struct tdstEngineObject_* p_stObject;
    struct tdstStandardGame_* p_stStandardGame;
    if ((_lIndex < 2) && (_lIndex >= 0))
    {
        float* p_xCustomFloat;
        p_stStandardGame = _hSO->hLinkedObject.p_stCharacter->h_StandardGame; p_xCustomFloat = &p_stStandardGame->a_xCustomFloats[_lIndex]; *p_xCustomFloat = _xValue;
    }
}

int fn_lStandardGameGetCustomLongSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex)
{
    if ((_lIndex < 2) && (_lIndex >= 0))
        return _hSO->hLinkedObject.p_stCharacter->h_StandardGame->a_lCustomLongs[_lIndex];
    return 0;
}

void fn_vStandardGameSetCustomLongSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, int _lValue)
{
    struct tdstEngineObject_* p_stObject;
    struct tdstStandardGame_* p_stStandardGame;
    if ((_lIndex < 2) && (_lIndex >= 0))
    {
        int* p_lCustomLong;
        p_stStandardGame = _hSO->hLinkedObject.p_stCharacter->h_StandardGame; p_lCustomLong = &p_stStandardGame->a_lCustomLongs[_lIndex]; *p_lCustomLong = _lValue;
    }
}

void fn_vStandardGameGetCustomVectorSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, struct MTH3D_tdstVector_* _p_stVec)
{
    struct MTH3D_tdstVector_* p_stTmpVec;

    if (_lIndex < 2 && _lIndex >= 0 && _p_stVec)
    {
        p_stTmpVec = &_hSO->hLinkedObject.p_stCharacter->h_StandardGame->a_stCustomVectors[_lIndex];
        MTH3D_M_vCopyVector(_p_stVec, p_stTmpVec);
    }
}

void fn_vStandardGameSetCustomVectorSO(struct HIE_tdstSuperObject_* _hSO, long _lIndex, struct MTH3D_tdstVector_* _p_stVec)
{
    struct MTH3D_tdstVector_* p_stTmpVec;

    if (_lIndex < 2 && _lIndex >= 0 && _p_stVec)
    {
        p_stTmpVec = &_hSO->hLinkedObject.p_stCharacter->h_StandardGame->a_stCustomVectors[_lIndex];
        MTH3D_M_vCopyVector(p_stTmpVec, _p_stVec);
    }
}

unsigned char fn_ucStdGameCheckValidity(struct HIE_tdstSuperObject_* _h_SprObj)
{
    return (unsigned char)(_h_SprObj->hLinkedObject.p_stCharacter->h_StandardGame != 0);
}
