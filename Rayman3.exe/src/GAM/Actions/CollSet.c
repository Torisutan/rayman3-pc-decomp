#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "ERM.h"
#include "IPT.h"
#include "MEC.h"
#include "HMU.h"
#include "SAI.h"
#include "VID.h"
#include "SPO.h"

#define CS_M_SAIInitFlags            0x13u

struct tdstCollSet_* fn_h_CollSetRealAlloc(void);
struct tdstCsaList_* CS_fn_hGetActivationListInCollSet(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet);
void __cdecl fn_vCollSetInitValueSAI(void *hCollSet);
void __cdecl fn_vCollSetFreeInitValueSAI(void *hCollSet);

void CAM_fn_vLoadCameraConstants(void)
{

    struct CAM_tdstCameraConstants_ *pSrc = (struct CAM_tdstCameraConstants_*)((char*)&CAM_g_stCameraConstants + 0);
    CAM_g_stCameraConstants.xRayCameraSphereToGo1 = 0.35f;
    CAM_g_stCameraConstants.xRayCameraSphereToGo2 = 0.35f;
    CAM_g_stCameraConstants.xRayCameraSphereToSee1 = 0.1f;
    CAM_g_stCameraConstants.xRayCameraSphereToSee2 = 0.1f;
    CAM_g_stCameraConstants.xBaseAngleComputePosNormal = 0.7853982f;
    CAM_g_stCameraConstants.xBaseAngleComputePosFailure = 0.7853982f;
    CAM_g_stCameraConstants.xBaseCutAngle = 0.3926991f;
    CAM_g_stCameraConstants.xAverageForComputePos = 0.4f;
    CAM_g_stCameraConstants.xAverageForComputeLinearSpeed = 0.4f;
    CAM_g_stCameraConstants.xMinLinearSpeedCamera = 0.005f;
    CAM_g_stCameraConstants.xMinLinearSpeedTgtPerso = 0.01f;
    CAM_g_stCameraConstants.xMinAngularSpeedTgtPerso = 0.01f;
    CAM_g_stCameraConstants.xEpsilonDynTgtAngle = 0.7853982f;
    CAM_g_stCameraConstants.xEpsilonDynTgtFocalAngle = 0.19634954f;
    CAM_g_stCameraConstants.xEpsilonForEqualVectors = 0.5f;
    CAM_g_stCameraConstants.xOffsetMinDistPerso = 0.05f;
    CAM_g_stCameraConstants.xDistanceForNoCut = 5.0f;
    CAM_g_stCameraConstants.xNumRayCameraCanGo = 3;
    CAM_g_stCameraConstants.xNumRayCameraCanSee = 1;
    CAM_g_stCameraConstants.xTickTestVisibility = 4;
    CAM_g_stCameraConstants.xTickFindBetterPos = 20;
    CAM_g_stCameraConstants.xTickFindBetterPosIfNoMove = 60;
    CAM_g_stCameraConstants.xTickFailureCantSee = 60;
    CAM_g_stCameraConstants.xDynSpeed_LinearFactNorm = 3.0f;
    CAM_g_stCameraConstants.xDynSpeed_LinearMax = 10.0f;
    CAM_g_stCameraConstants.xDynSpeed_LinearMulPerso = 1.5f;
    CAM_g_stCameraConstants.xDynSpeed_AngularFactNorm = 3.0f;
    CAM_g_stCameraConstants.xDynSpeed_AngularMax = 3.0f;
    CAM_g_stCameraConstants.xDynSpeed_AngularMulPerso = 0.0f;
    CAM_g_stCameraConstants.xDynSpeed_TargetFactNorm = 4.0f;
    CAM_g_stCameraConstants.xDynSpeed_TargetMax = 10.0f;
    CAM_g_stCameraConstants.xDynSpeed_TargetMulPerso = 1.0f;
    CAM_g_stCameraConstants.xCutAngleFactorPos = 1.0f;
    CAM_g_stCameraConstants.xCutAngleFactorTgt = 1.0f;
    CAM_g_stCameraConstants.wFlags = 0;
    memcpy(&CAM_g_stCopyCameraConstants, pSrc, sizeof(struct CAM_tdstCameraConstants_));
}

