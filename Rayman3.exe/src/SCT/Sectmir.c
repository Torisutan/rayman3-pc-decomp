#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "GEO.h"
#include "GLD.h"
#include "GLI.h"
#include "MAT.h"
#include "IPO.h"
#include "MEC.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/light_st.h"
#include "SCT.h"
#include "SPO.h"

#include "ago.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"

ACP_tdxBool GLI_vAdjustCameraToMirror(struct GEO_tdstGeometricObject_ *, struct MAT_tdstTransformation_ *, struct MAT_tdstTransformation_ *, struct GLI_tdstCamera_ *, struct GLD_tdstViewportAttributes_ *, long);
void GLI_vCopyCamera(struct GLI_tdstCamera_ *p_stDst, struct GLI_tdstCamera_ *p_stSrc);
void GLI_vSetWaterplane(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stNormal, MTH_tdxReal xDistance);
void GLI_vSetWaterplaneOff(void);
void GLI_vSetWaterplaneOn(void);
void GLI_vWaterplaneDisable2DSinus(void);
void GLI_xAdjustCameraToViewport2(struct GLD_tdstDeviceAttributes_ *p_stDev, struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstCamera_ *p_stCam);
ACP_tdxBool HIE_fn_bPopOnCameraMatrixStack(void);
void HIE_fn_vPushOnCameraMatrixStack(struct HIE_tdstSuperObject_ *_hSprObj);
void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt, struct HIE_tdstSuperObject_* _hSprObj , long _lDrawMask);

static int bNotCreateDefaultMaterial;

unsigned long SCT_g_ulDisplayingAgos = 0;
unsigned char g_bMirrorOnly = 0;
unsigned int SCT_g_DrawingMirrored = 0;

__inline void SCT_vSubVec3(struct MTH3D_tdstVector_* _p_stR, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    MTH3D_M_vSubVector(_p_stR, _p_stA, _p_stB);
}

void SCT_fn_vFindAllMirrorsInVisibleSector(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, struct HIE_tdstSuperObject_** p_hHandleOfMirror, struct GEO_tdstGeometricObject_** p_hHandleOfGometricMirror, struct HIE_tdstSuperObject_** p_hSectorOfMirror, short* p_shNbOfMirrors)
{
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hGraphicElement;
    short xI;
    short i;
    short shTempNbOfMirrors;

    *p_shNbOfMirrors = 0;
    if (fn_bIsTransitionInProgress())
        return;

    if (!(_hSprObjSector->lDrawModeMask & 0x10000000))
        HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, _hSprObjSector, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

    for (i = 0; i < *p_shNbOfMirrors; i++)
        p_hSectorOfMirror[i] = _hSprObjSector;

    for (xI = _hSprObjSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction.lNumberOfElementsSLk,
         hGraphicElement = _hSprObjSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction.hFirstElementSLk;
         xI > 0; hGraphicElement = hGraphicElement->hNextBrotherSLk, xI--)
    {
        shTempNbOfMirrors = *p_shNbOfMirrors;
        if (!(hGraphicElement->hPointerOfSectorSO->lDrawModeMask & 0x10000000))
            HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, hGraphicElement->hPointerOfSectorSO, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

        for (i = shTempNbOfMirrors; i < *p_shNbOfMirrors; i++)
            p_hSectorOfMirror[i] = hGraphicElement->hPointerOfSectorSO;
    }
}

void FUN_005008c0(struct HIE_tdstSuperObject_* _hCamera, float _xX, float _xY, float _xZ)
{
    struct MTH3D_tdstVector_ stPosition;

    fn_vReputCharacterSuperObjectAtTheWorld(_hCamera);
    MTH3D_M_vSetVectorElements(&stPosition, _xX, _xY, _xZ);
    {
        struct MAT_tdstTransformation_* hMatrix = _hCamera->hLocalMatrix;

        if (hMatrix->eType == 1)
            hMatrix->eType = 2;
        MTH3D_M_vCopyVector((struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_3, &stPosition);
        hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    }
    MAT_fn_vCompose(_hCamera->hGlobalMatrix, _hCamera->hFatherDyn->hGlobalMatrix, _hCamera->hLocalMatrix);
}

int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((struct MTH3D_tdstVector_*)arg2)->xZ -
        ((struct MTH3D_tdstVector_*)arg1)->xZ;
    return x;
}

