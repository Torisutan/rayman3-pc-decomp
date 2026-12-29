#include <stddef.h>
#include "AI.h"
#include "acp_base.h"
#include "HDL.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "IPO.h"
#include "IPT.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "GLI.h"
#include "HMU.h"
#include "TMR.h"
#include "TXT.h"
#include "ago.h"
#include "SPO/HieDrw.h"

#include "PLD.h"
#include "POS.h"

#include "ISI.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_HatchLines.h"

void GLI_lSendVisualSetToViewportBV2(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, struct MTH3D_tdstVector_ *p_xCenter, float xRadiusOfSphere, int lDrawModeMask);
void GLI_vSetLensFlareRef(struct HIE_tdstSuperObject_ *hSprObj);
struct GEO_tdstBoundingSphere_* PO_fn_hGetBoundingVolume(struct PO_tdstPhysicalObject_* _hPhysicalObject);

#define HIE_C_Flag_ulCheckVisibleChildren		0x00000800
struct HIE_tdstSuperObject_ *g_hFakeInstance;
#define HIE_C_InheritableFlags  \
	(GLI_C_lIsNotVisibleInRealWorld|\
	 GLI_C_lIsNotVisibleInSymetricWorld|\
	 GLI_C_lIsNotDrawingSuperObjectBoundingVolume|\
	 GLI_C_lIsNotDrawingInMirror|\
	 GLI_C_lNotInvertBackfaces|\
	 GLI_C_lNotHideWhatIsUnderWater|\
	 GLI_C_lIsNotWired)
#define SPO_M_UpdateLightsAfterSending(_hSO,_hLight,_hVpt)  \
{                                                           \
    if(_hLight)                                             \
    {                                                       \
        GLI_vPopLightsInViewport(_hVpt , 1);                \
    }                                                       \
    if (HIE_fn_bGetSuperObjectExcluLight(_hSO))             \
        GLI_xSetViewportLightsOnOff(1);                     \
}
#define SPO_M_UpdateLightsBeforeSending(_hSO,_hLight,_hVpt) \
{                                                           \
    if (HIE_fn_bGetSuperObjectExcluLight(_hSO))             \
        GLI_xSetViewportLightsOnOff(0);                     \
    _hLight=HIE_fn_hGetSuperObjectLight(_hSO);              \
    if(_hLight)                                             \
        GLI_vAddLightToViewport(_hVpt,_hLight);             \
}
long GEO_lCullingSphereNoMMM ( struct GLD_tdstViewportAttributes_ *p_stVpt , struct MTH3D_tdstVector_ *p_stShereCenter , MTH_tdxReal xRadius, struct MAT_tdstTransformation_ *p_stMatrix, long _lCullingresult );

#define HIE_M_MustBeDisplayed(_lDrawMask)  \
  (( (_lDrawMask&GLI_C_lIsNotVisibleInRealWorld)     &&   (_lDrawMask&GLI_C_lIsNotDrawingInMirror) ) || \
   ( (_lDrawMask&GLI_C_lIsNotVisibleInSymetricWorld) &&  !(_lDrawMask&GLI_C_lIsNotDrawingInMirror) ))
void HIE_fn_vPopMatrix (void);
void HIE_fn_vPopOnCameraMatrixStack();
void HIE_fn_vPushOnCameraMatrixStack(struct HIE_tdstSuperObject_ *_hSprObj);

void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt, struct HIE_tdstSuperObject_ *_hSprObj , long _lDrawMask);

long g_lDisplayPriority = 0;
unsigned char g_ucNbRLIUse = 0;
unsigned char g_ucIndex1 = 0;
unsigned char g_ucIndex2 = 0;
int g_cDrawAModifier = 0;
int GLI_g_CurrentSkinMaterial;
int GLI_g_CurrentSkinIndex;
unsigned char bViewingInMirror;
float g_xPercent;
struct HIE_tdstSuperObject_* gd_hFixSPO[32];

__inline void HIE_fn_vFastPS2PopMatrix(void)
{
    if (PS2_MatStackIndex)
    {
        struct MAT_tdstTransformation_* p_stMatrix;

        p_stMatrix = &PS2_MatStack[--PS2_MatStackIndex];
        HIE_g_hCurrentMatrix = (int)p_stMatrix; g_p_stCurrentMatrix = (int)p_stMatrix;
    }
}

__inline void HIE_fn_vSendCharacterModuleToViewPortPS2(struct GLD_tdstViewportAttributes_* _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _DrawMask)
{
    float xAlpha;
    float xLevel;
    void* hRLI;

    if (!(unsigned char)(_hSprObj->ulFlags & 2))
    {
        xLevel = GEO_xGetZFarTransparencyLevel();
        xAlpha = xLevel * _hSprObj->fTransparenceLevel;
        if (xAlpha > 10.0f)
        {
            GLI_vSetGlobalAlpha(xAlpha);
            Global_CharacterModuleBeingDisplayed = (int)_hSprObj;
            if (_hSprObj->ulTypeOfLinkedObject == 8)
                GLIPS2_vSendCharacterVisualSetToViewport(PO_fn_hGetVisualSet(_hSprObj->hLinkedObject.p_stPhysicalObject), _DrawMask);
            else if (_hSprObj->ulTypeOfLinkedObject == 0x20)
            {
                hRLI = (void*)IPO_fn_hGetRadiosity(_hSprObj->hLinkedObject.p_stInstanciatedPhysicalObject);
                GLI_lSendVisualSetToViewportWithRLI2(_hVpt, PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(_hSprObj->hLinkedObject.p_stInstanciatedPhysicalObject)), 0, _DrawMask, hRLI);
            }
        }
    }
}

MTH_tdxReal COL_fn_xGetRadiusOfBoundingSphere(struct COL_tdstBoundingSphere_ *_hBoundingSphere);
static __inline ACP_tdxBool HIE_fn_SO_bHasABoxBoundingVolume(struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulTypeOfBoundingVolume);
}

