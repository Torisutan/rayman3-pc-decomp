#include "GLI.h"
#include "GEO.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Camera.h"
#include "MAT.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_WaterEffect.h"

static __inline void GLI_vUnknownSetTexture(long _lStage);

BOOL FUN_00497aa0(void);

extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

float                    DAT_005f5e20;
unsigned long            DAT_005f5e2c;
D3DMATRIX DAT_005bf9d0 =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};
unsigned char            DAT_005bfa11 = 0xFF;

#define GLI_M_ulColor(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | ((unsigned long)(long)(_R) & 0xFF)) << 8) | ((unsigned long)(long)(_G) & 0xFF)) << 8) | ((unsigned long)(long)(_B) & 0xFF)))

void FUN_00494fb0(void);
void GLI_xRefreshAnimatedTexture(struct GLI_tdstMaterial_ *hMaterial);

void FUN_0047d3a0(void);

BOOL DAT_005f5e30 = 0;
unsigned char DAT_005f5e3a = 0;

void FUN_0047cd10(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture && p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ucIsLoaded)
        bAlpha = TRUE;
    else
        bAlpha = FALSE;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = TRUE;
    }
}

void FUN_0047cdc0(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstMaterial_ *hMaterial;
    struct GLI_tdstTexture_ *hTexture;
    unsigned long ulColor;
    float xAlpha;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    FUN_0047d3a0();
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha >= 0.98f)
    {
        xAlpha = 0.5f;
        ulColor = (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL) ? 0xFFFFFFFF : 0xFF000000;
    }
    else
    {
        ulColor = GLI_M_ulColor((long)(p_stGlobals->xGlobalAlpha * 255.0f), p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    hMaterial = p_stGlobals->hCurrentMaterial;
    if (hMaterial->a_stMultiMaterial[0].pst_Texture && (hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
        ulColor = (ulColor & 0xFF000000) | GLI_M_ulColor(0, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = hMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = hMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR += p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsAdd.xG += p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsAdd.xB += p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB;
    p_stGlobals->GLI_stColorsAdd.xA += p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA;
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;
    if (hTexture != (struct GLI_tdstTexture_ *)1 && hTexture != NULL && (hTexture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    p_stGlobals->GLI_stColorsAdd.xR += DAT_005f5e20;
    p_stGlobals->GLI_stColorsAdd.xG += DAT_005f5e20;
    p_stGlobals->GLI_stColorsAdd.xB += DAT_005f5e20;
    p_stGlobals->GLI_stColorsMul.xR += DAT_005f5e20;
    p_stGlobals->GLI_stColorsMul.xG += DAT_005f5e20;
    p_stGlobals->GLI_stColorsMul.xB += DAT_005f5e20;
}

void FUN_0047d090(struct tdstFogParams_ *p_stFog)
{
    float xDepthStart, xStart, xEnd, xBlendStart, xBlendEnd;
    struct GEO_tdstColor_ stColor;

    xBlendStart = p_stFog->xBlendStart * (1.0f / 255.0f);
    xBlendEnd = p_stFog->xBlendEnd * (1.0f / 255.0f);
    xEnd = p_stFog->xDepthEnd;
    xDepthStart = p_stFog->xDepthStart;
    if (xEnd - xDepthStart != 0.0f)
    {
        if (xBlendStart == 0.0f)
            xStart = xDepthStart;
        else
            xStart = (xDepthStart * xBlendEnd - xEnd * xBlendStart) / (xBlendEnd - xBlendStart);
    }
    else
        xStart = 0.0f;
    if (p_stFog->stColor.xR < 0.0f)
        p_stFog->stColor.xR = 0.0f;
    else if (p_stFog->stColor.xR > 1.0f)
        p_stFog->stColor.xR = 1.0f;
    if (p_stFog->stColor.xG < 0.0f)
        p_stFog->stColor.xG = 0.0f;
    else if (p_stFog->stColor.xG > 1.0f)
        p_stFog->stColor.xG = 1.0f;
    if (p_stFog->stColor.xB < 0.0f)
        p_stFog->stColor.xB = 0.0f;
    else if (p_stFog->stColor.xB > 1.0f)
        p_stFog->stColor.xB = 1.0f;
    if (FUN_00492730() && GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator != 8)
    {
        stColor.xR = p_stFog->stColor.xR * 0.5f;
        stColor.xG = p_stFog->stColor.xG * 0.5f;
        stColor.xB = p_stFog->stColor.xB * 0.5f;
        if (stColor.xR > 1.0f)
            stColor.xR = 1.0f;
        if (stColor.xG > 1.0f)
            stColor.xG = 1.0f;
        if (stColor.xB > 1.0f)
            stColor.xB = 1.0f;
        DAT_005f5e2c = GLI_M_ulColor(0, stColor.xR * 255.0f, stColor.xG * 255.0f, stColor.xB * 255.0f);
    }
    else
        DAT_005f5e2c = GLI_M_ulColor(0, p_stFog->stColor.xR * 255.0f, p_stFog->stColor.xG * 255.0f, p_stFog->stColor.xB * 255.0f);
    if (DAT_007eaf60.xFogStart != xStart)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGSTART, *(DWORD *)&xStart);
        DAT_007eaf60.xFogStart = xStart;
    }
    if (DAT_007eaf60.xFogEnd != xEnd)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGEND, *(DWORD *)&xEnd);
        DAT_007eaf60.xFogEnd = xEnd;
    }
    if (DAT_007eaf60.ulFogColor != DAT_005f5e2c)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGCOLOR, DAT_005f5e2c);
        DAT_007eaf60.ulFogColor = DAT_005f5e2c;
    }
}