void __cdecl fn_vCollSetAlloc(struct tdstEngineObject_ *p_stObject)
{

    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_CollSet!=NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_CollSet = fn_h_CollSetRealAlloc();
    fn_vCollSetInitValueSAI(p_stObject->h_CollSet);
}

struct tdstCollSet_* fn_h_CollSetRealAlloc(void)
{
    struct tdstCollSet_* h_CollSet;

    h_CollSet = (struct tdstCollSet_*)HMU_fn_p_vMalloc(sizeof(struct tdstCollSet_), 0);

    h_CollSet->ucCharacterPriority = 0;
    h_CollSet->hZddList = NULL;
    h_CollSet->hZdeList = NULL;
    h_CollSet->hZdmList = NULL;
    h_CollSet->hZdrList = NULL;
    h_CollSet->hZddActivationList = NULL;
    h_CollSet->hZdeActivationList = NULL;
    h_CollSet->hZdmActivationList = NULL;
    h_CollSet->hZdrActivationList = NULL;

    h_CollSet->stColliderInfo.ucColliderPriority = 0;

    h_CollSet->ulFBZddPriviligedZones = 0;
    h_CollSet->ulFBZdePriviligedZones = 0;
    h_CollSet->ulFBZdmPriviligedZones = 0;
    h_CollSet->ulFBZdrPriviligedZones = 0;
    h_CollSet->ucCollComputeFrequency = 1;

    return h_CollSet;
}

void fn_vCollSetFree(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_CollSet) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    fn_vCollSetFreeInitValueSAI(p_stObject->h_CollSet);
}

void fn_vCollSetInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        M_GameFatalError(E_uwGameMiniStructObjectNull);
    }
    if (!p_stObject->h_CollSet) {
        M_GameFatalError(E_uwGameMiniStructNull);
    }

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
    case OTI_MapLoaded:
    case OTI_LoadSavedGame:
        fn_vCollSetInitValueSAI(p_stObject->h_CollSet);
        p_stObject->h_CollSet->stColliderInfo.ucColliderPriority = 0;
        p_stObject->h_CollSet->ulFBZddPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdePriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdmPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdrPriviligedZones = 0;
        break;
    case OTI_ReinitTheMap:
    case OTI_PlayerDead:
        p_stObject->h_CollSet->stColliderInfo.ucColliderPriority = 0;
        p_stObject->h_CollSet->ulFBZddPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdePriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdmPriviligedZones = 0;
        p_stObject->h_CollSet->ulFBZdrPriviligedZones = 0;
        break;
    case OTI_AlwaysCreated:
        break;
    }
}

void fn_vCollSetDesinit(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_CollSet) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void __cdecl fn_vCollSetCopyClone(struct tdstEngineObject_ * _p_stObjectDest,
                                      struct tdstEngineObject_ * _p_stObjectSrc)
{

    memcpy(_p_stObjectDest->h_CollSet,
           _p_stObjectSrc->h_CollSet,
           fn_ulCollSetSizeOf() - sizeof(struct stColliderInfo_));
}

unsigned char fn_ucCollSetGetColliderPriority(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->stColliderInfo.ucColliderPriority;
}

unsigned char fn_ucCollSetGetColliderType(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->stColliderInfo.ucColliderType;
}

struct HIE_tdstSuperObject_* fn_stCollSetGetColliderActor(struct tdstCollSet_* _hCollSet, short _wIndex)
{
    if (_wIndex >= 0 && _wIndex < 2)
        return (struct HIE_tdstSuperObject_*)_hCollSet->stColliderInfo.a_stColliderActors[_wIndex];
    return NULL;
}

struct MTH3D_tdstVector_ fn_stCollSetGetColliderVector(struct tdstCollSet_* _hCollSet, short _wIndex)
{
    struct MTH3D_tdstVector_ stNullVect = { 0.0f, 0.0f, 0.0f };