void SHW_fn_vInitShadow(short _hGLDDevice, int bMustAlloc)
{
    struct GEO_tdstColor_ stShadowPolygonColor;
    short i;
    struct GEO_tdstGeometricObject_** p_hHandleGeoShwObj;
    short* p_hHandleOfElementForShadow;
    unsigned char ucOldHMUNormalBloc;
    unsigned char ucOldHMUTempBloc;
    static struct GLI_tdstMaterial_* s_hShadowPolygonVisualMaterialLocal;

    if (!bMustAlloc && !g_hShadowPolygonVisualMaterial)
        return;

    ucOldHMUNormalBloc = HMU_fn_ucGetActualNormalMemoryBlockUsed();
    ucOldHMUTempBloc = HMU_fn_ucGetActualTempMemoryBlockUsed();
    HMU_fn_vSetMemoriesInFixMode();

    if (!g_hShadowPolygonVisualMaterial)
    {
        GLI_xCreateMaterial(&g_hShadowPolygonVisualMaterial);
        s_hShadowPolygonVisualMaterialLocal = g_hShadowPolygonVisualMaterial;
    }
    else
    {
        g_hShadowPolygonVisualMaterial = s_hShadowPolygonVisualMaterialLocal;
    }

    stShadowPolygonColor.xR = 0.0f;
    stShadowPolygonColor.xG = 0.0f;
    stShadowPolygonColor.xB = 0.0f;
    stShadowPolygonColor.xA = 0.0f;
    GLI_xSetMaterialAmbientCoef(g_hShadowPolygonVisualMaterial, &stShadowPolygonColor);
    GLI_xSetMaterialDiffuseCoef(g_hShadowPolygonVisualMaterial, &stShadowPolygonColor);
    GLI_xSetMaterialSpecularCoef(g_hShadowPolygonVisualMaterial, 2, &stShadowPolygonColor);
    GLI_xSetMaterialType(g_hShadowPolygonVisualMaterial, 0xFFFFFFFF);
    GLD_bGetDeviceAttributes(_hGLDDevice, &g_stDevAttrib);
    GLI_xSetMaterialTexture(g_hShadowPolygonVisualMaterial, g_p_stTextureOfTextureShadow);

    p_hHandleGeoShwObj = g_p_hHandleOfGeometricShadowObject;
    p_hHandleOfElementForShadow = g_p_hHandleOfElementForShadow;
    for (i = 0; i < 10; i++, p_hHandleGeoShwObj++, p_hHandleOfElementForShadow++)
    {
        if (bMustAlloc && !*p_hHandleGeoShwObj)
        {
            GEO_vCreateGeometricObject(p_hHandleGeoShwObj, 100, 1);
            GEO_vCreateElementIndexedTriangles(*p_hHandleGeoShwObj, p_hHandleOfElementForShadow, 48, 100, 1);
        }
        GEO_vSetVisualMaterialOfIndexedTriangles(*p_hHandleGeoShwObj, *p_hHandleOfElementForShadow, g_hShadowPolygonVisualMaterial);
        FUN_004894f0(*p_hHandleGeoShwObj);
    }

    HMU_fn_vSetActualNormalMemoryBlock(ucOldHMUNormalBloc);
    HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
}

struct MAT_tdstTransformation_* HIE_hRetrieveCurrentMatrix(void)
{
	return HIE_fn_pGetCurrentInCamCoordsMatrix();
}

void HIE_fn_vSendStaticWorldToViewport(GLD_tdxHandleToViewportAttributes _hVpt,
                                        struct HIE_tdstSuperObject_ *_hSprObj,
                                        long _DrawMask,
                                        long _lCullingResult)
{
    ACP_tdxIndex i;
    struct HIE_tdstSuperObject_ *hChild;
    long lCullingResult;
    void * hParallelBox;
    struct MTH3D_tdstVector_ *p_stBdvMinPoint, *p_stBdvMaxPoint;
    struct MTH3D_tdstVector_ stMinPoint, stMaxPoint;
    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
    HIE_fn_vPushMatrix(_hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    if (_hSprObj->ulFlags & 0x80000)
        FUN_0049ac70(1, _hSprObj->ulOutlineColor, 0.5f);
    if (_lCullingResult != GEO_C_lCullingOut)
    {
        if (HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ))
        {
            fn_vSendOneModuleToViewPort(_hVpt, _hSprObj, _DrawMask);
        }
    }

    HIE_M_ForEachChildOf(_hSprObj, hChild, i)
    {
        hParallelBox = hChild->hVisualBoundingVolume;
        if ( hParallelBox )
        {
            struct MAT_tdstTransformation_ *hMatrix;
            p_stBdvMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stBdvMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
            hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hChild);
            if(hMatrix->eType != MAT_eTransform_Identity)
            {
                MTH3D_M_vAddVector(&stMinPoint, ((struct MTH3D_tdstVector_ *)&hMatrix->stTransformMatrix.stCol_3), p_stBdvMinPoint);
                MTH3D_M_vAddVector(&stMaxPoint, ((struct MTH3D_tdstVector_ *)&hMatrix->stTransformMatrix.stCol_3), p_stBdvMaxPoint);
                p_stBdvMinPoint = &stMinPoint;
                p_stBdvMaxPoint = &stMaxPoint;
            }

            lCullingResult = GEO_lCullingBox(_hVpt, p_stBdvMinPoint, p_stBdvMaxPoint, _lCullingResult);
        }
        else
        {
            lCullingResult = GEO_C_lCullingIntersect;
        }
        if ( (lCullingResult != GEO_C_lCullingOut) || (unsigned char)((hChild->ulFlags & HIE_C_Flag_ulCheckVisibleChildren) >> 10) )
        {
            HIE_fn_vSendStaticWorldToViewport(_hVpt,
                hChild,
                _DrawMask,
                lCullingResult);
        }
    }
    if (_hSprObj->ulFlags & 0x80000)
        FUN_0049ac70(0, _hSprObj->ulOutlineColor, 0.5f);
    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

