#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GLI.h"
#include "GMT.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "ago.h"

#include "TXT.h"

#include "SHW.h"

extern unsigned char DAT_00754de0;
unsigned char fn_bDisplaySky(struct HIE_tdstSuperObject_ *hSector, struct HIE_tdstSuperObject_ *hCamera, struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_0048ca60(void);
void FUN_0048caa0(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_004925d0(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_00494a30(void);
#define GAM_PC_M_bReleaseDrawSemaphore(hSemaphore) ReleaseSemaphore((hSemaphore), 1, 0)
#define GAM_PC_M_ulWaitDrawSemaphore(hSemaphore)   WaitForSingleObject((hSemaphore), 0xFFFFFFFF)
extern int DAT_0063be24;
void FUN_00447130(void);
void FUN_0046fec0(long lParam1, long lParam2, long lParam3, long lParam4);

extern char DAT_007d9928;
extern char DAT_007d9e80[150][30];
void FUN_00493250(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_0049e580(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_0049ea70(struct GLD_tdstViewportAttributes_ *p_stVpt);

static int p_stGeoCurr4Gendoors;

static int p_stGeoModel4Gendoors;

char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex);
void fn_vSendBackGroundColor(struct HIE_tdstSuperObject_ *_hSprObjSector);
void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex);

void fn_vSetCinemascopeRatio(unsigned int ulRatio)
{
    if (ulRatio > 0 && ulRatio <= 100)
        g_ulMinSize = ulRatio;
}

void GAM_fn_vCheckIfDebugCamera(struct HIE_tdstSuperObject_** hCamera)
{
    if (g_ucDebugCamera != 0)
        *hCamera = g_stEngineStructure.h_StdCamCaracter;
}

void fn_vDisplayAll(unsigned char _ucViewPortIndex)
{
    struct tdstNodeCamera_ *p_stNodeCamera;
    int i;
    int j;
    struct tdstCineinfo_ *h_CineInfo;

    FUN_00447130();
    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (g_stEngineStructure.h_DbgCamCharacter && !g_ucDebugCamera && _ucViewPortIndex)
        return;
    if (g_InGameMenu2DActivated)
    {
        GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucViewPortIndex]);
        GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
        return;
    }
    GLI_vUpdateEffectData(g_stEngineStructure.bEngineFrozen ? 0 : g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
    CAM_fn_vActualizeAViewport(_ucViewPortIndex);
    DAT_0063be24 = 1;
    GAM_MultiVP_fn_bWriteFrameToViewPort(_ucViewPortIndex);
    GAM_MultiVP_fn_vDisplayAllInOneViewPort(_ucViewPortIndex);
    if (g_ucDebugCamera && !_ucViewPortIndex)
    {
        j = 0;
        LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, i)
        {
            h_CineInfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
            if (CAM_fn_bCineInfoGetIsDebugCamera(h_CineInfo->hCurrent))
                j++;
            if (j == g_ucDebugCamera && CAM_fn_bCineInfoGetIsDebugCamera(h_CineInfo->hCurrent))
                ;
        }
    }
    if (g_ucDebugCamera)
        FUN_0046fec0(0, 0, 0, 0);
    GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucViewPortIndex]);
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex)
{
    struct MTH3D_tdstVector_ stAbsolutePositionOfCamera;
    int bWriteEnabled;
    struct MTH3D_tdstVector_ *p_stTranslation;
    char cReturn;
    struct HIE_tdstSuperObject_ *hSprObjCamera;
    struct HIE_tdstSuperObject_ *hCamCurrentSector;

    cReturn = 1;
    GLD_bBeginWriteToDevice(g_stEngineStructure.hGLDDevice);
    FUN_0048ca60();
    FUN_00494a30();
    if (!GLD_bRequestWriteToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex], &bWriteEnabled))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPort);
        cReturn = 0;
    }
    if (bWriteEnabled)
    {
        if (cReturn == 1)
        {
            GEO_fn_vMorphAddInMainLoop();
            hSprObjCamera = CAM_fn_hGetActiveCamera(_ucIndex);
            p_stTranslation = POS_fn_vGetTranslationVectorReadOnly(hSprObjCamera->hGlobalMatrix);
            MTH3D_M_vCopyVector(&stAbsolutePositionOfCamera, p_stTranslation);
            hCamCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo));
            CAM_fn_vApplyTransparencyOnSuperObject(M_GetMSHandle(hSprObjCamera, Cineinfo));
            fn_vSendBackGroundColor(hCamCurrentSector);
            FUN_00401100(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
            IPO_fn_vFrameInitForRLITables();
            SHW_fn_vInitShadowCounter();
            SCT_fn_vSendSectorWhereIAmToViewportWithMirror(&stAbsolutePositionOfCamera, g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex], hCamCurrentSector, g_stEngineStructure.ulDisplayMode);
            IPO_fn_vFrameEndForRLITables();
            CAM_fn_vRestoreTransparencyOnSuperObject(M_GetMSHandle(hSprObjCamera, Cineinfo));
            if (DAT_00754de0)
                FUN_00401100(&g_stEngineStructure.a_stFixViewportAttr[_ucIndex]);
            else
                fn_bDisplaySky(hCamCurrentSector, hSprObjCamera, &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
            FUN_00493250(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
            FUN_00494a30();
            HIE_fn_vInitMatrixStack();
            FUN_0048caa0(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
            FUN_004925d0(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
            GLD_bEndWriteToDevice(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
        }
    }
    else if (cReturn == 1)
        cReturn = -1;
    return cReturn;
}

void fn_vSendBackGroundColor(struct HIE_tdstSuperObject_ *_hSprObjSector)
{
    struct SECT_tdstSector_ *hSectorObject;
    struct SECT_tdstListOfStaticLights_ *hStaticLightsElement;
    int xI;

    hSectorObject = _hSprObjSector->hLinkedObject.p_stSector;
    LST2_M_StaticForEachElementOf(&(hSectorObject->stListOfStaticLights), hStaticLightsElement, xI)
    {
        if (GLI_lGetLightType(hStaticLightsElement->hStaticLights) == GLI_C_lFogLight)
        {
            struct GEO_tdstColor_ stColor;

            GLI_xGetLightBackgroundColor(hStaticLightsElement->hStaticLights, &stColor);
            GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), ((((int)(stColor.xG * 255.0f)) & 0xff) << 8) | (((int)(stColor.xR * 255.0f)) & 0xff) | ((((int)(stColor.xB * 255.0f)) & 0xff) << 16));
            break;
        }
    }
}