    return ((_wIndex >= 0) && (_wIndex < 2)) ? _hCollSet->stColliderInfo.a_stColliderVectors[_wIndex] : stNullVect;
}

float fn_xCollSetGetColliderReal(struct tdstCollSet_* _hCollSet, short _wIndex)
{
    return (_wIndex >= 0 && _wIndex < C_wCollsetNbCollisionReals)
    ? _hCollSet->stColliderInfo.a_xColliderReals[_wIndex]
    : 0.0f;
}

void fn_vCollSetSetColliderPriority(struct tdstCollSet_* _hCollSet, unsigned char _ucPri)
{
    _hCollSet->stColliderInfo.ucColliderPriority = _ucPri;
}

void fn_vCollSetSetColliderType(struct tdstCollSet_* _hCollSet, unsigned char _ucType)
{
    _hCollSet->stColliderInfo.ucColliderType = _ucType;
}

void fn_vCollSetSetColliderVector(struct tdstCollSet_* _hCollSet, short _wIndex, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_wIndex >= 0 && _wIndex < 2)
        ((struct MTH3D_tdstVector_*)((char*)&_hCollSet->stColliderInfo.a_stColliderVectors[0]))[_wIndex] = *_p_stVector;
}

void fn_vCollSetSetColliderActor(struct tdstCollSet_* _hCollSet, short _wIndex, struct HIE_tdstSuperObject_* _hActor)
{

    int o; if (_wIndex >= 0 && (o = _wIndex * 4, _wIndex < 2))
        *(int*)((char*)&_hCollSet->stColliderInfo.a_stColliderActors[0] + o) = (int)_hActor;
}

void fn_vCollSetSetColliderReal(struct tdstCollSet_* _hCollSet, short _wIndex, float _xReal)
{

    int o; if (_wIndex >= 0 && (o = _wIndex * 4, _wIndex < 2))
        *(float*)((char*)&_hCollSet->stColliderInfo.a_xColliderReals[0] + o) = _xReal;
}

struct tdstZdxList_* CS_fn_hGetZdxList(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj)
{
    struct tdstCollSet_* hCollSet = hSuperObj->hLinkedObject.p_stCharacter->h_CollSet;

    if (!hCollSet)
        return NULL;

    switch (ucZoneType)
    {
    case 0:
        return hCollSet->hZddList;
    case 2:
        return hCollSet->hZdeList;
    case 1:
        return hCollSet->hZdmList;
    case 3:
        return hCollSet->hZdrList;
    }
    return NULL;
}

struct tdstCsaList_* CS_fn_hGetActivationList(unsigned char ucZoneType,struct HIE_tdstSuperObject_* hSuperObj)
{
    struct tdstCollSet_* h_CollSet = hSuperObj ? M_GetMSHandle(hSuperObj,CollSet) : NULL;

    return( h_CollSet ? CS_fn_hGetActivationListInCollSet(ucZoneType,h_CollSet) : NULL);
}

struct tdstCsaList_* CS_fn_hGetActivationListInCollSet(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet)
{
    switch (_ucZoneType)
    {
    case 0:
        return _hCollSet->hZddActivationList;
    case 2:
        return _hCollSet->hZdeActivationList;
    case 1:
        return _hCollSet->hZdmActivationList;
    case 3:
        return _hCollSet->hZdrActivationList;
    }
    return NULL;
}

unsigned char CS_fn_ucGetCharacterPriority(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCharacterPriority;
}