void HIE_fn_vSendCharacterModulesToViewPort(void *hVpt,
                                             struct HIE_tdstSuperObject_ *hSprObj,
                                             long DrawMask)
{
    struct HIE_tdstSuperObject_ *hChild;
    GLI_tdxHandleToLight hLight;

    if (HIE_fn_SO_bIsSuperimposed(hSprObj))
        return;

    HIE_fn_vPushMatrix(hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(hSprObj);

    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(0);
    hLight = HIE_fn_hGetSuperObjectLight(hSprObj);
    if (hLight)
        GLI_vAddLightToViewport(hVpt, hLight);

    DrawMask &= HIE_fn_lGetSuperObjectDrawMask(hSprObj);
    if (HIE_M_MustBeDisplayed(DrawMask) && !HIE_fn_SO_bIsHidden(hSprObj))
        fn_vSendOneModuleToViewPort(hVpt, hSprObj, DrawMask);

    for (hChild = hSprObj->hFirstElementDyn;
         hChild != NULL;
         hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            HIE_fn_vSendCharacterModulesToViewPort(hVpt, hChild, DrawMask);
    }

    if (hLight)
        GLI_vPopLightsInViewport(hVpt, 1);
    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(1);

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

void HIE_fn_vSendCharacterDynShadowToViewPort(struct GLD_tdstViewportAttributes_ *_hVpt, struct HIE_tdstSuperObject_ *_hSprObj, int _DrawMask)
{
    struct HIE_tdstSuperObject_ *hChild;

    if (HIE_fn_SO_bIsSuperimposed(_hSprObj))
        return;

    HIE_fn_vPushMatrix(_hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
    if (HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden(_hSprObj) && HIE_fn_ulGetSuperObjectType(_hSprObj) == HIE_C_ulPO)
        GLI_vDrawVisualSetDynamicShadow(PO_fn_hGetVisualSet(_hSprObj->hLinkedObject.p_Void));

    for (hChild = _hSprObj->hFirstElementDyn;
         hChild != NULL;
         hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            HIE_fn_vSendCharacterDynShadowToViewPort(_hVpt, hChild, _DrawMask);
    }

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

void FUN_0051c0c0(struct HIE_tdstSuperObject_ *_hSprObj)
{
    struct HIE_tdstSuperObject_ *hChild;

    _hSprObj->lLastComputeFrame = HIE_gs_lCurrentFrame - 1;
    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            FUN_0051c0c0(hChild);
    }
}

void HIE_fn_SendListOfFakeInstanceToViewport(struct GLD_tdstViewportAttributes_ *_hVpt, struct _tdstCheapCharacterList *pCharList)
{
    struct MTH3D_tdstVector_ stPosition;
    struct MTH3D_tdstVector_ stX, stY, stZ;
    struct HIE_tdstSuperObject_ *hChild;
    unsigned long i;
    long DrawMask;

    g_hFakeInstance = pCharList->pReferenceObject;
    GLI_g_CurrentSkinIndex = -1;
    GLI_g_CurrentSkinMaterial = 0;
    pCharList->SDL = 1;
    POS_fn_vGetTranslationVector(g_hFakeInstance->hLocalMatrix, &stPosition);
    DrawMask = HIE_fn_lGetSuperObjectDrawMask(g_hFakeInstance);
    if (pCharList->hAuraVisualMaterial != NULL && SCT_g_DrawingMirrored == 0)
        pCharList->bAurasNeedToBeDrawn = 1;
    for (i = 0; i < pCharList->NumberOfCheapCharacter; i++)
    {
        if (pCharList->List[i].cActivity)
        {
            POS_fn_vSetTranslationVector(g_hFakeInstance->hLocalMatrix, &pCharList->List[i].stPosition);
            if (pCharList->ulOptionFlags & 4)
            {
                stX.xX = -pCharList->List[i].stDirection.xY;
                stX.xY = pCharList->List[i].stDirection.xX;
                stX.xZ = 0.0f;
                stY.xX = -pCharList->List[i].stDirection.xX;
                stY.xY = -pCharList->List[i].stDirection.xY;
                stY.xZ = 0.0f;
                stZ.xX = 0.0f;
                stZ.xY = 0.0f;
                stZ.xZ = 1.0f;
                MAT_fn_vSetRotationVectors(g_hFakeInstance->hLocalMatrix, &stX, &stY, &stZ);
            }
            FUN_0051c0c0(g_hFakeInstance);
            HIE_fn_vRefreshHierarchy(g_hFakeInstance);
            HIE_fn_vPushMatrix(g_hFakeInstance);
            if (PLD_fn_bIsInFix(M_GetEngineObject(g_hFakeInstance)))
                FUN_00492720(2);
            else
                FUN_00492720(1);
            for (hChild = g_hFakeInstance->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
            {
                if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
                    HIE_fn_vSendCharacterModulesToViewPort(_hVpt, hChild, DrawMask);
            }
            FUN_00492720(0);
            HIE_fn_vPopMatrix();
        }
    }
    POS_fn_vSetTranslationVector(g_hFakeInstance->hLocalMatrix, &stPosition);
    FUN_0051c0c0(g_hFakeInstance);
    g_hFakeInstance = NULL;
}

void FUN_0051c300(GLD_tdxHandleToViewportAttributes hVpt, struct HIE_tdstSuperObject_ *hSprObj, long DrawMask)
{
    unsigned long i;

    for (i = 0; i < g_lNbListOfCheapCharacterList; i++)
    {
        if (g_aListOfCheapCharacterList[i].NumberOfCheapCharacter > 0
            && g_aListOfCheapCharacterList[i].pReferenceObject == hSprObj
            && ((DrawMask & GLI_C_lIsNotDrawingInMirror) || (!g_aListOfCheapCharacterList[i].ulOptionFlags & 1)))
            HIE_fn_SendListOfFakeInstanceToViewport(hVpt, &g_aListOfCheapCharacterList[i]);
    }
}

ACP_tdxBool fn_b3dDataCanComputeLight(struct HIE_tdstSuperObject_* hSprObj);
void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState);
unsigned char GLI_bDoesLightAffectBV(struct GLI_tdstLight_ *p_stLight, struct MTH3D_tdstVector_ *p_stCenter, MTH_tdxReal xRadius);
void FUN_00592150(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct MTH3D_tdstVector_ *_p_stAmbientColor, struct MTH3D_tdstVector_ *_p_stDirection, struct MTH3D_tdstVector_ *_p_stColor);
void HIE_fn_vSendCharacterToViewport(struct GLD_tdstViewportAttributes_ *_hVpt, struct HIE_tdstSuperObject_ *_hSprObj, long _DrawMask, long _lCullingResult)
{
    void* pvTmp;
    struct HIE_tdstSuperObject_ *hChild;
    struct GLI_tdstLight_ *hLight;
    void *hBoundingSphere;
    ACP_tdxBool bCanComputeLight, bDisplayed, bIsACinematicActor, bOnPlatform, bDynamicShadowOn;
    MTH_tdxReal xTransparencyZoneLevel, xTransparencyZoneMax, xMaxZone, xMinZone;
    unsigned long ulCustomBit, ulFlags, ulDrawMask;
    unsigned char ucIndex1, ucIndex2, ucNbRLIUse;
    MTH_tdxReal xPercent;
    struct MTH3D_tdstVector_ *p_stSphereCenter;
    MTH_tdxReal xSphereRadius;
    struct HIE_tdstSuperObject_ *hFather;
    struct MAT_tdstTransformation_ *hMatrix;
    struct tdst3dData_ *h_3dData;
    long iLight;
    unsigned long i;

    hLight = NULL;
    xTransparencyZoneLevel = 0.0f;
    xTransparencyZoneMax = 0.0f;
    ulFlags = 0;
    ulDrawMask = 0;
    p_stSphereCenter = NULL;
    xSphereRadius = 0.0f;
    bDynamicShadowOn = FALSE;

    FUN_0051c300(_hVpt, _hSprObj, _DrawMask);
    HIE_fn_vRefreshHierarchy(_hSprObj);
    if (HIE_fn_SO_bIsSuperimposed(_hSprObj) || !M_ObjectIsActive((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(_hSprObj)))
        return;

    ulCustomBit = fn_ulStandardGameGetCustomBitsSO(_hSprObj);
    if (HIE_fn_SO_bIsHidden(_hSprObj) || (_hSprObj->lIL_Status == 4 && !(g_stEngineStructure.stEngineTimer.ulTrameNumber & 1)))
    {
        struct tdstStandardGame_ *hStdGame = M_GetMSHandle(_hSprObj, StandardGame);
        fn_vStandardGameSetCustomBits(hStdGame, ulCustomBit | GAM_C_CustBitOutOfVisibility);
        fn_vStandardGameSetUselessCulling(hStdGame, FALSE);
        return;
    }

    bOnPlatform = FALSE;
    hFather = HIE_M_hGetSuperObjectFather(_hSprObj);
    if (hFather && (HIE_fn_ulGetSuperObjectType(hFather) == HIE_C_ulActor) && (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hFather, StandardGame)) != 0))
    {
        bOnPlatform = TRUE;
        HIE_fn_vPushMatrix(hFather);
        HIE_fn_vPushOnCameraMatrixStack(hFather);
    }

    HIE_fn_vPushMatrix(_hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    h_3dData = M_GetMSHandle(_hSprObj, 3dData);
    bIsACinematicActor = (ACP_tdxBool)(h_3dData->h_CurrentCineActor != NULL);
    GLI_g_CurrentSkinIndex = -1;
    GLI_g_CurrentSkinMaterial = 0;
    if (h_3dData->NbSkinMaterials != 0)
    {
        for (i = 0; i < h_3dData->NbSkinMaterials; i++)
        {
            GLI_vSetCurrentAnimatedTextureNumber(h_3dData->hSkinMaterial[i], h_3dData->xSkinIndex[i]);
            GLI_vLockAnimatedTexture(h_3dData->hSkinMaterial[i]);
        }
    }

    hBoundingSphere = _hSprObj->hVisualBoundingVolume;
    if (hBoundingSphere)
    {
        p_stSphereCenter = COL_fn_pGetCenterPointOfBoundingSphere(hBoundingSphere);
        xSphereRadius = COL_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
    }
    if (ulCustomBit & GAM_C_CustBitUsesTransparencyZone)
    {
        xTransparencyZoneMax = GEO_xGetZFar();
        xTransparencyZoneLevel = GEO_xGetZFarTransparencyZone();
        xMaxZone = MTH_M_xLongToReal(fn_ucStandardGameGetTransparencyZoneMaxSO(_hSprObj));
        xMinZone = MTH_M_xLongToReal(fn_ucStandardGameGetTransparencyZoneMinSO(_hSprObj));

        if (MTH_M_bIsNull(xTransparencyZoneMax))
        {
            GEO_vSetZFar(xMaxZone);
            GEO_vSetZFarTransparencyZone(MTH_M_xSub(xMaxZone, xMinZone));
        }
        else if (MTH_M_bLess(xMinZone, xTransparencyZoneMax))
        {
            GEO_vSetZFar(MTH_M_xMin(xTransparencyZoneMax, xMaxZone));
            GEO_vSetZFarTransparencyZone(MTH_M_xSub(GEO_xGetZFar(), xMinZone));
        }
        ulFlags = HIE_fn_SO_ulGetFlags(_hSprObj);
        _hSprObj->ulFlags = ulFlags | HIE_C_Flag_ModuleTransparency;
        ulDrawMask = HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
        HIE_fn_vSetSuperObjectDrawMask(_hSprObj, ulDrawMask & ~GLI_C_lIsNotGrided);
        _lCullingResult &= ~(GEO_C_lCullingNear | GEO_C_lCullingFar);
    }
    if ((_lCullingResult != GEO_C_lCullingIn) && hBoundingSphere)
        _lCullingResult = GEO_lCullingSphereNoMMM(_hVpt, p_stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), _lCullingResult);
    else
        _lCullingResult = GEO_C_lCullingIn;

    _DrawMask |= ~HIE_C_InheritableFlags;
    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
    if (HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden(_hSprObj) && ((_lCullingResult != GEO_C_lCullingOut) || bIsACinematicActor))
    {
        ulCustomBit &= ~GAM_C_CustBitOutOfVisibility;
        bDisplayed = TRUE;
        fn_vStandardGameSetUselessCulling(M_GetMSHandle(_hSprObj, StandardGame), TRUE);
    }
    else
    {
        if (g_ucCurrentViewport == 0)
            ulCustomBit |= GAM_C_CustBitOutOfVisibility;
        bDisplayed = FALSE;
        fn_vStandardGameSetUselessCulling(M_GetMSHandle(_hSprObj, StandardGame), FALSE);
    }
    fn_vStandardGameSetCustomBits(M_GetMSHandle(_hSprObj, StandardGame), ulCustomBit);

    if (M_GetMSHandle(_hSprObj, 3dData)->xShadowQuality == 3
        && HIE_M_MustBeDisplayed(_DrawMask)
        && (ulCustomBit & GAM_C_CustBitActorHasShadow)
        && !HIE_fn_SO_bIsHidden(_hSprObj)
        && (_DrawMask & GLI_C_lIsNotDrawingInMirror))
    {
        struct tdst3dData_ *h_Current3dData = M_GetMSHandle(_hSprObj, 3dData);
        MTH_tdxReal xHeight = h_Current3dData->xSHWHeight;
        struct MTH3D_tdstVector_ *p_stLightDir = &h_Current3dData->stLightDirForDynamicShadow;

        if (_lCullingResult == GEO_C_lCullingOut)
        {
            struct MTH3D_tdstVector_ stShadowCenter;
            MTH_tdxReal xShadowRadius = MTH_M_xMul(xHeight, 0.5f);

            MTH3D_M_vMulScalarVector(&stShadowCenter, xShadowRadius, p_stLightDir);
            pvTmp = &stShadowCenter;
            MTH3D_M_vAddVector(pvTmp, p_stSphereCenter, &stShadowCenter);
            if (GEO_lCullingSphereNoMMM(_hVpt, &stShadowCenter, MTH_M_xAdd(xShadowRadius, xSphereRadius), HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), 0) != GEO_C_lCullingOut)
            {
                GLI_vSetDynShadowParam(FALSE, p_stLightDir, h_Current3dData->ucShadowRecLevel, xHeight, h_Current3dData->ucIsShadowClosed);
                for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
                {
                    if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
                        HIE_fn_vSendCharacterDynShadowToViewPort(_hVpt, hChild, _DrawMask);
                }
            }
        }
        else
        {
            GLI_vSetDynShadowParam(TRUE, p_stLightDir, h_Current3dData->ucShadowRecLevel, xHeight, h_Current3dData->ucIsShadowClosed);
            bDynamicShadowOn = TRUE;
        }
    }

    if (bDisplayed && (HIE_M_lGetNumberOfChildren(_hSprObj) > 0))
    {
        if (_hSprObj->ulFlags & 0x80000)
            FUN_0049ac70(1, _hSprObj->ulOutlineColor, 0.5f);
        ucNbRLIUse = fn_ucGetNumberOfRLIFromCharacter(_hSprObj, &ucIndex1, &ucIndex2, &xPercent);
        HIE_vSetCharactereRLI(ucNbRLIUse, ucIndex1, ucIndex2, xPercent);
        fn_v3dDataUpdateLightCounter(_hSprObj);
        bCanComputeLight = fn_b3dDataCanComputeLight(_hSprObj);

        if (ucNbRLIUse > 0)
        {
            GLI_xSetViewportLightsOnOff(0);
        }
        else
        {
            SPO_M_UpdateLightsBeforeSending(_hSprObj, hLight, _hVpt);
        }
        if (_hSprObj->lIL_Status != 0)
        {
            if (_hSprObj->lIL_Status == 2)
                GLI_xSetViewportLightsOnOff(0);
            else
                GLI_xSetViewportLightsOnOff(1);
            FUN_00592150(_hVpt, &_hSprObj->stIL_AmbientColor, &_hSprObj->stIL_ParallelDirection, &_hSprObj->stIL_ParallelColor);
        }
        else if (ucNbRLIUse == 0)
            GLI_xSetViewportLightsOnOff(1);
        if (_hSprObj->lIL_Status != 2)
        {
            if (hBoundingSphere)
            {
                struct MTH3D_tdstVector_ stTransformedCenter;

                hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj);
                xSphereRadius = MTH_M_xMul(MAT_fn_xGetMaxScale(hMatrix), xSphereRadius);
                MAT_fn_vApplyOnVertex(&stTransformedCenter, hMatrix, p_stSphereCenter);
                for (iLight = 0; iLight < gs_CurrentNumberOfLightInViewport; iLight++)
                {
                    if (GLI_bDoesLightAffectBV(gs_aDEF_p_CurrentListOfLight[iLight], &stTransformedCenter, xSphereRadius))
                        GLI_vSetLightActivityForChar(iLight, 1);
                    else
                        GLI_vSetLightActivityForChar(iLight, 0);
                }
            }
            else
                GLI_vResetTableOfActiveLightsForChar(bCanComputeLight != 0);
        }
        fn_vComputeGeometricJobs(_hSprObj);

        if (PLD_fn_bIsInFix(M_GetEngineObject(_hSprObj)))
            FUN_00492720(2);
        else
            FUN_00492720(1);
        for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        {
            if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
                HIE_fn_vSendCharacterModulesToViewPort(_hVpt, hChild, _DrawMask);
        }
        FUN_00492720(0);
        if (ucNbRLIUse > 0)
        {
            GLI_xSetViewportLightsOnOff(1);
        }
        else
        {
            SPO_M_UpdateLightsAfterSending(_hSprObj, hLight, _hVpt);
        }

        HIE_vSetCharactereRLI(0, 0, 0, 0);
        fn_vPutBackOldGeometricObjectsBeforeAnimPlayer();
        if (_hSprObj->ulFlags & 0x80000)
            FUN_0049ac70(0, _hSprObj->ulOutlineColor, 0.5f);
    }
    if (bDynamicShadowOn)
        GLI_vSetDynShadowState(FALSE);
    if (ulCustomBit & GAM_C_CustBitUsesTransparencyZone)
    {
        GEO_vSetZFar(xTransparencyZoneMax);
        GEO_vSetZFarTransparencyZone(xTransparencyZoneLevel);
        _hSprObj->ulFlags = ulFlags;
        HIE_fn_vSetSuperObjectDrawMask(_hSprObj, ulDrawMask);
    }

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();

    if (bOnPlatform)
    {
        HIE_fn_vPopMatrix();
        HIE_fn_vPopOnCameraMatrixStack();
    }
    GLI_g_CurrentSkinIndex = -1;
    GLI_g_CurrentSkinMaterial = 0;
}