void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, short _hDevice, short _hViewport, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, long _lDrawMask)
{
    struct HIE_tdstSuperObject_* hHandleOfMirror[6];
    struct HIE_tdstSuperObject_* hSectorOfMirror[6];
    short shNbOfMirror;
    unsigned char p_bIDrawTheMirror[6];
    char bRejected[6];
    short i;
    struct GEO_tdstGeometricObject_* p_hHandleOfGeometricMirror[6];
    struct MTH3D_tdstVector_ stNormalOfMirror;
    struct MTH3D_tdstVector_ stPointOfMirror;
    struct MAT_tdstTransformation_* p_hGlobalMatrixOfMirror[6];
    struct MTH3D_tdstVector_ stI;
    struct MTH3D_tdstVector_ stGlobalPositionOfSymCamera;
    struct MAT_tdstTransformation_ stTransMatrix;
    struct GLI_tdstCamera_ stSymCam;
    struct GLI_tdstCamera_ stCopyCam;
    struct GLI_tdstCamera_* p_stCpyCam;
    float xWaterDistance;
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct HIE_tdstSuperObject_* hSprObjPortalSector;
    struct MTH3D_tdstVector_ stPreviousICam;
    struct MTH3D_tdstVector_ stPreviousJCam;
    struct MTH3D_tdstVector_ stPreviousKCam;
    struct MTH3D_tdstVector_ stPreviousPos = { 0.0f, 0.0f, 0.0f };
    struct HIE_tdstSuperObject_* hMainCamera;
    struct HIE_tdstSuperObject_* hPortalCamera;
    struct IPO_tdstInstanciatedPhysicalObject_ *hMirrorIPO;
    unsigned char bTVMode;
    struct MTH3D_tdstVector_ stVector;
    unsigned long dwClipLeft, dwClipRight, dwClipTop, dwClipBottom;
    unsigned long dwMinLeft, dwMaxRight, dwMinTop, dwMaxBottom;

    hMainCamera = CAM_fn_hGetActiveCamera(0);
    hMirrorIPO = NULL;
    bTVMode = 0;
    GEO_fn_vComputeCameraParametersForCulling(_p_stVpt, fn_xGetSectorZFar(_hSprObjSector));
    if (GLI_cGlobalFogIsOn)
    {
        GLI_vSetFog2(GLI_xFogBlendNear, GLI_xFogNear, GLI_xFogBlendFar, GLI_xFogFar, GLI_xFogInfinite, &GLI_stFogColor);
        GLI_vFogOn();
    }

    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() >= 2)
        shNbOfMirror = 0;
    else
        SCT_fn_vFindAllMirrorsInVisibleSector(_p_stVpt, _hSprObjSector, hHandleOfMirror, p_hHandleOfGeometricMirror, hSectorOfMirror, &shNbOfMirror);

    SCT_g_DrawingMirrored = 1;
    if (shNbOfMirror)
    {
        dwClipLeft = _p_stVpt->dwClipLeftInPix;
        dwClipRight = _p_stVpt->dwClipRightInPix;
        dwClipTop = _p_stVpt->dwClipTopInPix;
        dwClipBottom = _p_stVpt->dwClipBottomInPix;
        dwMinLeft = 0x10000;
        dwMaxRight = 0;
        dwMinTop = 0x10000;
        dwMaxBottom = 0;
        for (i = 0; i < shNbOfMirror; i++)
            bRejected[i] = 0;

        GLD_bGetDeviceAttributes(_hDevice, &stDevAttrib);
        for (i = 0; i < 1; i++)
        {
            if (GAM_MultiVP_fn_ucGetNumberOfPlayers() >= 2 || (GLI_BIG_GLOBALS->lUnknown_5A6E0 & 8) != 8 || (GLI_BIG_GLOBALS->lUnknown_5A6E4 & 8) != 8)
                break;
            p_bIDrawTheMirror[i] = 1;
            p_hGlobalMatrixOfMirror[i] = hHandleOfMirror[i]->hGlobalMatrix;
            GEO_vGetPointOfObject(p_hHandleOfGeometricMirror[i], &stVector, 0);
            MAT_fn_vApplyOnVertex(&stPointOfMirror, p_hGlobalMatrixOfMirror[i], &stVector);
            GEO_vGetNormalOfGeometricObjectElement(p_hHandleOfGeometricMirror[i], 0, 0, &stVector);
            stTransMatrix = *p_hGlobalMatrixOfMirror[i];
            MAT_fn_vRemoveScale(&stTransMatrix, &stTransMatrix);
            MAT_fn_vApplyOnVector(&stNormalOfMirror, &stTransMatrix, &stVector);
            MTH3D_M_vSubVector(&stI, _p_stAbsolutePositionOfCamera, &stPointOfMirror);
            if (MTH3D_M_xDotProductVector(&stI, &stNormalOfMirror) < 0.0f)
                p_bIDrawTheMirror[i] = 0;

            if (p_bIDrawTheMirror[i])
            {
                hMirrorIPO = hHandleOfMirror[i]->hLinkedObject.p_stInstanciatedPhysicalObject;
                hPortalCamera = fn_hGetPortalCamera(hMirrorIPO);
                if (!hPortalCamera)
                {
                    GLI_xGetViewportCamera(_hDevice, _hViewport, &p_stCpyCam);
                    GLI_vCopyCamera(&stSymCam, p_stCpyCam);
                    GLI_vCopyCamera(&stCopyCam, p_stCpyCam);
                    GLI_xGetCameraMatrix(&stSymCam, &stTransMatrix);
                    SCT_fn_vGetSymMatrixOfCameraInMirror(&stTransMatrix, &stTransMatrix, &stGlobalPositionOfSymCamera, &stNormalOfMirror, &stPointOfMirror);
                    GLI_xSetCameraMatrix(&stSymCam, &stTransMatrix);
                    GLI_xSetViewportCamera(_hDevice, _hViewport, &stSymCam);
                    if (!GLI_vAdjustCameraToMirror(p_hHandleOfGeometricMirror[i], p_hGlobalMatrixOfMirror[i], &stTransMatrix, &stSymCam, _p_stVpt, _lDrawMask))
                        bRejected[i] = 1;
                    GLI_xAdjustCameraToViewport2(&stDevAttrib, _p_stVpt, &stSymCam);
                    if (!GLI_vAdjustCameraToMirror(p_hHandleOfGeometricMirror[i], p_hGlobalMatrixOfMirror[i], &stTransMatrix, &stSymCam, _p_stVpt, _lDrawMask))
                        bRejected[i] = 1;
                    GLI_xAdjustCameraToViewport2(&stDevAttrib, _p_stVpt, &stSymCam);
                    GEO_fn_vComputeCameraParametersForCulling(_p_stVpt, fn_xGetSectorZFar(_hSprObjSector));
                    FUN_0046f6d0(_p_stVpt);
                    if (!bRejected[i])
                    {
                        struct SECT_tdstSector_* hSectorObject;

                        hSectorObject = hSectorOfMirror[i]->hLinkedObject.p_stSector;
                        if (p_hHandleOfGeometricMirror[i]->xNbElements != 1)
                            GLI_vSetWaterplaneOff();
                        else
                        {
                            xWaterDistance = MTH3D_M_xDotProductVector(&stPointOfMirror, &stNormalOfMirror);
                            GLI_vSetWaterplane(_p_stVpt, &stNormalOfMirror, xWaterDistance);
                        }
                        if (hSectorObject->xVirtual)
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, _hSprObjSector, _lDrawMask + 0xFDF00000);
                        else
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, hSectorOfMirror[i], _lDrawMask + 0xFDF00000);
                        SCT_g_ulDisplayingAgos = 1;
                        AGO_vProcessAllParts(_p_stVpt);
                        SCT_g_ulDisplayingAgos = 0;
                    }
                }
                else
                {
                    struct MAT_tdstTransformation_* hMatrix;
                    struct MTH3D_tdstVector_ stICam;
                    struct MTH3D_tdstVector_ stJCam;
                    struct MTH3D_tdstVector_ stKCam;

                    bTVMode = ((unsigned char)fn_ulStandardGameGetCustomBitsSO(hPortalCamera) >> 2) & 1;
                    GLI_xGetViewportCamera(_hDevice, _hViewport, &p_stCpyCam);
                    hMatrix = hMainCamera->hGlobalMatrix;
                    POS_fn_vGetTranslationVector(hMatrix, &stPreviousPos);
                    MTH3D_M_vCopyVector(&stPreviousICam, (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_0);
                    MTH3D_M_vCopyVector(&stPreviousJCam, (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_1);
                    MTH3D_M_vCopyVector(&stPreviousKCam, (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_2);
                    if (!bTVMode)
                    {
                        short idxPt1;
                        short idxPt2;
                        short idxPt3;
                        short idxPt[12];
                        short xNbFaces;
                        short k;
                        short kk;
                        struct MTH3D_tdstVector_ stVect1;
                        struct MTH3D_tdstVector_ stVect2;
                        struct MTH3D_tdstVector_ stNormal;
                        struct MTH3D_tdstVector_ stPoint[12];
                        struct MAT_tdstTransformation_ stMirrorMatrix;
                        struct MAT_tdstTransformation_ stTmpMatrix;
                        float fDot;

                        xNbFaces = GEO_lGetIndexedTriangleNbFaces(p_hHandleOfGeometricMirror[i], 0);
                        for (k = 0; k < 12; k++)
                            idxPt[k] = 0;
                        for (k = 0; k < xNbFaces; k++)
                        {
                            GEO_vGetFaceOfIndexedTriangles(p_hHandleOfGeometricMirror[i], 0, k, &idxPt1, &idxPt2, &idxPt3);
                            idxPt[idxPt1] = 1;
                            idxPt[idxPt2] = 1;
                            idxPt[idxPt3] = 1;
                        }
                        for (kk = 0, k = 0; k < 12; k++)
                        {
                            if (idxPt[k])
                                GEO_vGetPointOfObject(p_hHandleOfGeometricMirror[i], &stPoint[kk++], k);
                        }
                        qsort(stPoint, kk, sizeof(struct MTH3D_tdstVector_), fn_iZCompare);
                        MTH3D_M_vSubVector(&stVect1, &stPoint[1], &stPoint[0]);
                        fDot = MTH3D_M_xDotProductVector(&stVect1, &stPreviousICam);
                        if (fDot < 0.0f)
                        {
                            MTH3D_M_vSubVector(&stVect1, &stPoint[1], &stPoint[0]);
                        }
                        else
                        {
                            MTH3D_M_vSubVector(&stVect1, &stPoint[0], &stPoint[1]);
                        }
                        MTH3D_M_vNormalizeVector(&stVect1, &stVect1);
                        GEO_vGetNormalOfGeometricObjectElement(p_hHandleOfGeometricMirror[i], 0, 0, &stNormal);
                        MTH3D_M_vCrossProductVector(&stVect2, &stVect1, &stNormal);
                        MTH3D_M_vNormalizeVector(&stVect2, &stVect2);
                        MAT_fn_vSetIdentity(&stMirrorMatrix);
                        MAT_fn_vSetRotationVectors(&stMirrorMatrix, &stVect1, &stNormal, &stVect2);
                        if (fDot < 0.0f)
                            POS_fn_vSetTranslationVector(&stMirrorMatrix, &stPoint[0]);
                        else
                            POS_fn_vSetTranslationVector(&stMirrorMatrix, &stPoint[1]);
                        stTransMatrix = *hPortalCamera->hGlobalMatrix;
                        MAT_fn_vInvert(&stTmpMatrix, &stMirrorMatrix);
                        MAT_fn_vApplyOnVertex(&stGlobalPositionOfSymCamera, &stTmpMatrix, &stPreviousPos);
                        MAT_fn_vApplyOnVertex(&stGlobalPositionOfSymCamera, &stTransMatrix, &stGlobalPositionOfSymCamera);
                        MAT_fn_vCompose(&stTmpMatrix, &stMirrorMatrix, hMatrix);
                        MAT_fn_vCompose(&stTransMatrix, &stTransMatrix, &stTmpMatrix);
                        MTH3D_M_vCopyVector(&stICam, (struct MTH3D_tdstVector_*)&stTransMatrix.stTransformMatrix.stCol_0);
                        MTH3D_M_vCopyVector(&stJCam, (struct MTH3D_tdstVector_*)&stTransMatrix.stTransformMatrix.stCol_1);
                        MTH3D_M_vCopyVector(&stKCam, (struct MTH3D_tdstVector_*)&stTransMatrix.stTransformMatrix.stCol_2);
                    }
                    else
                    {
                        FUN_004855c0();
                        POS_fn_vGetTranslationVector(hPortalCamera->hGlobalMatrix, &stGlobalPositionOfSymCamera);
                        hMatrix = hPortalCamera->hGlobalMatrix;
                        MTH3D_M_vCopyVector(&stICam, (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_0);
                        MTH3D_M_vCopyVector(&stJCam, (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_1);
                        MTH3D_M_vCopyVector(&stKCam, (struct MTH3D_tdstVector_*)&hMatrix->stTransformMatrix.stCol_2);
                    }
                    FUN_005008c0(hMainCamera, stGlobalPositionOfSymCamera.xX, stGlobalPositionOfSymCamera.xY, stGlobalPositionOfSymCamera.xZ);
                    fn_v_SetRotationOneCharacterImmediateTeleportation(hMainCamera, &stICam, &stJCam, &stKCam);
                    CAM_fn_vActualizeAViewport(0);
                    FUN_0046f6d0(_p_stVpt);
                    hSprObjPortalSector = GAM_fn_hGetCurrentSector(hPortalCamera);
                    {
                        struct SECT_tdstSector_* hSectorObject;

                        hSectorObject = hSprObjPortalSector->hLinkedObject.p_stSector;
                        if (hSectorObject->xVirtual)
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, hSprObjPortalSector, _lDrawMask + 0xFFF00000);
                        else
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, hSprObjPortalSector, _lDrawMask + 0xFFF00000);
                    }
                    if (bTVMode)
                        FUN_004857b0();
                    SCT_g_ulDisplayingAgos = 1;
                    AGO_vProcessAllParts(_p_stVpt);
                    SCT_g_ulDisplayingAgos = 0;
                }

                if (dwMinLeft > _p_stVpt->dwClipLeftInPix)
                    dwMinLeft = _p_stVpt->dwClipLeftInPix;
                if (dwMinTop > _p_stVpt->dwClipTopInPix)
                    dwMinTop = _p_stVpt->dwClipTopInPix;
                if (dwMaxRight < _p_stVpt->dwClipRightInPix)
                    dwMaxRight = _p_stVpt->dwClipRightInPix;
                if (dwMaxBottom < _p_stVpt->dwClipBottomInPix)
                    dwMaxBottom = _p_stVpt->dwClipBottomInPix;
                _p_stVpt->dwClipLeftInPix = dwClipLeft;
                _p_stVpt->dwClipRightInPix = dwClipRight;
                _p_stVpt->dwClipTopInPix = dwClipTop;
                _p_stVpt->dwClipBottomInPix = dwClipBottom;
                if (!bRejected[i])
                {
                    if (p_hHandleOfGeometricMirror[i]->xNbElements != 1)
                        GLI_vSetWaterplaneOn();
                    GLI_xSendListToViewport(_p_stVpt);
                    FUN_00494a30();
                    FUN_0046fec0(0, 0, 0, 0);
                }
                if (!hPortalCamera)
                {
                    GLI_vCopyCamera(p_stCpyCam, &stCopyCam);
                    GLI_xSetViewportCamera(_hDevice, _hViewport, p_stCpyCam);
                    GEO_fn_vComputeCameraParametersForCulling(_p_stVpt, fn_xGetSectorZFar(_hSprObjSector));
                    FUN_0046f6d0(_p_stVpt);
                }
                else
                {
                    FUN_005008c0(hMainCamera, stPreviousPos.xX, stPreviousPos.xY, stPreviousPos.xZ);
                    fn_v_SetRotationOneCharacterImmediateTeleportation(hMainCamera, &stPreviousICam, &stPreviousJCam, &stPreviousKCam);
                    CAM_fn_vActualizeAViewport(0);
                    FUN_0046f6d0(_p_stVpt);
                }
            }
        }

        for (i = 0; i < shNbOfMirror; i++)
        {
            if (!bRejected[i])
            {
                bViewingInMirror = 1;
                GLI_vWaterplaneDisable2DSinus();
                HIE_fn_bInitCameraMatrixStack(_p_stVpt);
                HIE_fn_vPushMatrix(hHandleOfMirror[i]);
                HIE_fn_vPushOnCameraMatrixStack(hHandleOfMirror[i]);
                SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(_p_stVpt, hSectorOfMirror[i]);
                SECT_fn_vSendFogToViewport(_p_stVpt, hSectorOfMirror[i]);
                if (bTVMode)
                {
                    struct GEO_tdstVisualSet_ *hVisualSet;
                    struct GEO_tdstGeometricObject_* hObject;
                    MTH_tdxReal xThreshold;
                    ACP_tdxHandleOfMaterial hMaterial;
                    struct GLI_tdstTexture_* p_stTexture;
                    unsigned long ulTextureOp;

                    hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(hMirrorIPO));
                    GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
                    hMaterial = FUN_004fdaf0(hObject, 0, 0);
                    p_stTexture = FUN_00486300(hMaterial, 0);
                    ulTextureOp = FUN_004863c0(hMaterial, 0);
                    GLI_xSetMaterialTexture(hMaterial, FUN_004857f0());
                    GLI_Material_fn_lSetTextureOp(hMaterial, 0, 2);
                    fn_vSendOneModuleToViewPort(_p_stVpt, hHandleOfMirror[i], _lDrawMask & 0xF7FFFFFF);
                    GLI_xSendListToViewport(_p_stVpt);
                    GLI_xSetMaterialTexture(hMaterial, p_stTexture);
                    GLI_Material_fn_lSetTextureOp(hMaterial, 0, ulTextureOp);
                }
                else
                    fn_vSendOneModuleToViewPort(_p_stVpt, hHandleOfMirror[i], _lDrawMask & 0xF7FFFFFF);
                GLI_xSendListToViewport(_p_stVpt);
                FUN_00494a30();
                GLI_vClearListOfLightInViewport(_p_stVpt);
                HIE_fn_bPopMatrix();
                HIE_fn_bPopOnCameraMatrixStack();
                bViewingInMirror = 0;
            }
        }
    }

    SCT_g_DrawingMirrored = 0;
    if (!g_bMirrorOnly)
        SCT_fn_vSendSectorWhereIAmToViewport(_p_stAbsolutePositionOfCamera, _p_stVpt, _hSprObjSector, _lDrawMask);
}