void CS_fn_vSetCharacterPriority(struct tdstCollSet_* hCollSet, unsigned char _ucPriority)
{
    hCollSet->ucCharacterPriority = _ucPriority;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMap(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 1;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithProjectile(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 2;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 4;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithMainCharacter(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 8;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionWithOtherSectors(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 0x20;
}

ACP_tdxBool fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(struct tdstCollSet_* _hCollSet)
{
    return _hCollSet->ucCollisionFlag & 0x40;
}

void fn_vCollSetSetCharacterNoCollisionWithMap(struct tdstCollSet_* _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= 1;
    else
        _hCollSet->ucCollisionFlag &= 0xfe;
}

void fn_vCollSetSetCharacterNoCollisionWithProjectile(struct tdstCollSet_* _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= 2;
    else
        _hCollSet->ucCollisionFlag &= 0xfd;
}

void fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter(struct tdstCollSet_* _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= 4;
    else
        _hCollSet->ucCollisionFlag &= 0xfb;
}

void fn_vCollSetSetCharacterNoCollisionWithMainCharacter(struct tdstCollSet_* _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= 8;
    else
        _hCollSet->ucCollisionFlag &= 0xf7;
}

void fn_vCollSetSetCharacterNoCollisionWithOtherSectors(struct tdstCollSet_* _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= 0x20;
    else
        _hCollSet->ucCollisionFlag &= 0xdf;
}

void fn_vCollSetSetCharacterNoCollisionZdeWithProjectile(struct tdstCollSet_* _hCollSet, ACP_tdxBool _bValue)
{
    if (_bValue != 0)
        _hCollSet->ucCollisionFlag |= 0x40;
    else
        _hCollSet->ucCollisionFlag &= 0xbf;
}

ACP_tdxBool fn_bGetCharacterForceCollisionWhenNotMoving(struct HIE_tdstSuperObject_* _hSuperObject)
{
    struct tdstCollSet_* hCollSet = _hSuperObject != NULL ? _hSuperObject->hLinkedObject.p_stCharacter->h_CollSet : NULL;
    unsigned int bResult = hCollSet != NULL ? hCollSet->ucCollisionFlag & 0x10 : 0;
    return bResult;
}

void fn_vCollSetSetCollComputeFrequency(struct tdstCollSet_* _hCollSet, unsigned char _ucFrequency)
{
    _hCollSet->ucCollComputeFrequency = _ucFrequency;
}

unsigned char fn_ucCollSetGetCollComputeFrequency(struct tdstCollSet_* _hCollSet)
{
    return (unsigned char)(_hCollSet ? _hCollSet->ucCollComputeFrequency : 1);
}

unsigned char fn_ucCollSetGetCollComputeFrequencySO(struct HIE_tdstSuperObject_* hSuperObj)
{
    struct tdstCollSet_* h_CollSet = hSuperObj ? hSuperObj->hLinkedObject.p_stCharacter->h_CollSet : NULL;

    return (unsigned char)(h_CollSet ? fn_ucCollSetGetCollComputeFrequency(h_CollSet) : 1);
}

void fn_vCorrectAllActivationLists(struct tdstEngineObject_* _p_stObject)
{
    int bWarningZdd;
    int bWarningZde;
    int bWarningZdm;
    int bWarningZdr;
    struct tdstCollSet_* hCollSet;
    int lNumberOfState;

    hCollSet = _p_stObject->h_CollSet; if (hCollSet)
    {
        bWarningZdd = 0; bWarningZde = 0; bWarningZdm = 0; bWarningZdr = 0;
        lNumberOfState = _p_stObject->h_3dData->h_Family->hForStateArray.lNumberOfElementsSLk;
        if (hCollSet->hZddActivationList)
        {
            bWarningZdd = fn_bHadToCorrectActivationList(hCollSet->hZddActivationList, lNumberOfState);
        }
        if (hCollSet->hZdeActivationList)
        {
            bWarningZde = fn_bHadToCorrectActivationList(hCollSet->hZdeActivationList, lNumberOfState);
        }
        if (hCollSet->hZdmActivationList)
        {
            bWarningZdm = fn_bHadToCorrectActivationList(hCollSet->hZdmActivationList, lNumberOfState);
        }
        if (hCollSet->hZdrActivationList)
        {
            bWarningZdr = fn_bHadToCorrectActivationList(hCollSet->hZdrActivationList, lNumberOfState);
        }
        if (bWarningZde || bWarningZdd || bWarningZdm || bWarningZdr)
        {
            Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 64, -1, 255, 255, NULL);
            Erm_fn_ClearLastError(0);
        }
    }
}

void fn_vSetCurrentZoneSetOfType(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, struct tdstZoneSetList_* _hCurrentZoneSet)
{
    switch (_ucZoneType)
    {
    case 0:
        _hCollSet->hZddCurrentActivation = _hCurrentZoneSet;
        break;
    case 3:
        _hCollSet->hZdrCurrentActivation = _hCurrentZoneSet;
        break;
    case 2:
        _hCollSet->hZdeCurrentActivation = _hCurrentZoneSet;
        break;
    case 1:
        _hCollSet->hZdmCurrentActivation = _hCurrentZoneSet;
        break;
    }
}

struct tdstZoneSetList_* fn_hGetCurrentZoneSetOfType(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet)
{
    switch (_ucZoneType)
    {
    case 0:
        return _hCollSet->hZddCurrentActivation;
    case 3:
        return _hCollSet->hZdrCurrentActivation;
    case 2:
        return _hCollSet->hZdeCurrentActivation;
    case 1:
        return _hCollSet->hZdmCurrentActivation;
    }
    return NULL;
}

unsigned int CS_fn_ulGetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet)
{
    switch (_ucZoneType)
    {
    case 0:
        return _hCollSet->ulFBZddPriviligedZones;
    case 3:
        return _hCollSet->ulFBZdrPriviligedZones;
    case 2:
        return _hCollSet->ulFBZdePriviligedZones;
    case 1:
        return _hCollSet->ulFBZdmPriviligedZones;
    }
    return 0;
}

void CS_fn_vSetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, unsigned int _ulFB)
{
    switch (_ucZoneType)
    {
    case 0:
        _hCollSet->ulFBZddPriviligedZones = _ulFB;
        break;
    case 3:
        _hCollSet->ulFBZdrPriviligedZones = _ulFB;
        break;
    case 2:
        _hCollSet->ulFBZdePriviligedZones = _ulFB;
        break;
    case 1:
        _hCollSet->ulFBZdmPriviligedZones = _ulFB;
        break;
    }
}

void CS_fn_vSetPrivilegedActivationZone(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, short _wIndex, tdeCollSetPrivilegedActivation _ePrivilege)
{
    short wDecal = (short)(_wIndex << 1);
    unsigned long ulFB = CS_fn_ulGetPrivilegedActivationZoneInCollSet(_ucZoneType, _hCollSet);

    switch (_ePrivilege)
    {
    case edmPriviligedDefault:
        ulFB &= ~(3 << wDecal);
        break;
    case edmPriviligedActivated:
        ulFB &= ~(3 << wDecal);
        ulFB |= 1 << wDecal;
        break;
    case edmPriviligedDisactivated:
        ulFB &= ~(3 << wDecal);
        ulFB |= 2 << wDecal;
        break;
    }
    CS_fn_vSetPrivilegedActivationZoneInCollSet(_ucZoneType, _hCollSet, ulFB);
}

unsigned char CS_fn_eGetPrivilegedActivationZone(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, short _wIndex)
{
    unsigned int ulFB;

    ulFB = CS_fn_ulGetPrivilegedActivationZoneInCollSet(_ucZoneType, _hCollSet);

    if (!ulFB)
        return 0;

    ulFB &= 3 << (short)(_wIndex * 2);
    switch ((unsigned char)(ulFB >> (short)(_wIndex * 2)))
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    }
    return 3;
}

void __cdecl fn_vCollSetInitValueSAI(void *hCollSet)
{

    SAI_fn_bInsertCharInTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollisionFlag,		CS_M_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollComputeFrequency,CS_M_SAIInitFlags);
}

void __cdecl fn_vCollSetFreeInitValueSAI(void *hCollSet)
{

    SAI_fn_bRemoveValueFromTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollisionFlag,		CS_M_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void*)&((struct tdstCollSet_*)hCollSet)->ucCollComputeFrequency,	CS_M_SAIInitFlags);
}