int HIE_fn_bFindMirrorInHierarchy(struct HIE_tdstSuperObject_* _hSprObj)
{
    struct HIE_tdstSuperObject_* hChild;

    if (_hSprObj->ulTypeOfLinkedObject & 0x250)
        return 1;

    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_bFindMirrorInHierarchy(hChild))
            return 1;
    }

    return 0;
}

void HIE_fn_hFindAllMirrorsInHierarchy(GLD_tdxHandleToViewportAttributes hVpt, struct HIE_tdstSuperObject_ *hSprObj,
    struct HIE_tdstSuperObject_ **p_hHandleOfMirror, ACP_tdxHandleOfObject *p_hHandleOfGeometricMirror,
    short *p_shNbOfMirrors, short shNbMaxOfMirrors)
{
    ACP_tdxIndex                    i;
    struct HIE_tdstSuperObject_             *hChild;
    void *   hBoundingSphere = NULL;
    struct MTH3D_tdstVector_                stSphereCenter;
    MTH_tdxReal                     xSphereRadius;
    void *      hParallelBox = NULL;
    struct MTH3D_tdstVector_                stMinPoint;
    struct MTH3D_tdstVector_                stMaxPoint;
    struct MAT_tdstTransformation_        stIdentityMatrix;
    ACP_tdxBool                     bHasABoxBoundingVolume;
    long                            lType;

    lType = HIE_fn_ulGetSuperObjectType(hSprObj);
    bHasABoxBoundingVolume = HIE_fn_SO_bHasABoxBoundingVolume(hSprObj);
    if( bHasABoxBoundingVolume )
        hParallelBox = hSprObj->hVisualBoundingVolume;
    else
        hBoundingSphere = hSprObj->hVisualBoundingVolume;

    if ( (bHasABoxBoundingVolume) && (hParallelBox) )
    {
        struct MTH3D_tdstVector_    *p_stMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
        struct MTH3D_tdstVector_    *p_stMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
        struct MTH3D_tdstVector_    *p_stTranslation = ((struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(hSprObj)->stTransformMatrix.stCol_3);

        MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint , p_stTranslation);
        MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint , p_stTranslation);

        MAT_fn_vSetIdentity(&stIdentityMatrix);
    }
    if ( (!bHasABoxBoundingVolume) && (hBoundingSphere) )
    {
        MTH3D_M_vCopyVector(&stSphereCenter, COL_fn_pGetMinPointOfParallelBox(hBoundingSphere));
        xSphereRadius = COL_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
    }

    if
    (
        ( (!hBoundingSphere) && (!hParallelBox) )
        ||
        (
            (!bHasABoxBoundingVolume)
            && (GEO_lCullingSphere(hVpt, &stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(hSprObj), 0) != GEO_C_lCullingOut)
        )
        ||
        (
            (bHasABoxBoundingVolume)
            && (GEO_lCullingBox(hVpt, &stMinPoint, &stMaxPoint, 0) != GEO_C_lCullingOut)
        )
    )
    {
        if (lType & (HIE_C_ulMirror | HIE_C_ulPO_Mirror | HIE_C_ulIPO_Mirror))
        {
            if (*p_shNbOfMirrors < shNbMaxOfMirrors)
            {
                p_hHandleOfMirror[*p_shNbOfMirrors] = hSprObj;
                if (lType == HIE_C_ulMirror)
                    p_hHandleOfGeometricMirror[*p_shNbOfMirrors] = HIE_fn_hGetSuperObjectObject(hSprObj);
                else if (lType == HIE_C_ulPO_Mirror)
                {
                    GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(HIE_fn_hGetSuperObjectObject(hSprObj)), 0, &VoidReal, &GeoHandle);
                    p_hHandleOfGeometricMirror[*p_shNbOfMirrors] = GeoHandle;
                }
                else if (lType == HIE_C_ulIPO_Mirror)
                {
                    GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(hSprObj))), 0, &VoidReal, &GeoHandle);
                    p_hHandleOfGeometricMirror[*p_shNbOfMirrors] = GeoHandle;
                }
                (*p_shNbOfMirrors)++;
            }
        }
        HIE_M_ForEachChildOf(hSprObj, hChild, i)
        {
            HIE_fn_hFindAllMirrorsInHierarchy(hVpt, hChild, p_hHandleOfMirror,
                                               p_hHandleOfGeometricMirror,
                                               p_shNbOfMirrors, shNbMaxOfMirrors);
        }
    }
}

