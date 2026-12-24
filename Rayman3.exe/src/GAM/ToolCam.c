#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GLI.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "VID.h"

struct tdstViewportManagement_ *CAM_fn_p_stGetViewPortManagement(long lViewport)
{
    if (lViewport > 4 || lViewport < 0)
        return NULL;
    return &g_stEngineStructure.a_hViewportArray[lViewport];
}

struct HIE_tdstSuperObject_ *__cdecl CAM_fn_hGetActiveCamera(long _lViewportNumber)
{
	struct tdstViewportManagement_*	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	return (hViewport->hCamera);
}

void __cdecl CAM_fn_vAssignCameraToAViewport(long _lViewportNumber, void *_hCamera)
{
	struct tdstViewportManagement_*	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	hViewport->hCamera = _hCamera;
	hViewport->bValid = TRUE;
}

void CAM_fn_vReInitCameras(void)
{
    long i;
    struct tdstNodeCamera_* p_stNodeCamera;
    struct tdstNodeCamera_* p_stNextNodeCamera;
    struct tdstViewportManagement_ *p_stViewport;
    struct tdstInternalStructurCineinfo_ *hIntCineinfo;

    for (i = 0; i <= 4; i++)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        p_stViewport->hTempCamera = NULL;
        p_stViewport->bValid = 0;
    }
    LST2_M_DynamicForEachMovingElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, p_stNextNodeCamera, i)
    {
        if (p_stNodeCamera)
        {
            hIntCineinfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo->hInit;
            if (hIntCineinfo->bIsActive && hIntCineinfo->eTypeOfViewport != CAM_e_NoViewport)
                CAM_fn_vAssignCameraToAViewport(hIntCineinfo->eTypeOfViewport, p_stNodeCamera->p_stSuperObjectCamera);
        }
    }
}

void CAM_fn_vInitCameras(void)
{
    int i;
    struct tdstViewportManagement_* p_stViewport;

    CAM_fn_vReInitCameras();
    if (fn_bLevelHasTransitionMemory())
    {
        if (fn_lGetTransitionBloc() == 1)
            HMU_fn_vSetMemoriesInTransition2Mode();
        else
            HMU_fn_vSetMemoriesInTransition1Mode();
    }
    for (i = 0; i <= 4; i++)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        GLI_xCreateCamera(&p_stViewport->p_stCamera, 0x67);
        GLI_xSetCameraAspectAndRatio(p_stViewport->p_stCamera, 1.5f, 0.75f);
        g_stEngineStructure.a_p_stGameViewportCamera[i] = p_stViewport->p_stCamera;
        GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[i], p_stViewport->p_stCamera);
    }
    HMU_fn_vSetMemoriesInLevelMode();
    CAM_fn_vLoadCameraConstants();
    CAM_fn_vReInitCameras();
    if (fn_bLevelHasTransitionMemory())
        GAM_fn_vSetEngineInLevelMode();
}

ACP_tdxBool CAM_fn_bSuperObjectIsACamera(struct HIE_tdstSuperObject_* _h_SprObj)
{
    struct tdstCineinfo_* h_Cineinfo;

    if (_h_SprObj->ulTypeOfLinkedObject != HIE_C_ulActor)
        return 0;
    else
    {
        h_Cineinfo = _h_SprObj->hLinkedObject.p_stCharacter->h_Cineinfo;
        if (h_Cineinfo == NULL)
            return 0;
        else
            return 1;
    }
}

void CAM_fn_vInvalidateViewports(void)
{
    int i;
    struct tdstViewportManagement_* p_stViewport;

    for (i = 3; i >= 0; i--)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        if (p_stViewport->hCamera && !fn_bIsInFix(p_stViewport->hCamera->ulTypeOfLinkedObject != 2 ? NULL : p_stViewport->hCamera->hLinkedObject.p_stCharacter))
            p_stViewport->bValid = 0;
    }
}