void FUN_0047d320(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    if (p_stGlobals->xFogIsOn && p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog)
    {
        FUN_0047d090(p_stGlobals->p_stActiveFog);
        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
    }
}

void FUN_0047d360(void)
{
    if (DAT_007eaf60.ulZWriteEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
        DAT_007eaf60.ulZWriteEnable = TRUE;
    }
    DAT_005bfa11 = 0xFF;
}

static __inline void GLI_vSetTextureTransform(long _lStage, struct GLI_tdstMultiMaterial_ *p_stMulti)
{
    if (p_stMulti->c_UVSource < 4)
    {
        if (DAT_007eb020[_lStage].xTexCoordIndex != (float)p_stMulti->c_UVSource)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXCOORDINDEX, p_stMulti->c_UVSource);
            DAT_007eb020[_lStage].xTexCoordIndex = (float)p_stMulti->c_UVSource;
        }
    }
    else if (p_stMulti->c_UVSource == 4)
    {
        if (DAT_007eb020[_lStage].xTexCoordIndex != 65536.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL);
            DAT_007eb020[_lStage].xTexCoordIndex = 65536.0f;
        }
    }
    if (p_stMulti->c_UVSource == 4)
    {
        DAT_005bf9d0.m[0][0] = 0.5f;
        DAT_005bf9d0.m[1][0] = 0.0f;
        DAT_005bf9d0.m[0][1] = 0.0f;
        DAT_005bf9d0.m[1][1] = 0.5f;
        DAT_005bf9d0.m[2][0] = 0.0f;
        DAT_005bf9d0.m[2][1] = 0.0f;
        DAT_005bf9d0.m[3][0] = 0.5f;
        DAT_005bf9d0.m[3][1] = 0.5f;
        if (DAT_007eb020[_lStage].xTextureTransformFlags != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
            DAT_007eb020[_lStage].xTextureTransformFlags = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE0 + _lStage, &DAT_005bf9d0);
    }
    else
    {
        DAT_005bf9d0.m[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        DAT_005bf9d0.m[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        DAT_005bf9d0.m[0][1] = -(MTH_M_xMul(p_stMulti->a2_fDynamicRot[1], p_stMulti->fScaleV));
        DAT_005bf9d0.m[1][1] = MTH_M_xMul(p_stMulti->a2_fDynamicRot[0], p_stMulti->fScaleV);
        DAT_005bf9d0.m[2][0] = p_stMulti->a2_fDynamicTrans[0];
        DAT_005bf9d0.m[2][1] = p_stMulti->a2_fDynamicTrans[1];
        if (DAT_007eb020[_lStage].xTextureTransformFlags != 2.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, _lStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
            DAT_007eb020[_lStage].xTextureTransformFlags = 2.0f;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE0 + _lStage, &DAT_005bf9d0);
    }
}

long GLI_DRV_bBeginScene(void)
{
    FUN_0047d360();
    return 1;
}

static __inline void GLI_vUnknownSetTexture(long _lStage)
{
    if (DAT_007eb020[_lStage].p_stTexture != (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, _lStage, (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam);
        DAT_007eb020[_lStage].p_stTexture = (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam;
    }
    GLI_vSetTextureTransform(_lStage, DAT_007eafac);
}

void FUN_0047d3a0(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    switch (g_p_stCurrentMatrix->eType)
    {
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        GLI_M_vSetRenderState(DAT_007eaf60.ulNormalizeNormals, D3DRS_NORMALIZENORMALS, TRUE);
        break;
    default:
        GLI_M_vSetRenderState(DAT_007eaf60.ulNormalizeNormals, D3DRS_NORMALIZENORMALS, FALSE);
        break;
    }
    DAT_007eafac = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    if (DAT_007eafac->pst_Texture && DAT_007eafac->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(DAT_007eafac->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if (p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && !p_stGlobals->p_stObj->ucUnknown0C && p_stGlobals->p_stObj->d_dfVertexTransparency[DAT_007eafac->ulSetMaterialFunction]
        && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles)
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(DAT_007eafac->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    FUN_00494fb0();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            FUN_0047d090(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
        }
    }
    else
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    if (bAlpha)
    {
        switch (DAT_007eafac->c_Operator)
        {
        case 2:
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            if (DAT_007eafac->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            break;
        case 0:
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 5:
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
            break;
        case 1:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 11:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            break;
        case 8:
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            if (DAT_007eafac->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            GLI_M_vSetCullMode(D3DCULL_NONE);
            break;
        case 9:
        case 255:
            break;
        default:
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            break;
        }
        if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !GLI_BIG_GLOBALS->p_stObj->ucUnknown0C && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[DAT_007eafac->ulSetMaterialFunction])
        {
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        }
        if ((DAT_007eafac->ulTextureProperties & 3) == 0)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((DAT_007eafac->ulTextureProperties & 3) == 1)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((DAT_007eafac->ulTextureProperties & 3) == 2)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        else if ((DAT_007eafac->ulTextureProperties & 3) == 3)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        if (DAT_007eb020[0].p_stTexture != (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam);
            DAT_007eb020[0].p_stTexture = (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam;
        }
        GLI_vSetTextureTransform(0, DAT_007eafac);
    }
    else
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                FUN_0047d090(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
            }
        }
        else
        {
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
        }
        if (DAT_007eb020[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            DAT_007eb020[0].p_stTexture = NULL;
        }
    }
}

void FUN_0047e9b0(void)
{
    if (GLI_BIG_GLOBALS->lCurrentDrawMask & GLI_C_lIsWriteZBuffer)
    {
        if (DAT_007eaf60.ulZWriteEnable != FALSE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
            DAT_007eaf60.ulZWriteEnable = FALSE;
        }
    }
    else
    {
        if (DAT_007eaf60.ulZWriteEnable != TRUE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
            DAT_007eaf60.ulZWriteEnable = TRUE;
        }
    }
}

void FUN_0047ea10(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned char ucAdditive = 0;
    long bFog;

    DAT_007eafac = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    FUN_00494fb0();
    GLI_M_vSetCullMode(D3DCULL_NONE);
    if (DAT_007eafac->c_Operator != 0xFF)
    {
        if (DAT_007eafac->pst_Texture && DAT_007eafac->pst_Texture->ucIsLoaded)
        {
            switch (DAT_007eafac->c_Operator)
            {
            case 3:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0047d090(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
                    }
                }
                else
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                }
                if (DAT_007eafac->c_ColorOperator == 2)
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                else
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                break;
            case 8:
                if (DAT_007eafac->c_ColorOperator == 2)
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
                }
                else
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
                }
                break;
            case 0:
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
                ucAdditive = 1;
                break;
            case 5:
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
                ucAdditive = 1;
                break;
            case 1:
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
                bFog = p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog;
                if (bFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0047d090(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                break;
            case 11:
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
                bFog = p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog;
                if (bFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0047d090(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                break;
            case 255:
                break;
            default:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0047d090(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
                    }
                }
                else
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
                }
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                break;
            }
            if ((DAT_007eafac->ulTextureProperties & 3) == 0)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((DAT_007eafac->ulTextureProperties & 3) == 1)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((DAT_007eafac->ulTextureProperties & 3) == 2)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
            else if ((DAT_007eafac->ulTextureProperties & 3) == 3)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
            if (DAT_007eb020[0].p_stTexture != (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam);
                DAT_007eb020[0].p_stTexture = (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam;
            }
            GLI_vSetTextureTransform(0, DAT_007eafac);
            if (ucAdditive && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !GLI_BIG_GLOBALS->p_stObj->ucUnknown0C && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[DAT_007eafac->ulSetMaterialFunction])
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            }
        }
        else
        {
            if (p_stGlobals->xFogIsOn)
            {
                if (p_stGlobals->p_stActiveFog)
                {
                    FUN_0047d090(p_stGlobals->p_stActiveFog);
                    p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
                }
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            }
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        }
    }
}

void FUN_0047fe10(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;

    DAT_007eafac = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetCullMode(D3DCULL_NONE);
    if (DAT_007eafac->pst_Texture)
    {
        if ((DAT_007eafac->ulTextureProperties & 3) == 0)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((DAT_007eafac->ulTextureProperties & 3) == 1)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        }
        else if ((DAT_007eafac->ulTextureProperties & 3) == 2)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        else if ((DAT_007eafac->ulTextureProperties & 3) == 3)
        {
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
            GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        }
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                FUN_0047d090(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
            }
        }
        else
        {
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
        }
        FUN_00494fb0();
        switch (DAT_007eafac->c_Operator)
        {
        case 2:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            break;
        case 3:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            break;
        case 1:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 11:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 0:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 5:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
            break;
        case 8:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
            break;
        default:
            break;
        }
        GLI_vSetTextureTransform(0, DAT_007eafac);
        if (DAT_007eb020[0].p_stTexture != (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam);
            DAT_007eb020[0].p_stTexture = (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam;
        }
    }
    else
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        if (DAT_007eb020[0].p_stTexture != NULL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
            DAT_007eb020[0].p_stTexture = NULL;
        }
    }
}

void FUN_00480bd0(struct GEO_tdstElementIndexedTriangles_ *p_stElement, long *d_lUnknown)
{
    if (p_stElement->hVisualMaterial->ulNbTextureStages < 2
        && (d_lUnknown == NULL || d_lUnknown[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] == 0)
        && p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
        && p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 8
        && p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture
        && !(p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x100))
        p_stElement->ulUnknown48 = 6;
    else
        p_stElement->ulUnknown48 = 0;
}

void FUN_00480c20(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    if (p_stElement->hVisualMaterial->ulNbTextureStages < 2)
    {
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 8
            && p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture
            && !(p_stElement->hVisualMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x100))
            p_stElement->ulUnknown48 = 7;
        else
            p_stElement->ulUnknown48 = 0;
    }
}

void FUN_00480c60(void)
{
    if (DAT_007eaf60.ulAlphaTestEnable == TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
        DAT_007eaf60.ulAlphaTestEnable = FALSE;
    }
    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
    DAT_007eafac++;
    GLI_M_vSetAddress(1, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_BLENDCURRENTALPHA);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_BLENDCURRENTALPHA);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
    GLI_vUnknownSetTexture(1);
}