void HIE_fn_vSendSPOToFixViewport
(
    GLD_tdxHandleToViewportAttributes   _hVpt,
    struct HIE_tdstSuperObject_                 *_hSprObj,
    long                                _DrawMask,
    long                                _lCullingResult
)
{
    ACP_tdxIndex                        i;
    struct HIE_tdstSuperObject_                 *hChild;
    GLI_tdxHandleToLight                hLight;
    void *       hBoundingSphere = NULL;
    ACP_tdxBool                         bDisplayed;
    struct MTH3D_tdstVector_                    stSphereCenter;
    MTH_tdxReal                         xSphereRadius = 0.0f;
    unsigned long                       ulCustomBit;
    unsigned char                       ucIndex1, ucIndex2, ucNbRLIUse ;
    MTH_tdxReal                         xPercent ;

    if (_hSprObj->ucSuperImposedOnWhichViewport != g_ucCurrentViewport)
        return;
    HIE_fn_vPushMatrix (_hSprObj);

    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    if ( HIE_fn_ulGetSuperObjectType(_hSprObj) == HIE_C_ulActor )
    {
        if( HIE_M_lGetNumberOfChildren(_hSprObj) > 0)
        {
            struct tdstStandardGame_* hStdGame = M_GetMSHandle(_hSprObj,StandardGame);

            hBoundingSphere = _hSprObj->hVisualBoundingVolume;
            if ( hBoundingSphere )
            {
                MTH3D_M_vCopyVector(&stSphereCenter, COL_fn_pGetMinPointOfParallelBox(hBoundingSphere));
                xSphereRadius = COL_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
            }

            if( (_lCullingResult != GEO_C_lCullingIn) && hBoundingSphere )
                _lCullingResult = GEO_lCullingSphereNoMMM(_hVpt, &stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), _lCullingResult);
            else
                _lCullingResult = GEO_C_lCullingIn;

            _DrawMask |= ~HIE_C_InheritableFlags;
            _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
            ulCustomBit = fn_ulStandardGameGetCustomBitsSO(_hSprObj);
            if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) && (_lCullingResult != GEO_C_lCullingOut))
            {
                ulCustomBit &= ~GAM_C_CustBitOutOfVisibility;
                bDisplayed = TRUE;
                fn_vStandardGameSetUselessCulling(hStdGame,TRUE);
            }
            else
            {
                if (g_ucCurrentViewport == 0)
                    ulCustomBit |= GAM_C_CustBitOutOfVisibility;
                bDisplayed = FALSE;
                fn_vStandardGameSetUselessCulling(hStdGame,FALSE);
            }
            fn_vStandardGameSetCustomBits(hStdGame,ulCustomBit);

            if(bDisplayed)
            {

                SPO_M_UpdateLightsBeforeSending(_hSprObj , hLight , _hVpt);
                ucNbRLIUse = fn_ucGetNumberOfRLIFromCharacter (_hSprObj, &ucIndex1, &ucIndex2, &xPercent) ;
                HIE_vSetCharactereRLI ( ucNbRLIUse, ucIndex1, ucIndex2, xPercent ) ;

                HIE_M_ForEachChildOf(_hSprObj, hChild, i)
                if (HIE_fn_ulGetSuperObjectType(hChild)!=HIE_C_ulActor)
                {
                    {
            hChild->ucSuperImposedOnWhichViewport = _hSprObj->ucSuperImposedOnWhichViewport;
            HIE_fn_vSendSPOToFixViewport(_hVpt, hChild, _DrawMask , _lCullingResult);
        }
                }

                SPO_M_UpdateLightsAfterSending(_hSprObj , hLight , _hVpt);
                HIE_vSetCharactereRLI(0, 0, 0, 0) ;
            }
        }
        else
        {
        }
    }
    else
    {

        _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
        if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) )
            fn_vSendOneModuleToViewPort(_hVpt ,_hSprObj, _DrawMask);

        HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        if ( HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor )
            {
            hChild->ucSuperImposedOnWhichViewport = _hSprObj->ucSuperImposedOnWhichViewport;
            HIE_fn_vSendSPOToFixViewport(_hVpt, hChild, _DrawMask, _lCullingResult);
        }
    }

    HIE_fn_vPopMatrix ();
    HIE_fn_vPopOnCameraMatrixStack();
}