void CAM_fn_vActualizeAViewport(long _lViewport)
{
    struct tdstViewportManagement_ *p_stViewport;
    struct HIE_tdstSuperObject_* hCamera;
    struct MTH3D_tdstVector_ K;
    struct MTH3D_tdstVector_ J;
    MTH_tdxReal xFocal;
    MTH_tdxReal xAngle;
    MTH_tdxReal xRatio;
    struct MAT_tdstTransformation_ stMatrix;
    struct GLI_tdstCamera_ *p_Camera;
    struct MAT_tdstTransformation_ *p_stGlobalMatrix;

    p_stViewport = CAM_fn_p_stGetViewPortManagement(_lViewport);
    hCamera = p_stViewport->hCamera;
    if (hCamera)
    {
        struct MTH3D_tdstVector_ I;
        p_stGlobalMatrix = hCamera->hGlobalMatrix;
        MAT_fn_vGetRotationVectors(p_stGlobalMatrix, &K, &J, &I);
        stMatrix = *p_stGlobalMatrix;
        MTH3D_M_vNegVector(&J, &J);
        MAT_fn_vSetRotationVectors(&stMatrix, &K, &I, &J);
        MAT_fn_vInvertRotation(&stMatrix, &stMatrix);
        p_Camera = p_stViewport->p_stCamera;
        GLI_xSetCameraMatrix(p_Camera, &stMatrix);
        GLI_xGetCameraAspectAndRatio(p_Camera, &xAngle, &xRatio);
        GLI_fn_vSetCameraMirrorMode(p_Camera, CAM_fn_bGetMirrorFlag(M_GetMSHandle(hCamera, Cineinfo)));
        xFocal = M_GetMSHandle(hCamera, Cineinfo)->hWork->xFocal;
        if (MTH_M_bIsNull(xFocal))
            xFocal = M_GetMSHandle(hCamera, Cineinfo)->hCurrent->xFocal;
        if (xFocal != xAngle)
        {
            GLI_xSetCameraAspectAndRatio(p_Camera, xFocal, xRatio);
            GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_lViewport], p_Camera);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_lViewport], p_Camera);
        }
        else
        {
            GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_lViewport], p_Camera);
            GEO_fn_vComputeCameraParametersForCulling(&g_stEngineStructure.a_stViewportAttr[_lViewport], 10000.0f);
        }
    }
}

struct HIE_tdstSuperObject_* fn_hGetDebugCamera(int index)
{
    struct tdstNodeCamera_* p_stNodeCamera;
    struct tdstCineinfo_* hCineinfo;
    int j;

    j = 0;
    for (p_stNodeCamera = g_stEngineStructure.hCameraList.hFirstElementDyn; p_stNodeCamera; p_stNodeCamera = p_stNodeCamera->hNextBrotherDyn)
    {
        hCineinfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
        if (CAM_fn_bCineInfoGetIsDebugCamera(hCineinfo->hCurrent))
            j++;
        if (j == index)
            return p_stNodeCamera->p_stSuperObjectCamera;
    }

    return NULL;
}

void CAM_fn_vCameraManagement(void)
{
    struct tdstInternalStructurCineinfo_ *hIntCineinfo;
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstNodeCamera_* p_stNodeCamera;
    long i;
    struct tdstViewportManagement_ *p_stViewport;

    if (g_DEMO_KeybTest != 2)
    {
        LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, i)
        {
            if (p_stNodeCamera)
            {
                hCamera = p_stNodeCamera->p_stSuperObjectCamera;
                hIntCineinfo = (M_GetMSHandle(hCamera, Cineinfo)->ucVolIAFlags & 1) ? M_GetMSHandle(hCamera, Cineinfo)->hWork : M_GetMSHandle(hCamera, Cineinfo)->hCurrent;
                if (hIntCineinfo->bIsActive || hIntCineinfo->eTypeOfViewport != CAM_e_NoViewport)
                {
                    if (hIntCineinfo->eTypeOfViewport != CAM_e_NoViewport)
                        fn_vTreatCameraHierarchy(hCamera, TRUE);
                    else
                        fn_vTreatCameraHierarchy(hCamera, FALSE);
                }
            }
        }
    }
    for (i = 3; i >= 0; i--)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        if (p_stViewport->bValid)
            CAM_fn_vActualizeAViewport(i);
    }
}