void FUN_00481450(void)
{
    if (DAT_007eaf60.ulAlphaTestEnable == TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
        DAT_007eaf60.ulAlphaTestEnable = FALSE;
    }
    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
    DAT_007eafac++;
    GLI_M_vSetAddress(1, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_ADD);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
    GLI_vUnknownSetTexture(1);
}

void FUN_00481c40(void)
{
    if (DAT_007eaf60.ulAlphaTestEnable == TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
        DAT_007eaf60.ulAlphaTestEnable = FALSE;
    }
    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
    DAT_007eafac++;
    GLI_M_vSetAddress(1, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
    GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
    GLI_vUnknownSetTexture(1);
}

void FUN_00482420(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6DC])->p_xSpecialValue;

    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, DAT_007eafac->ulTextureProperties);
    if ((GLI_BIG_GLOBALS->p_stObj->ulUnknown58 & 0x40) != 0)
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_vUnknownSetTexture(0);
    }
    else
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_vUnknownSetTexture(0);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_TEXTURE);
        if (DAT_007eb020[1].p_stTexture != (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stUnknown_5A58C->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stUnknown_5A58C->p_stSpecParam);
            DAT_007eb020[1].p_stTexture = (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stUnknown_5A58C->p_stSpecParam;
        }
        if (DAT_007eb020[1].xTexCoordIndex != (float)p_stBuffers->ulUnknown04)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_TEXCOORDINDEX, p_stBuffers->ulUnknown04);
            DAT_007eb020[1].xTexCoordIndex = (float)p_stBuffers->ulUnknown04;
        }
    }
    DAT_005bf9d0.m[0][0] = 1.0f;
    DAT_005bf9d0.m[1][1] = 1.0f;
    DAT_005bf9d0.m[2][0] = 0.0f;
    DAT_005bf9d0.m[2][1] = 0.0f;
    DAT_005bf9d0.m[0][1] = 0.0f;
    DAT_005bf9d0.m[1][0] = 0.0f;
    if (!DAT_005f5e30)
    {
        if (DAT_007eb020[1].xTextureTransformFlags != 0.0f)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
            DAT_007eb020[1].xTextureTransformFlags = 0.0f;
        }
        DAT_005f5e30 = TRUE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE1, &DAT_005bf9d0);
    GLI_M_vSetTextureStageState(DAT_007eb020[1].ulAddressU, 1, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
    GLI_M_vSetTextureStageState(DAT_007eb020[1].ulAddressV, 1, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
}

void FUN_00482d60(void)
{
    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
    GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    GLI_M_vSetAddress(0, DAT_007eafac->ulTextureProperties);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    GLI_vUnknownSetTexture(0);
}

void FUN_004831a0(unsigned long ulFunction)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    DAT_007eafac = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    if (DAT_007eafac->pst_Texture && DAT_007eafac->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(DAT_007eafac->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if (p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && !p_stGlobals->p_stObj->ucUnknown0C && p_stGlobals->p_stObj->d_dfVertexTransparency[DAT_007eafac->ulSetMaterialFunction]
        && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles)
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(DAT_007eafac->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    FUN_00494fb0();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            FUN_0047d090(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
        }
    }
    else
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_M_vSetCullMode(D3DCULL_CW);
            }
            else
            {
                GLI_M_vSetCullMode(D3DCULL_CCW);
            }
        }
        else
        {
            GLI_M_vSetCullMode(D3DCULL_NONE);
        }
    }
    switch (ulFunction)
    {
    case 3:
        FUN_00480c60();
        break;
    case 4:
        FUN_00481450();
        break;
    case 5:
        FUN_00481c40();
        break;
    case 6:
        FUN_00482420();
        break;
    case 7:
        FUN_00482d60();
        break;
    default:
        __asm int 3
        break;
    }
}