ACP_tdxBool HIE_fn_bSendSPOToFixViewport(struct GLD_tdstViewportAttributes_* p_stFixViewportAttr, int _lDrawMask)
{
    short xI;
    struct HIE_tdstSuperObject_** hSPO;
    char cSaveSinusEffectState;
    char cSaveGlobalFog;

    cSaveGlobalFog = GLI_cGlobalFogIsOn;
    GLI_cGlobalFogIsOn = 0;
    GLI_vFogOff();
    cSaveSinusEffectState = GLI_fn_SinusEffect_vGetState();
    if (!GLI_fn_SinusEffect_cIsSecondViewportAffected())
        GLI_fn_SinusEffect_vSetState(0);
    HIE_fn_bInitCameraMatrixStack(p_stFixViewportAttr);
    for (xI = 0, hSPO = (struct HIE_tdstSuperObject_**)gd_hFixSPO; xI < g_xFixIndex; xI++, hSPO++)
    {
        if ((*hSPO)->ulFlags |= 0x40000)
            GAM_fn_vClipFixObject(p_stFixViewportAttr);
        HIE_fn_vSendSPOToFixViewport(p_stFixViewportAttr, (*hSPO), _lDrawMask & (*hSPO)->lDrawModeMask, 0);
        if ((*hSPO)->ulFlags |= 0x40000)
            GAM_fn_vResetClipFixObject(p_stFixViewportAttr);
    }
    GLI_fn_SinusEffect_vSetState(cSaveSinusEffectState);
    GLI_cGlobalFogIsOn = cSaveGlobalFog;
    if (cSaveGlobalFog)
        GLI_vFogOn();
    return 1;
}

