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

#define HIE_M_MustBeDisplayed(_lDrawMask)  \
  (( (_lDrawMask&GLI_C_lIsNotVisibleInRealWorld)     &&   (_lDrawMask&GLI_C_lIsNotDrawingInMirror) ) || \
   ( (_lDrawMask&GLI_C_lIsNotVisibleInSymetricWorld) &&  !(_lDrawMask&GLI_C_lIsNotDrawingInMirror) ))
#define GLI_C_lIsNotDrawingInMirror					0x2000000
#define GLI_C_lIsNotVisibleInRealWorld				0x800000
#define GLI_C_lIsNotVisibleInSymetricWorld			0x1000000
#define HIE_C_Flag_ulHidden						0x00000002
static __inline ACP_tdxBool HIE_fn_SO_bIsHidden(struct HIE_tdstSuperObject_ *_hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulHidden);
}
static __inline ACP_tdxBool HIE_fn_SO_bIsSuperimposed(struct HIE_tdstSuperObject_ *_hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulSuperimposed);
}
void HIE_fn_vPopMatrix (void);
void HIE_fn_vPopOnCameraMatrixStack();
void HIE_fn_vPushOnCameraMatrixStack(struct HIE_tdstSuperObject_ *_hSprObj);

#define HIE_VU_COPY_MATRIX(m_src, m_dst) PS2_ASM_UNPORTED()

#define HIE_VU_MULTIPLY_MATRIX(m_a, m_b, m_c, m_d) PS2_ASM_UNPORTED()

#define HIE_M_hGetGeoOfVisualSet(_hVisualSet) (GLI_vGetVisualSetLOD(_hVisualSet, 0, &VoidReal, &GeoHandle), GeoHandle)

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
