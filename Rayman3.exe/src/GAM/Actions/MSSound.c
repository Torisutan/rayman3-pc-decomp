#include <stddef.h>
#include <string.h>
#include "MTH.h"
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GLI.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "SAI.h"
#include "TXT.h"
#include "SND.h"

void SND_CALL SND_fn_vGetDefaultRollOff(struct _RollOffParam* rolloff);

#define C_Sound_SAIInitFlags ((unsigned short)0x0032)

struct tdstMSSound_* __cdecl fn_h_MSSoundRealAlloc(void);
void __cdecl fn_vMSSoundInitValueSAI(struct tdstMSSound_* h_MSSound);
void __cdecl fn_vMSSoundFreeInitValueSAI(struct tdstMSSound_* h_MSSound);

void __cdecl fn_vMSSoundAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_MSSound = fn_h_MSSoundRealAlloc();
    fn_vMSSoundInitValueSAI(p_stObject->h_MSSound);
}

struct tdstMSSound_* __cdecl fn_h_MSSoundRealAlloc(void)
{
    struct tdstMSSound_* h_MSSound;

    h_MSSound = (struct tdstMSSound_*)M_p_GameMallocInHLM(fn_ulMSSoundSizeOf());
    SND_fn_vGetDefaultRollOff(&h_MSSound->stRollOff);
    h_MSSound->hMechaCharacter = NULL;

    return(h_MSSound);
}

void __cdecl fn_vMSSoundFree(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_vMSSoundFreeInitValueSAI(p_stObject->h_MSSound);
}

void __cdecl fn_vMSSoundInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSSound == NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
        break;
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
        fn_vMSSoundInitValueSAI(p_stObject->h_MSSound);
        fn_vMSSoundSavedValueSAI(p_stObject->h_MSSound);
        p_stObject->h_MSSound->hMechaCharacter = NULL;
        break;
    case OTI_PlayerDead:
        break;
    default:
        break;
    }
}

void fn_vMSSoundDesinit(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_MSSound) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

int fn_xMSSoundGetSaturationDistance(struct tdstMSSound_* h_MSSound)
{
    return h_MSSound->stRollOff.rDistSatur;
}

void fn_vMSSoundSetSaturationDistance(struct tdstMSSound_* h_MSSound, int _xSaturationDistance)
{
    h_MSSound->stRollOff.rDistSatur = _xSaturationDistance;
}

void fn_vMSSoundSetBackGroundDistance(struct tdstMSSound_* h_MSSound, int _xBackGroundDistance)
{
    h_MSSound->stRollOff.rDistBackGround = _xBackGroundDistance;
}

struct HIE_tdstSuperObject_* fn_hMSSoundGetMechaCharacter(struct tdstMSSound_* h_MSSound)
{
    return *(struct HIE_tdstSuperObject_* *)((unsigned char*)h_MSSound + 0xC);
}

void fn_vMSSoundCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_MSSound, _p_stObjectSrc->h_MSSound, fn_ulMSSoundSizeOf());
}

void fn_vMSSoundSetMechaCharacter(struct tdstMSSound_* h_MSSound, struct HIE_tdstSuperObject_* _hMechaCharacter)
{
    *(struct HIE_tdstSuperObject_* *)((unsigned char*)h_MSSound + 0xC) = _hMechaCharacter;
}

void __cdecl fn_vMSSoundInitValueSAI(struct tdstMSSound_* h_MSSound)
{
    SAI_fn_bInsertLongInTable((void *)&h_MSSound->stRollOff.rDistSatur, C_Sound_SAIInitFlags);
    SAI_fn_bInsertLongInTable((void *)&h_MSSound->stRollOff.rDistBackGround, C_Sound_SAIInitFlags);
    SAI_fn_bInsertCharInTable((void *)&h_MSSound->stRollOff.ucBackgroundVol, C_Sound_SAIInitFlags);
}

void __cdecl fn_vMSSoundFreeInitValueSAI(struct tdstMSSound_* h_MSSound)
{
    SAI_fn_bRemoveValueFromTable((void *)&h_MSSound->stRollOff.rDistSatur, C_Sound_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&h_MSSound->stRollOff.rDistBackGround, C_Sound_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable((void *)&h_MSSound->stRollOff.ucBackgroundVol, C_Sound_SAIInitFlags);
}

struct GEO_tdstGeometricObject_* fn_pCreateSphere(float x, float y, float z, float xRadius)
{
    struct GEO_tdstGeometricObject_* p_stSphere;
    struct MTH3D_tdstVector_ stCenter;
    short hElement;
    struct GLI_tdstMaterial_* hMaterial;
    struct GEO_tdstColor_ stColor;

    GEO_vCreateGeometricObject(&p_stSphere, 1, 1);
    stCenter.xX = x;
    stCenter.xY = y;
    stCenter.xZ = z;
    GEO_vSetPointOfObject(p_stSphere, &stCenter, 0);
    GEO_vCreateElementSpheres(p_stSphere, &hElement, 1);
    GEO_vSetCenterPointOfIndexedSphere(p_stSphere, hElement, 0, 0);
    GEO_vSetRadiusOfIndexedSphere(p_stSphere, hElement, 0, xRadius);

    GLI_xCreateMaterial(&hMaterial);
    stColor.xR = 0.1f;
    stColor.xG = 0.1f;
    stColor.xB = 0.1f;
    stColor.xA = 0.0f;
    GLI_xSetMaterialAmbientCoef(hMaterial, &stColor);
    stColor.xR = 0.7f;
    stColor.xG = 0.7f;
    stColor.xB = 0.7f;
    stColor.xA = 0.0f;
    GLI_xSetMaterialDiffuseCoef(hMaterial, &stColor);
    stColor.xR = 0.7f;
    stColor.xG = 0.7f;
    stColor.xB = 0.7f;
    stColor.xA = 0.0f;
    GLI_xSetMaterialSpecularCoef(hMaterial, 0, &stColor);
    stColor.xR = 0.8f;
    stColor.xG = 0.8f;
    stColor.xB = 0.8f;
    stColor.xA = -400000000.0f;
    GLI_xSetMaterialColor(hMaterial, &stColor);
    GLI_xSetMaterialType(hMaterial, 0x7fa);
    GEO_vSetVisualMaterialOfIndexedSphere(p_stSphere, hElement, 0, hMaterial);
    GEO_vEndModifyObject(p_stSphere);
    return p_stSphere;
}