struct GEO_tdstGeometricObject_ *HIE_fn_p_stGetGeometricObjectFromSuperObject(struct HIE_tdstSuperObject_ *h_SuperObject)
{
    unsigned long   ulSOType;
    void           *h_PO;
    MTH_tdxReal     p_xThreshold;
    struct GEO_tdstGeometricObject_ *p_stObject;

    p_stObject = NULL;

    ulSOType = h_SuperObject->ulTypeOfLinkedObject;

    if (ulSOType == HIE_C_ulEDT_Geometric)
    {
        p_stObject = h_SuperObject->hLinkedObject.p_Void;
    }
    else if (ulSOType & (HIE_C_ulPO | HIE_C_ulPO_Mirror))
    {
        h_PO = h_SuperObject->hLinkedObject.p_Void;
        GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(h_PO), 0, &p_xThreshold, &p_stObject);
    }
    else if (ulSOType & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
    {
        h_PO = h_SuperObject->hLinkedObject.p_Void;
        h_PO = IPO_fn_hGetPhysicalObject(h_PO);
        GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(h_PO), 0, &p_xThreshold, &p_stObject);
    }
    return p_stObject;
}

void FUN_0051d190(struct HIE_tdstSuperObject_ *_hSprObj)
{
    struct HIE_tdstSuperObject_ *hChild;
    long i;
    struct GEO_tdstVisualSet_ *p_stVisualSet;

    if (HIE_fn_ulGetSuperObjectType(_hSprObj) == HIE_C_ulPO)
    {
        p_stVisualSet = (struct GEO_tdstVisualSet_ *)((struct PO_tdstPhysicalObject_ *)HIE_fn_hGetSuperObjectObject(_hSprObj))->_hVisualSet;
        if (p_stVisualSet->xType == 0)
        {
            if (p_stVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject->xNbPoints > 52)
                _hSprObj->ulFlags &= ~HIE_C_Flag_ulRenderOnNearPlane;
            else
                _hSprObj->ulFlags |= HIE_C_Flag_ulRenderOnNearPlane;
        }
    }
    _hSprObj->ulFlags |= HIE_C_Flag_ulRenderOnNearPlane;
    HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        FUN_0051d190(hChild);
}