void SCT_fn_vPreClippingForOnePortal(struct HIE_tdstSuperObject_* _hIPOMirror)
{
    struct HIE_tdstSuperObject_* hPortalCamera;
    struct HIE_tdstSuperObject_* hChild;
    struct HIE_tdstSuperObject_* hSprObjPortalSector;
    struct PO_tdstPhysicalObject_* hPO;
    struct GEO_tdstGeometricObject_* p_stObject;
    struct MAT_tdstTransformation_ stTransMatrix;
    struct MTH3D_tdstVector_ stPoint;
    struct MTH3D_tdstVector_ stVector;
    struct MTH3D_tdstVector_ stPosCam;
    struct MTH3D_tdstVector_ stNormal;
    short i;
    short k;
    short xNbFaces;
    short idxPt1;
    short idxPt2;
    short idxPt3;

    hPortalCamera = fn_hGetPortalCamera(HIE_fn_hGetSuperObjectObject(_hIPOMirror));
    if (hPortalCamera)
    {
        stTransMatrix = *hPortalCamera->hGlobalMatrix;
        MTH3D_M_vCopyVector(&stPoint, &stTransMatrix.stTransformMatrix.stCol_0);
        MTH3D_M_vCopyVector(&stNormal, &stTransMatrix.stTransformMatrix.stCol_1);
        MTH3D_M_vCopyVector(&stVector, &stTransMatrix.stTransformMatrix.stCol_2);
        MTH3D_M_vCopyVector(&stPosCam, &stTransMatrix.stTransformMatrix.stCol_3);

        hSprObjPortalSector = GAM_fn_hGetCurrentSector(hPortalCamera);
        for (hChild = hSprObjPortalSector->hFirstElementDyn, i = 0; hChild; hChild = hChild->hNextBrotherDyn, i++)
        {
            if (hChild->ulTypeOfLinkedObject & HIE_C_ulIPO)
            {
                hPO = IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(hChild));
                if (PO_fn_hGetVisualSet(hPO)->xType != 0)
                    return;
                p_stObject = PO_fn_hGetVisualSet(hPO)->d_p_stLodDefinitions->p_stGeometricObject;
                for (i = 0; i < p_stObject->xNbElements; i++)
                {
                    switch (p_stObject->d_xListOfElementsTypes[i])
                    {
                    case GEO_C_xElementIndexedTriangles:
                        GEO_vSetElementVisibleInPortalFlag(p_stObject, i, 0);
                        xNbFaces = GEO_lGetIndexedTriangleNbFaces(p_stObject, i);
                        for (k = 0; k < xNbFaces; k++)
                        {
                            GEO_vGetFaceOfIndexedTriangles(p_stObject, i, k, &idxPt1, &idxPt2, &idxPt3);
                            GEO_vGetPointOfObject(p_stObject, &stPoint, idxPt1);
                            MTH3D_M_vSubVector(&stVector, &stPosCam, &stPoint);
                            if (MTH3D_M_xDotProductVector(&stNormal, &stVector) > 0.0f)
                            {
                                GEO_vSetElementVisibleInPortalFlag(p_stObject, i, 1);
                                break;
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

void SCT_fn_vDoPreClippingForPortal(struct HIE_tdstSuperObject_* _hSector)
{
    struct HIE_tdstSuperObject_* hChild;
    long i;

    LST2_M_DynamicForEachElementOf(_hSector, hChild, i)
    {
        if (hChild->ulTypeOfLinkedObject & 0x40)
            SCT_fn_vPreClippingForOnePortal(hChild);
        else
            SCT_fn_vDoPreClippingForPortal(hChild);
    }
}

void SCT_fn_vInitMirrorFlagForAllSectors(struct HIE_tdstSuperObject_* _hStaticRoot)
{
    struct HIE_tdstSuperObject_* hSector;
    long i;

    LST2_M_DynamicForEachElementOf(_hStaticRoot, hSector, i)
    {
        if (HIE_fn_bFindMirrorInHierarchy(hSector))
        {
            hSector->lDrawModeMask &= ~0x10000000;
            SCT_fn_vDoPreClippingForPortal(hSector);
        }
    }
}