void FUN_004834a0(unsigned long ulFunction)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstMaterial_ *hMaterial;
    struct GLI_tdstTexture_ *hTexture;
    unsigned long ulColor;
    float xAlpha;
    float xTmp;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    FUN_004831a0(ulFunction);
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha >= 0.98f)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulColor = GLI_M_ulColor(*(long *)&xTmp, p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = p_stGlobals->xGlobalAlpha * 0.5f;
    }
    hMaterial = p_stGlobals->hCurrentMaterial;
    if (hMaterial->a_stMultiMaterial[0].pst_Texture && (hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
        ulColor = (ulColor & 0xFF000000) | GLI_M_ulColor(0, hMaterial->stAmbient.xR * 255.0f, hMaterial->stAmbient.xG * 255.0f, hMaterial->stAmbient.xB * 255.0f);
    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = hMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = hMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR += p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsAdd.xG += p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsAdd.xB += p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB;
    p_stGlobals->GLI_stColorsAdd.xA += p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA;
    if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotGrided)
    {
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;
    if (hTexture != (struct GLI_tdstTexture_ *)1 && hTexture != NULL && (hTexture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & GLI_C_lIsNotLightAlphaSensitive))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    p_stGlobals->GLI_stColorsAdd.xR += DAT_005f5e20;
    p_stGlobals->GLI_stColorsAdd.xG += DAT_005f5e20;
    p_stGlobals->GLI_stColorsAdd.xB += DAT_005f5e20;
    p_stGlobals->GLI_stColorsMul.xR += DAT_005f5e20;
    p_stGlobals->GLI_stColorsMul.xG += DAT_005f5e20;
    p_stGlobals->GLI_stColorsMul.xB += DAT_005f5e20;
}

long FUN_00483760(long *p_lStage, struct GLI_tdstElementBuffers_ *p_stBuffers, unsigned long ulFunction)
{
    long bTransparency;
    long bEqual;

    while (DAT_007eafac->c_Flags & 0x40)
    {
        bEqual = DAT_007eafac->c_Operator == 8 && !DAT_005f5e3a;
        if (bEqual)
        {
            GLI_M_vSetRenderState(DAT_007eaf60.ulZFunc, D3DRS_ZFUNC, D3DCMP_EQUAL);
            DAT_005f5e3a = TRUE;
        }
        DAT_007eafac++;
        if (DAT_007eafac->c_Operator != 255)
        {
            if ((DAT_007eafac->ulTextureProperties & 3) == 0)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((DAT_007eafac->ulTextureProperties & 3) == 1)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
            }
            else if ((DAT_007eafac->ulTextureProperties & 3) == 2)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
            else if ((DAT_007eafac->ulTextureProperties & 3) == 3)
            {
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
                GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
            }
        }
        if (GLI_BIG_GLOBALS->xFogIsOn)
        {
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, TRUE);
        }
        switch (DAT_007eafac->c_Operator)
        {
        case 9:
        case 255:
            (*p_lStage)++;
            continue;
        case 2:
            if (DAT_007eafac->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            if (GLI_BIG_GLOBALS->p_stObj != NULL && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency != 0 && !GLI_BIG_GLOBALS->p_stObj->ucUnknown0C
                && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[DAT_007eafac->ulSetMaterialFunction] != NULL)
                bTransparency = 1;
            else
                bTransparency = 0;
            if (bTransparency)
            {
                if (ulFunction)
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
                else
                {
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                }
            }
            break;
        case 3:
            if (DAT_007eafac->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            }
            GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
            break;
        case 1:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 11:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            break;
        case 0:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 5:
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
            break;
        case 8:
            if (DAT_007eafac->c_ColorOperator == 2)
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, TRUE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, FALSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
                GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ZERO);
            }
            break;
        case 10:
            if ((GLI_BIG_GLOBALS->lUnknown_5A6E0 & 2) == 2 && (GLI_BIG_GLOBALS->lUnknown_5A6E4 & 2) == 2)
                FUN_00492090();
            break;
        default:
            break;
        }
        GLI_vSetTextureTransform(0, DAT_007eafac);
        if (DAT_007eb020[0].p_stTexture != (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam);
            DAT_007eb020[0].p_stTexture = (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam;
        }
        return TRUE;
    }
    if (GLI_BIG_GLOBALS->pvUnknown_5A588 && !GLI_BIG_GLOBALS->pvUnknown_5A590 && DAT_007eafac->pst_Texture && GLI_BIG_GLOBALS->p_stUnknown_5A58C
        && p_stBuffers->ulUnknown04 != -1 && ulFunction != 6)
    {
        if (DAT_007eafac->c_Operator == 8 && !DAT_005f5e3a)
        {
            if (FUN_00497aa0())
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulZFunc, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
                DAT_005f5e3a = FALSE;
            }
            else
            {
                GLI_M_vSetRenderState(DAT_007eaf60.ulZFunc, D3DRS_ZFUNC, D3DCMP_EQUAL);
                DAT_005f5e3a = TRUE;
            }
        }
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaTestEnable, D3DRS_ALPHATESTENABLE, FALSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
        GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
        if (DAT_007eb020[0].p_stTexture != (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stUnknown_5A58C->p_stSpecParam)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stUnknown_5A58C->p_stSpecParam);
            DAT_007eb020[0].p_stTexture = (IDirect3DTexture8 *)GLI_BIG_GLOBALS->p_stUnknown_5A58C->p_stSpecParam;
        }
        if (DAT_007eb020[0].xTexCoordIndex != (float)p_stBuffers->ulUnknown04)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXCOORDINDEX, p_stBuffers->ulUnknown04);
            DAT_007eb020[0].xTexCoordIndex = (float)p_stBuffers->ulUnknown04;
        }
        DAT_005bf9d0.m[0][0] = 1.0f;
        DAT_005bf9d0.m[1][1] = 1.0f;
        DAT_005bf9d0.m[2][0] = 0.0f;
        DAT_005bf9d0.m[2][1] = 0.0f;
        DAT_005bf9d0.m[0][1] = 0.0f;
        DAT_005bf9d0.m[1][0] = 0.0f;
        if (!DAT_005f5e30)
        {
            if (DAT_007eb020[0].xTextureTransformFlags != 0.0f)
            {
                GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                DAT_007eb020[0].xTextureTransformFlags = 0.0f;
            }
            DAT_005f5e30 = TRUE;
        }
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_TEXTURE0, &DAT_005bf9d0);
        GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
        GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        GLI_BIG_GLOBALS->pvUnknown_5A590 = (void *)1;
        return TRUE;
    }
    if (!FUN_00492730() || GLI_BIG_GLOBALS->pvUnknown_5A590 || ulFunction == 7)
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        if (DAT_005f5e3a)
        {
            GLI_M_vSetRenderState(DAT_007eaf60.ulZFunc, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
            DAT_005f5e3a = FALSE;
        }
    }
    return FALSE;
}