void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex)
{
    char szText[100];

    FUN_00493250(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    FUN_00493250(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    if (!GLD_bWriteToViewportFinished(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex]))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPortFinished);
    }
    SCT_g_ulDisplayingAgos = 1;
    if (_ucIndex == 0)
        FUN_0049e580(&g_stEngineStructure.a_stViewportAttr[0]);
    else
        FUN_0049ea70(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    SCT_g_ulDisplayingAgos = 0;
    FUN_00493250(&g_stEngineStructure.a_stViewportAttr[_ucIndex]);
    FUN_00401100();
    if (DAT_007d9928 > -1)
    {
        if (DAT_007d9e80[DAT_007d9928][0] == 0)
            sprintf(szText, "Map number %i not available", DAT_007d9928);
        else
            sprintf(szText, "Change To Map : %s", DAT_007d9e80[DAT_007d9928]);
        TXT_vAfficheSimple(&g_stEngineStructure.a_stViewportAttr[_ucIndex], szText, 30.0f, 40.0f, 0);
    }
}

void fn_vLastDesinitFamilyStructure(void)
{
    struct tdstFamilyList_* param0;
    struct tdstFamilyList_* p_stNextFamily;

    for (param0 = g_stEngineStructure.hFamilyList.hFirstElementDyn, p_stNextFamily = param0 ? param0->hNextBrotherDyn : NULL; param0;
         param0 = p_stNextFamily, p_stNextFamily = param0 ? param0->hNextBrotherDyn : NULL)
    {
        LST2_M_DynamicIsolate(param0);
    }
}