void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt,
									 struct HIE_tdstSuperObject_ *_hSprObj ,
									 long _lDrawMask)
{
    unsigned long	ulType;
    MTH_tdxReal		fGlobalAlphaTemp;
    MTH_tdxReal		fCullingTransparency;
    void * hBV = NULL;
    void * hBBox = NULL;
    struct MTH3D_tdstVector_ stCenter;
    MTH_tdxReal xRadius;
    void *hVS;
    struct IPO_tdstInstanciatedPhysicalObject_ *hIPO;
    void * hRLI;

    GLI_vSetLensFlareRef(_hSprObj);
    DAT_00841670 = NULL;
    g_lDisplayPriority = 0;
    fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
    fCullingTransparency = GEO_xGetZFarTransparencyLevel();
    GLI_vSetGlobalAlpha( fCullingTransparency * HIE_fn_fGetSuperObjectTransparenceLevel(_hSprObj) );
    if (!(_lDrawMask & GLI_C_lIsNotGrided) && HIE_fn_fGetSuperObjectTransparenceLevel(_hSprObj) < 5.0f)
        return;

    ulType = HIE_fn_ulGetSuperObjectType(_hSprObj);
    if( ulType == HIE_C_ulPO )
    {
        hBV = PO_fn_hGetBoundingVolume(HIE_fn_hGetSuperObjectObject(_hSprObj));
        if (fCullingTransparency < 1.0f)
            return;
        if ((HIE_M_hGetSuperObjectFather(_hSprObj)->ulTypeOfLinkedObject == HIE_C_ulActor) && (HIE_M_hGetSuperObjectFather(_hSprObj)->ulFlags & HIE_C_Flag_ulRenderOnNearPlane))
            FUN_0051d190(HIE_M_hGetSuperObjectFather(_hSprObj));
        MTH3D_M_vCopyVector(&stCenter, COL_fn_pGetMinPointOfParallelBox(hBV));
        xRadius = COL_fn_xGetRadiusOfBoundingSphere(hBV);
        hVS = PO_fn_hGetVisualSet(HIE_fn_hGetSuperObjectObject(_hSprObj));

        if ((g_ucNbRLIUse == 0) && (GLI_lGetVisualSetNumbertOfLOD(hVS) == 1))
        {
            hRLI = GLI_hGetRLI(hVS, 0);
            GLI_lSendVisualSetToViewportWithRLI2Flag(_hVpt, hVS, &stCenter, _lDrawMask, hRLI, _hSprObj->ulFlags);
        }
        else if (g_ucNbRLIUse == 1)
        {
            hRLI = GLI_hGetRLI(hVS, g_ucIndex1);
            GLI_lSendVisualSetToViewportWithRLI2Flag(_hVpt, hVS, &stCenter, _lDrawMask, hRLI, _hSprObj->ulFlags);
        }
        else if (g_ucNbRLIUse == 2)
        {
            hRLI = GLI_hComputeBlendRLI(hVS, g_ucIndex1, g_ucIndex2, 0, g_xPercent);
            if (hRLI != NULL)
            {
                GLI_lSendVisualSetToViewportWithRLI2Flag(_hVpt, hVS, &stCenter, _lDrawMask, hRLI, _hSprObj->ulFlags);
                ISI_fn_vFreeISI(hRLI);
            }
            else
            {
                if ((hBV == NULL) && (hBBox == NULL))
                    GLI_lSendVisualSetToViewport2(_hVpt, hVS, &stCenter, _lDrawMask);
                else
                    GLI_lSendVisualSetToViewportBV2(_hVpt, hVS, &stCenter, xRadius, _lDrawMask);
            }
        }
        else
        {
            if ((hBV == NULL) && (hBBox == NULL))
                GLI_lSendVisualSetToViewport2(_hVpt, hVS, &stCenter, _lDrawMask);
            else
                GLI_lSendVisualSetToViewportBV2(_hVpt, hVS, &stCenter, xRadius, _lDrawMask);
        }
    }
    else if( ulType == HIE_C_ulIPO )
    {
        hBV = PO_fn_hGetBoundingVolume(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
        MTH3D_M_vCopyVector(&stCenter, COL_fn_pGetMinPointOfParallelBox(hBV));
        xRadius = COL_fn_xGetRadiusOfBoundingSphere(hBV);
        hIPO = HIE_fn_hGetSuperObjectObject(_hSprObj);
        DAT_00841670 = hIPO;
        g_lDisplayPriority = _hSprObj->lDisplayPrioriry;
        hRLI = IPO_fn_hGetRadiosity(hIPO);
        IPO_fn_vComputeRadiosity(hIPO);
        GLI_lSendVisualSetToViewportWithRLI2(_hVpt, PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj))), &stCenter, _lDrawMask, hRLI);
    }
    else if( ulType == HIE_C_ulIPO_Mirror )
    {
        if (bViewingInMirror)
        {
            hBV = PO_fn_hGetBoundingVolume(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            MTH3D_M_vCopyVector(&stCenter, COL_fn_pGetMinPointOfParallelBox(hBV));
            xRadius = COL_fn_xGetRadiusOfBoundingSphere(hBV);
            hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(_hSprObj));
            GLI_fn_vDrawMirror(1);
            GLI_lSendVisualSetToViewportWithRLI2(_hVpt, PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj))), &stCenter, _lDrawMask, hRLI);
            GLI_fn_vDrawMirror(0);
        }
    }
    else if (ulType & (HIE_C_ulEDT_Geometric | HIE_C_ulSpecialEffect))
    {
        GLI_xSendObjectToViewportWithLights(_hVpt, HIE_fn_hGetSuperObjectObject(_hSprObj), _lDrawMask);
    }
    else if (ulType & 0x80000)
    {
        g_cDrawAModifier = 1;
        GLI_xSendObjectToViewportWithLights(_hVpt, *(ACP_tdxHandleOfObject *)HIE_fn_hGetSuperObjectObject(_hSprObj), _lDrawMask);
        g_cDrawAModifier = 0;
    }

    GLI_vSetGlobalAlpha( fGlobalAlphaTemp );
}
