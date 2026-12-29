#include "GLI.h"
#include "HMU.h"
#include "GAM.h"
#include "SPO.h"
#include "GLD.h"
#include <string.h>
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include <stdlib.h>
#include "AI.h"

#include "MTH.h"
#include "GEO.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_HatchLines.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_ShadowVol.h"
#include "GLI/Specif/PC_Stencil.h"
#include "GLI/Specif/PC_WaterEffect.h"

#define GLI_M_vDrawElement(_p_stBuffers, _lStage, _eType, _lFirstIndex, _lNbPrimitives) \
    if ((_p_stBuffers)->a5_p_stUVBuffer[_lStage]) \
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, GLI_g_ulVertexShader); \
    else \
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, (_p_stBuffers)->ulFVF); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, (_p_stBuffers)->p_stVertexBuffer, (_p_stBuffers)->ulVertexSize); \
    if ((_p_stBuffers)->a5_p_stUVBuffer[_lStage]) \
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, (_p_stBuffers)->a5_p_stUVBuffer[_lStage], 4); \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, (_p_stBuffers)->p_stIndexBuffer, (_p_stBuffers)->ulFirstVertex); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, (_eType), 0, (_p_stBuffers)->ulNbPoints, (_lFirstIndex), (_lNbPrimitives))
#define GLI_M_vLockElement(_p_stBuffers, _p_ulVertex, _ucSize) \
{ \
    unsigned long ulFVF = (_p_stBuffers)->ulFVF; \
    if (FAILED((_p_stBuffers)->p_stVertexBuffer->lpVtbl->Lock((_p_stBuffers)->p_stVertexBuffer, 0, 0, (BYTE **)&(_p_ulVertex), 0))) \
        return; \
    if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x100) \
        (_ucSize) = 9; \
    else if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x200) \
        (_ucSize) = 11; \
    else if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x300) \
        (_ucSize) = 13; \
    else if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == 0x400) \
        (_ucSize) = 15; \
    if (!(ulFVF & D3DFVF_NORMAL)) \
        (_ucSize) -= 3; \
}
void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO);
void FUN_004974f0(void *p_stViewport, struct MTH3D_tdstVector_ *p_stPosition, struct GEO_tdstElementIndexedTriangles_ *p_stElement, struct GLI_tdstMaterial_ *p_stMaterial);
void FUN_004979e0(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
void FUN_00497a10(D3DMATRIX *p_stMatrix);
BOOL FUN_00497a40(void);
void FUN_00497a70(void);
void FUN_004995f0(struct GEO_tdstElementIndexedTriangles_ *p_stElement, D3DMATRIX *p_stMatrix);

extern unsigned int      SCT_g_DrawingMirrored;
extern long              DAT_005bf684;
extern long              DAT_005e6c28;

unsigned char            DAT_0063be3c;
IDirect3DVertexBuffer8  *DAT_0063be40;
IDirect3DIndexBuffer8   *DAT_0063be44;

void GLI_vEndWorldSprites(void);
int GLI_vDrawWorldSpriteOpt(struct MTH3D_tdstVector_* pPosition, struct GLI_tdstMaterial_* pMaterial, float SizeX, float SizeY, struct GLD_tdstViewportAttributes_* p_stVpt, char bUnknown);
long FUN_004863a0(struct GLI_tdstMaterial_ *p_stMaterial);
void GEO_vGetVisualMaterialOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, struct GLI_tdstMaterial_ **p_hMaterial);
void FUN_0048c770(void);
void FUN_00496290(struct GLI_tdstLight_ **d_p_stLights, struct GEO_tdstGeometricObject_ *p_stObj, long lNbLights, long lUnknown);

long FUN_004928a0(struct GLI_tdstCamera_ *p_stCam);
void FUN_00492980(ACP_tdxIndex xElement);
void FUN_00494ad0(void *p_vElement, long lType, struct GLI_tdstDrawList_ *p_stList, long lUnknown);
void FUN_00494d40(void *p_vElement, long lType, long lUnknown);
void FUN_00494d70(D3DMATRIX *p_stMatrix);
void FUN_00495850(void);
void FUN_00495890(void);

D3DMATRIX DAT_005c0338 =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};
struct MTH3D_tdstVector_ DAT_007e5c00[50];
long DAT_007e5e60[50];
long DAT_007e5f40[50];
struct GEO_tdstColor_ DAT_007e6020[50];
struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;
struct GLI_tdstMultiMaterial_ *DAT_007eafac;
struct ISI_tdstColor_ *DAT_007eb184;
struct IPO_tdstInstanciatedPhysicalObject_ *DAT_00841670;

void FUN_004925d0(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct _tdstCheapCharacterList *p_stList;
    struct _tdstCheapCharacter     *p_stCharacter;
    unsigned long                   i, j;
    float                           fSizeX, fSizeY, fMin;

    if (SCT_g_DrawingMirrored)
        return;
    for (i = 0; i < g_lNbListOfCheapCharacterList; i++)
    {
        p_stList = &g_aListOfCheapCharacterList[i];
        if (p_stList->hAuraVisualMaterial && p_stList->bAurasNeedToBeDrawn)
        {
            p_stList->bAurasNeedToBeDrawn = 0;
            for (j = 0; j < p_stList->NumberOfCheapCharacter; j++)
            {
                p_stCharacter = &p_stList->List[j];
                if (p_stCharacter->cActivity)
                {
                    fMin = -p_stList->fAuraSizeBlinkRange;
                    fSizeX = p_stList->p_fAuraSizes[0] + (fMin + rand() * (p_stList->fAuraSizeBlinkRange - fMin) * (1.0f / RAND_MAX));
                    fMin = -p_stList->fAuraSizeBlinkRange;
                    fSizeY = p_stList->p_fAuraSizes[1] + (fMin + rand() * (p_stList->fAuraSizeBlinkRange - fMin) * (1.0f / RAND_MAX));
                    fMin = -p_stList->fAuraTransparencyBlinkRange;
                    GLI_vSetGlobalAlpha((p_stList->fAuraTransparencyMidLevel + (fMin + rand() * (p_stList->fAuraTransparencyBlinkRange - fMin) * (1.0f / RAND_MAX))) * 255.0f);
                    GLI_vDrawWorldSpriteOpt(&p_stCharacter->stPosition, p_stList->hAuraVisualMaterial, fSizeX, fSizeY, p_stVpt, 1);
                }
            }
        }
    }
}

void FUN_00492720(unsigned char bValue)
{
    DAT_0063be3c = bValue;
}

unsigned char FUN_00492730(void)
{
    return DAT_0063be3c;
}

long FUN_00492740(struct GLI_tdstCamera_ *p_stCam)
{
    D3DMATRIX stView;
    struct MAT_tdstTransformation_ *p_stMatrix = &p_stCam->stMatrix;

    GLI_vEndWorldSprites();
    stView.m[0][0] = -p_stMatrix->stTransformMatrix.stCol_0.xX;
    stView.m[1][0] = -p_stMatrix->stTransformMatrix.stCol_1.xX;
    stView.m[2][0] = -p_stMatrix->stTransformMatrix.stCol_2.xX;
    stView.m[0][1] = p_stMatrix->stTransformMatrix.stCol_0.xY;
    stView.m[1][1] = p_stMatrix->stTransformMatrix.stCol_1.xY;
    stView.m[2][1] = p_stMatrix->stTransformMatrix.stCol_2.xY;
    stView.m[0][2] = p_stMatrix->stTransformMatrix.stCol_0.xZ;
    stView.m[1][2] = p_stMatrix->stTransformMatrix.stCol_1.xZ;
    stView.m[2][2] = p_stMatrix->stTransformMatrix.stCol_2.xZ;
    if (!p_stCam->bCameraIsMirrored)
    {
        stView.m[3][0] = -p_stMatrix->stTransformMatrix.stCol_3.xX;
        GLI_M_vSetCullMode(D3DCULL_CW);
    }
    else
    {
        stView.m[3][0] = p_stMatrix->stTransformMatrix.stCol_3.xX;
        stView.m[0][0] = p_stMatrix->stTransformMatrix.stCol_0.xX;
        stView.m[1][0] = p_stMatrix->stTransformMatrix.stCol_1.xX;
        stView.m[2][0] = p_stMatrix->stTransformMatrix.stCol_2.xX;
        GLI_M_vSetCullMode(D3DCULL_CCW);
    }
    stView.m[3][1] = p_stMatrix->stTransformMatrix.stCol_3.xY;
    stView.m[3][2] = p_stMatrix->stTransformMatrix.stCol_3.xZ;
    stView.m[0][3] = stView.m[1][3] = stView.m[2][3] = 0.0f;
    stView.m[3][3] = 1.0f;
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, p_stMatrix);
    if (SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_VIEW, &stView)))
        return FUN_004928a0(p_stCam);
    return FALSE;
}

long FUN_004928a0(struct GLI_tdstCamera_ *p_stCam)
{
    D3DMATRIX stProjection;
    float xOffset;

    memset(&stProjection, 0, sizeof(stProjection));
    stProjection.m[0][0] = p_stCam->xXProjectionRatio;
    stProjection.m[1][1] = p_stCam->xYProjectionRatio;
    stProjection.m[2][2] = MTH_M_xDiv(p_stCam->xFar, MTH_M_xSub(p_stCam->xFar, p_stCam->xNear));
    stProjection.m[2][3] = 1.0f;
    xOffset = p_stCam->xNear;
    xOffset *= stProjection.m[2][2];
    xOffset = MTH_M_xNegOpt(xOffset);
    stProjection.m[3][2] = xOffset;
    return SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_PROJECTION, &stProjection));
}

void GLI_xSetRLIForNextObjectToDraw(struct ISI_tdstColor_ *p_ListOfRLI, struct GEO_tdstGeometricObject_ *p_stObj)
{
    DAT_007eb184 = p_ListOfRLI;
}

void FUN_00492940(void *p_vValue)
{
    GLI_BIG_GLOBALS->pvUnknown_5A588 = p_vValue;
}

void FUN_00492960(ACP_tdxIndex xElement, void *p_vNotUsed, void *p_vValue)
{
    DAT_007e6440 = p_vValue;
    FUN_00492980(xElement);
}

static __inline unsigned char GLI_fn_bIsScaledMatrix(struct MAT_tdstTransformation_ *p_stMatrix)
{
    return p_stMatrix->eType == MAT_eTransform_Scale || p_stMatrix->eType == MAT_eTransform_Zoom || p_stMatrix->eType == MAT_eTransform_RotationScale || p_stMatrix->eType == MAT_eTransform_RotationZoom || p_stMatrix->eType == MAT_eTransform_ComplexRotationScale;
}

void FUN_00492980(ACP_tdxIndex xElement)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;

    GEO_vGetVisualMaterialOfIndexedTriangles(p_stGlobals->p_stObj, xElement, &p_stGlobals->hCurrentMaterial);
    if (p_stGlobals->hCurrentMaterial->uwFlags & 0x20)
        return;
    p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    if ((~p_stGlobals->lDrawModeMask & 0x1000000) && !p_stElement->bVisibleInPortal)
        return;
    if (g_cDrawAModifier)
    {
        FUN_0048b170(p_stElement, 0);
        return;
    }
    DAT_007eafac = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    if (FUN_004863a0(GLI_BIG_GLOBALS->hCurrentMaterial))
    {
        FUN_0047cd10();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            FUN_00494d40(p_stElement, 1, 0);
        else
            FUN_0048e1f0(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
        return;
    }
    p_stGlobals->wUnknown_5A6DC = xElement;
    if (((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48)
        FUN_004834a0(((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48);
    else
        FUN_0047cdc0();
    if (FUN_00492730())
    {
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    if (p_stGlobals->p_stObj->ulUnknown58 & 0x20)
    {
        if (DAT_005bf684 && DAT_005e6c28 == 32 && (p_stGlobals->lUnknown_5A6E0 & 1) == 1 && (p_stGlobals->lUnknown_5A6E4 & 1) == 1)
            FUN_00494ad0(p_stElement, 1, (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A670, 0);
    }
    else if (p_stGlobals->p_stObj->ulUnknown58 & 8)
    {
        if (DAT_005e6c28 == 32 && (p_stGlobals->lUnknown_5A6E0 & 4) == 4 && (p_stGlobals->lUnknown_5A6E4 & 4) == 4)
        {
            FUN_00494ad0(p_stElement, 1, (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A66C, 0);
            FUN_00494ad0(p_stElement, 1, (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A670, 0);
        }
    }
    else if (p_stGlobals->lClippingModeMask & 0x8000)
        FUN_00494d40(p_stElement, 1, FUN_00492730());
    else
    {
        FUN_004943a0(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
        if ((p_stGlobals->p_stObj->ulUnknown58 & 0x10) && DAT_005bf684 && DAT_005e6c28 == 32 && (p_stGlobals->lUnknown_5A6E0 & 1) == 1 && (p_stGlobals->lUnknown_5A6E4 & 1) == 1)
            FUN_00494ad0(p_stElement, 1, (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A66C, 0);
    }
}

static __inline void GLI_vDrawSprites(ACP_tdxIndex xElement)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstDrawSpriteList_ *p_stList;
    struct GEO_tdstIndexedSprite_ *p_stSprite, *p_stEnd;
    D3DMATRIX stMatrix;
    struct MAT_tdstTransformation_ *p_stCamMatrix;
    unsigned char bFirst = 1;
    unsigned char bFirstInList = 1;
    long lSavedMask;
    float xScale;

    p_stList = (struct GLI_tdstDrawSpriteList_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    lSavedMask = p_stGlobals->lDrawModeMask;
    p_stGlobals->lDrawModeMask &= ~0x400;
    p_stSprite = p_stList->d_stSprite;
    p_stEnd = p_stSprite + p_stList->xNbSprites;
    for (; p_stSprite != p_stEnd; p_stSprite++)
    {
        p_stGlobals->hCurrentMaterial = *p_stSprite->hSprite->d_hVisualMaterial;
        FUN_0047cdc0();
        if (p_stGlobals->lClippingModeMask & 0x8000)
        {
            if (bFirstInList)
            {
                FUN_00494d70((D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix);
                p_stList->p_stObj = p_stGlobals->p_stObj;
                FUN_00494d40(p_stList, 3, 0);
                bFirstInList = 0;
            }
        }
        else
        {
            if (bFirst)
            {
                p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                *(D3DMATRIX *)p_stGlobals->a4_a4_fUnknown_5A674 = *(D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix;
                if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                {
                    xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                    stMatrix.m[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.m[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.m[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.m[1][0] = stMatrix.m[1][1] = stMatrix.m[1][2] = 0.0f;
                    stMatrix.m[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.m[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.m[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                }
                else
                {
                    stMatrix.m[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.m[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.m[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                    stMatrix.m[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.m[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.m[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                    stMatrix.m[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.m[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                    stMatrix.m[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                }
                stMatrix.m[0][3] = stMatrix.m[1][3] = stMatrix.m[2][3] = 0.0f;
                stMatrix.m[3][3] = 1.0f;
                bFirst = 0;
            }
            FUN_00472740(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, p_stSprite, &stMatrix);
        }
    }
    p_stGlobals->lDrawModeMask = lSavedMask;
}

void FUN_00492cc0(void *p_vNotUsed, void *p_vValue)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GEO_tdstGeometricObject_ *p_stSavedObj = p_stGlobals->p_stObj;
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < p_stGlobals->p_stObj->xNbElements; xElement++)
    {
        switch (p_stGlobals->p_stObj->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00492960(xElement, p_vNotUsed, p_vValue);
            break;
        case 3:
            GLI_vDrawSprites(xElement);
            p_stGlobals->p_stObj = p_stSavedObj;
            break;
        }
    }
}

void FUN_00492f20(struct GLI_tdstLight_ **d_p_stLights, long lNbLights)
{
    long i;

    for (i = 0; i < lNbLights; i++, d_p_stLights++)
    {
        DAT_007e5f40[i] = (*d_p_stLights)->lTypeOfLight;
        DAT_007e5e60[i] = (*d_p_stLights)->bIsPainting;
        DAT_007e6020[i].xR = (*d_p_stLights)->stColor.xR;
        DAT_007e6020[i].xG = (*d_p_stLights)->stColor.xG;
        DAT_007e6020[i].xB = (*d_p_stLights)->stColor.xB;
        DAT_007e6020[i].xA = (*d_p_stLights)->stColor.xA;
        DAT_007e5c00[i].xX = (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xX;
        DAT_007e5c00[i].xY = (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xY;
        DAT_007e5c00[i].xZ = (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xZ;
    }
}

void FUN_00492fc0(struct GLI_tdstLight_ **d_p_stLights, long lNbLights)
{
    long i;

    for (i = 0; i < lNbLights; i++, d_p_stLights++)
    {
        (*d_p_stLights)->lTypeOfLight = DAT_007e5f40[i];
        (*d_p_stLights)->bIsPainting = DAT_007e5e60[i];
        (*d_p_stLights)->stColor.xR = DAT_007e6020[i].xR;
        (*d_p_stLights)->stColor.xG = DAT_007e6020[i].xG;
        (*d_p_stLights)->stColor.xB = DAT_007e6020[i].xB;
        (*d_p_stLights)->stColor.xA = DAT_007e6020[i].xA;
        (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xX = DAT_007e5c00[i].xX;
        (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xY = DAT_007e5c00[i].xY;
        (*d_p_stLights)->stMatrix.stTransformMatrix.stCol_2.xZ = DAT_007e5c00[i].xZ;
    }
}

void GLI_xSendObjectToViewportWithLights(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, int lDrawModeMask)
{
    struct MAT_tdstTransformation_ stSavedMatrix = { 0 };
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecific;

    if (p_stObj->xNbPoints > GLI_C_lMaxVertexPerObject)
        return;
    p_stSpecific = (struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD;
    GLI_BIG_GLOBALS->p_stVpt = p_stVpt;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    GLI_BIG_GLOBALS->lClippingModeMask = 0;
    GLI_BIG_GLOBALS->p_stObj = p_stObj;
    GLI_BIG_GLOBALS->gs_st_CurrentMatrix = g_p_stCurrentMatrix;
    GLI_BIG_GLOBALS->gs_st_CameraMatrix = &p_stSpecific->p_stCam->stMatrix;
    GLI_BIG_GLOBALS->p_stCurrentCamera = p_stSpecific->p_stCam;
    if (GEO_bIsLookAt(p_stObj))
    {
        stSavedMatrix = *g_p_stCurrentMatrix;
        GEO_vTurnLookAt(p_stObj, p_stVpt, NULL, g_p_stCurrentMatrix);
    }
    FUN_00494d70((D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix);
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix)))
        return;
    FUN_0047d320();
    FUN_00492f20(gs_aDEF_p_CurrentListOfLight, gs_CurrentNumberOfLightInViewport);
    FUN_00496290(gs_aDEF_p_CurrentListOfLight, GLI_BIG_GLOBALS->p_stObj, gs_CurrentNumberOfLightInViewport, 0);
    if (GLI_g_bDynShadowIsOn)
        FUN_00496c10();
    if ((g_cSinusEffectState == 1 && !(GLI_BIG_GLOBALS->lDrawModeMask & 0x80000000)) || (g_cSinusEffectState == 2 && (GLI_BIG_GLOBALS->lDrawModeMask & 0x80000000)) || g_cSinusEffectState == 3)
        FUN_00489b50(p_stObj);
    FUN_00492cc0(0, p_stVpt);
    FUN_0049ac90();
    if (GLI_g_bDynShadowIsOn && (lDrawModeMask & GLI_C_lIsNotVisibleInSymetricWorld))
    {
        FUN_00496c90();
        FUN_0048c770();
    }
    if (GEO_bIsLookAt(p_stObj))
        *g_p_stCurrentMatrix = stSavedMatrix;
    FUN_00492fc0(gs_aDEF_p_CurrentListOfLight, gs_CurrentNumberOfLightInViewport);
}

void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned int ulSuperObjectFlag)
{
    GLI_xSendObjectToViewportWithLights(p_stVpt, p_stObj, lDrawModeMask);
}

#define GLI_M_vSetSkin() \
    if (p_stElement->hSkinMaterial) \
    { \
        GLI_vSetCurrentAnimatedTextureNumber((struct GLI_tdstMaterial_ *)p_stElement->hSkinMaterial, p_stElement->xSkinIndex); \
        GLI_vLockAnimatedTexture((struct GLI_tdstMaterial_ *)p_stElement->hSkinMaterial); \
    }
#define GLI_M_vSetTexture() \
    if (DAT_007eb020[0].p_stTexture != (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam); \
        DAT_007eb020[0].p_stTexture = (IDirect3DTexture8 *)DAT_007eafac->pst_Texture->p_stSpecParam; \
    }
#define GLI_M_vSetWorldMatrix() \
    if (p_stMatrix != p_stElement->p_stMatrix && p_stElement->p_stMatrix != NULL) \
    { \
        p_stMatrix = p_stElement->p_stMatrix; \
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, p_stMatrix); \
    }
#define GLI_M_vSetTransformFlags(_lStage) \
    if (DAT_007eb020[_lStage].xTextureTransformFlags != (float)D3DTTFF_COUNT2) \
    { \
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, (_lStage), D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2); \
        DAT_007eb020[_lStage].xTextureTransformFlags = (float)D3DTTFF_COUNT2; \
    }
static __inline void GLI_vSetTextureMapping(unsigned long ulStage, struct GLI_tdstMultiMaterial_ *p_stMaterial)
{
    unsigned long eTransform;

    if (p_stMaterial->c_UVSource < 4)
    {
        if (DAT_007eb020[ulStage].xTexCoordIndex != (float)p_stMaterial->c_UVSource)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, ulStage, D3DTSS_TEXCOORDINDEX, p_stMaterial->c_UVSource);
            DAT_007eb020[ulStage].xTexCoordIndex = (float)p_stMaterial->c_UVSource;
        }
    }
    else if (p_stMaterial->c_UVSource == 4)
    {
        if (DAT_007eb020[ulStage].xTexCoordIndex != (float)D3DTSS_TCI_CAMERASPACENORMAL)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, ulStage, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL);
            DAT_007eb020[ulStage].xTexCoordIndex = (float)D3DTSS_TCI_CAMERASPACENORMAL;
        }
    }
    switch (ulStage)
    {
    case 0:
        eTransform = D3DTS_TEXTURE0;
        break;
    case 1:
        eTransform = D3DTS_TEXTURE1;
        break;
    case 2:
        eTransform = D3DTS_TEXTURE2;
        break;
    case 3:
        eTransform = D3DTS_TEXTURE3;
        break;
    default:
        eTransform = D3DTS_TEXTURE0;
        break;
    }
    if (p_stMaterial->c_UVSource == 4)
    {
        DAT_005bf9d0.m[0][0] = 0.5f;
        DAT_005bf9d0.m[1][0] = 0.0f;
        DAT_005bf9d0.m[0][1] = 0.0f;
        DAT_005bf9d0.m[1][1] = 0.5f;
        DAT_005bf9d0.m[2][0] = 0.0f;
        DAT_005bf9d0.m[2][1] = 0.0f;
        DAT_005bf9d0.m[3][0] = 0.5f;
        DAT_005bf9d0.m[3][1] = 0.5f;
        GLI_M_vSetTransformFlags(ulStage);
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, eTransform, &DAT_005bf9d0)))
            return;
    }
    else
    {
        DAT_005bf9d0.m[0][0] = p_stMaterial->a2_fDynamicRot[0] * p_stMaterial->fScaleU;
        DAT_005bf9d0.m[1][0] = p_stMaterial->a2_fDynamicRot[1] * p_stMaterial->fScaleU;
        DAT_005bf9d0.m[0][1] = -(p_stMaterial->a2_fDynamicRot[1] * p_stMaterial->fScaleV);
        DAT_005bf9d0.m[1][1] = p_stMaterial->a2_fDynamicRot[0] * p_stMaterial->fScaleV;
        DAT_005bf9d0.m[2][0] = p_stMaterial->a2_fDynamicTrans[0];
        DAT_005bf9d0.m[2][1] = p_stMaterial->a2_fDynamicTrans[1];
        GLI_M_vSetTransformFlags(ulStage);
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, eTransform, &DAT_005bf9d0);
    }
}

void GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstDrawList_ *p_stList;
    struct GLI_tdstDrawElement_ *p_stElement;
    D3DMATRIX *p_stMatrix;
    BOOL bHeat = FALSE;
    unsigned long i;

    p_stList = (struct GLI_tdstDrawList_ *)p_stGlobals->pvUnknown_5A66C;
    p_stElement = p_stList->p_stFirstSorted;
    p_stMatrix = (D3DMATRIX *)1;
    if (p_stList->p_stFirstSorted != NULL)
    {
        p_stList->stStates.p_stCurrent = (struct GLI_tdstDrawState_ *)1;
        GLI_M_vSetRenderState(DAT_007eaf60.ulColorWriteEnable, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_ALPHA);
        do
        {
            struct GEO_tdstElementIndexedTriangles_ *p_stTriangles;
            struct GLI_tdstElementBuffers_ *p_stBuffers;
            struct GLI_tdstMaterial_ *hMaterial;

            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            p_stList->stStates.lFlags = 0;
            p_stList->stStates.p_stCurrent = p_stElement->p_stState;
            GLI_DRAW_LIST->stStates.p_stCurrent = p_stElement->p_stState;
            p_stGlobals->p_stObj = p_stElement->p_stObj;
            DAT_00841670 = p_stElement->hIPO;
            DAT_007eb184 = p_stElement->p_stRLI;
            GLI_M_vSetSkin();
            GLI_vFogOff();
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            p_stGlobals->p_stActiveFog = NULL;
            GLI_M_vSetWorldMatrix();
            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            p_stTriangles = (struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement;

            p_stBuffers = (struct GLI_tdstElementBuffers_ *)((struct GEO_tdstElementIndexedTriangles_ *)p_stElement)->p_xSpecialValue;
            hMaterial = p_stTriangles->hVisualMaterial;
            FUN_0047d3a0();
            for (i = 0; i < 4; i++)
            {
                DAT_007eafac = hMaterial->a_stMultiMaterial;
                if (DAT_007eafac[i].c_Operator == 9)
                {
                    long lStage = 0;

                    GLI_vSetTextureMapping(i, DAT_007eafac);
                    GLI_M_vSetTexture();
                    if (i != 0)
                    {
                        DAT_007eafac[i].c_Operator = 2;
                        DAT_007eafac->c_ColorOperator = 0;
                        FUN_00483760(&lStage, p_stBuffers, hMaterial->ulMultiTextureType);
                        DAT_007eafac->c_ColorOperator = 2;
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
                    GLI_M_vSetAddress(i, DAT_007eafac->ulTextureProperties);
                    p_stTriangles->lUnknown4C = i;
                    FUN_004943a0(p_stTriangles);
                    p_stTriangles->lUnknown4C = -1;
                    hMaterial->a_stMultiMaterial[i].c_Operator = 9;
                    if (p_stElement->p_stObj->ulUnknown58 & 8)
                        bHeat = TRUE;
                    break;
                }
            }
            p_stElement = p_stElement->p_stNext;
        } while (p_stElement != NULL);
        GLI_M_vSetRenderState(DAT_007eaf60.ulColorWriteEnable, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
    }

    p_stList = (struct GLI_tdstDrawList_ *)p_stGlobals->pvUnknown_5A668;
    if (p_stList != NULL)
    {
        p_stElement = p_stList->p_stFirstSorted;
        p_stMatrix = (D3DMATRIX *)1;
        p_stList->stStates.p_stCurrent = (struct GLI_tdstDrawState_ *)1;
        while (p_stElement != NULL)
        {
            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            FUN_0047e9b0();
            if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
            {
                p_stList->stStates.lFlags = 0;
                p_stList->stStates.p_stCurrent = p_stElement->p_stState;
            }
            p_stGlobals->p_stObj = p_stElement->p_stObj;
            if (p_stElement->lUnknown_A0)
                GLI_vApplyChangesToObjectVertices(p_stGlobals->p_stObj, FALSE);
            DAT_00841670 = p_stElement->hIPO;
            DAT_007eb184 = p_stElement->p_stRLI;
            GLI_M_vSetSkin();
            if (p_stElement->stFog.stColor.xR < -9000.0f)
            {
                GLI_vFogOff();
                p_stGlobals->p_stActiveFog = NULL;
            }
            else
            {
                GLI_vFogOn();
                p_stGlobals->p_stActiveFog = &p_stElement->stFog;
            }
            switch (p_stElement->lType)
            {
            case 0x80:
                FUN_00472640(p_stElement->p_vElement);
                break;
            case 3:
                *(D3DMATRIX *)p_stGlobals->a4_a4_fUnknown_5A674 = *p_stElement->p_stMatrix;
                FUN_00494200((struct GLI_tdstDrawSpriteList_ *)p_stElement->p_vElement);
                break;
            case 1:
                GLI_BIG_GLOBALS->hCurrentMaterial = ((struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement)->hVisualMaterial;
                GLI_BIG_GLOBALS->pvUnknown_5A588 = NULL;
                FUN_0047ea10();
                GLI_M_vSetWorldMatrix();
                GLI_BIG_GLOBALS->gs_st_CurrentMatrix = &p_stElement->stMatrix;
                if (FUN_004863a0(GLI_BIG_GLOBALS->hCurrentMaterial))
                    FUN_0048e1f0(p_stElement->p_vElement);
                else
                    FUN_004943a0((struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement);
                break;
            }
            p_stElement = p_stElement->p_stNext;
        }
    }

    p_stList = (struct GLI_tdstDrawList_ *)p_stGlobals->pvUnknown_5A670;
    p_stElement = p_stList->p_stFirstSorted;
    if (p_stList->p_stFirstSorted != NULL)
    {
        ((struct GLI_tdstDrawList_ *)p_stGlobals->pvUnknown_5A668)->stStates.p_stCurrent = NULL;
        GLI_M_vSetRenderState(DAT_007eaf60.ulColorWriteEnable, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulZEnable, D3DRS_ZENABLE, FALSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, FALSE);
        if (DAT_007eaf60.ulAlphaTestEnable == TRUE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
            DAT_007eaf60.ulAlphaTestEnable = FALSE;
        }
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_DESTALPHA);
        GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
        if (bHeat)
            FUN_0049a320();
        do
        {
            struct GEO_tdstElementIndexedTriangles_ *p_stTriangles;

            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
            {
                p_stList->stStates.lFlags = 0;
                p_stList->stStates.p_stCurrent = p_stElement->p_stState;
            }
            p_stGlobals->p_stObj = p_stElement->p_stObj;
            DAT_00841670 = p_stElement->hIPO;
            DAT_007eb184 = p_stElement->p_stRLI;
            GLI_M_vSetSkin();
            GLI_vFogOff();
            GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
            GLI_M_vSetWorldMatrix();
            p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
            p_stTriangles = (struct GEO_tdstElementIndexedTriangles_ *)p_stElement->p_vElement;
            DAT_007eafac = p_stTriangles->hVisualMaterial->a_stMultiMaterial;
            GLI_vSetTextureMapping(0, DAT_007eafac);
            if (p_stElement->p_stObj->ulUnknown58 & 8)
                FUN_0049a440();
            else
            {
                GLI_M_vSetTexture();
            }
            GLI_M_vSetAddress(0, DAT_007eafac->ulTextureProperties);
            switch (p_stElement->lType)
            {
            case 0x80:
                FUN_00472640(p_stElement->p_vElement);
                break;
            case 3:
                *(D3DMATRIX *)p_stGlobals->a4_a4_fUnknown_5A674 = *p_stElement->p_stMatrix;
                FUN_00494200((struct GLI_tdstDrawSpriteList_ *)p_stElement->p_vElement);
                break;
            case 1:
                FUN_004943a0(p_stTriangles);
                break;
            }
            p_stElement = p_stElement->p_stNext;
        } while (p_stElement != NULL);
        GLI_M_vSetRenderState(DAT_007eaf60.ulZEnable, D3DRS_ZENABLE, TRUE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulZWriteEnable, D3DRS_ZWRITEENABLE, TRUE);
    }
    FUN_00494a30();
}

void FUN_004943a0(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    struct GLI_tdstElementBuffers_ *p_stBuffers = (struct GLI_tdstElementBuffers_ *)p_stElement->p_xSpecialValue;
    long lStage;
    long bOpaque;

    if ((p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x2000) == 0x2000)
        FUN_004979e0(p_stElement);
    if (p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        return;
    lStage = p_stElement->ulUnknown48 == 3 ? 1 : 0;
    if (p_stElement->lUnknown4C != -1)
        lStage = p_stElement->lUnknown4C;
    if (GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter > p_stBuffers->ulUnknown00)
    {
        p_stBuffers->ulUnknown00 = GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter;
        if (DAT_00841670)
            GLI_vResetVertexColorsForIPO(DAT_00841670);
    }
    bOpaque = TRUE;
    do
    {
        if ((p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulTextureProperties & 0x200) == 0x200)
            FUN_00492090();
        else
        {
            if (!DAT_007e5adc && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !GLI_BIG_GLOBALS->p_stObj->ucUnknown0C)
            {
                if (p_stBuffers->ulFVF & D3DFVF_DIFFUSE)
                {
                    float **d_dfTransparency = GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency;

                    if (bOpaque == TRUE && (d_dfTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulSetMaterialFunction] == NULL || GLI_BIG_GLOBALS->pvUnknown_5A590 != NULL))
                    {
                        unsigned long *p_ulVertex;
                        unsigned char ucSize;
                        unsigned long i;

                        bOpaque = FALSE;
                        ucSize = 7;
                        GLI_M_vLockElement(p_stBuffers, p_ulVertex, ucSize);
                        i = p_stBuffers->ulNbPoints;
                        do
                        {
                            p_ulVertex[6] |= 0xFF000000;
                            p_ulVertex += ucSize;
                        } while (--i);
                        p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
                    }
                    if (GLI_BIG_GLOBALS->pvUnknown_5A590 == NULL && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulSetMaterialFunction] != NULL)
                    {
                        unsigned long *p_ulVertex;
                        unsigned char ucSize = 7;
                        unsigned long i;
                        short *p_xIndex;

                        bOpaque = TRUE;
                        p_xIndex = p_stBuffers->a_xIndex;
                        GLI_M_vLockElement(p_stBuffers, p_ulVertex, ucSize);
                        i = p_stBuffers->ulNbPoints;
                        do
                        {
                            p_ulVertex[6] = (p_ulVertex[6] & 0xFFFFFF) | ((long)(GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[lStage].ulSetMaterialFunction][*p_xIndex] * 255.0f) << 24);
                            p_xIndex += p_stElement->xNbUVStages + 1;
                            p_ulVertex += ucSize;
                        } while (--i);
                        p_stBuffers->p_stVertexBuffer->lpVtbl->Unlock(p_stBuffers->p_stVertexBuffer);
                    }
                }
            }
            if ((p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x1000) == 0x1000)
            {
                if (lStage == 0)
                    FUN_004995f0(p_stElement, (D3DMATRIX *)&GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix);
            }
            else if ((p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x4000) == 0x4000)
            {
                if (lStage == 0)
                    FUN_004974f0(DAT_007e6440, (struct MTH3D_tdstVector_ *)&GLI_BIG_GLOBALS->gs_st_CurrentMatrix->stTransformMatrix.stCol_3, p_stElement, p_stElement->hVisualMaterial);
            }
            else
            {
                FUN_00497a10((D3DMATRIX *)&g_p_stCurrentMatrix->stTransformMatrix);
                do
                {
                    if (p_stElement->xUnknown32 == 0)
                    {
                        GLI_M_vDrawElement(p_stBuffers, lStage, D3DPT_TRIANGLELIST, 0, p_stElement->xNbFaces);
                    }
                    else
                    {
                        if (p_stElement->xUnknown3C != 0)
                        {
                            GLI_M_vDrawElement(p_stBuffers, lStage, D3DPT_TRIANGLESTRIP, 0, p_stElement->xUnknown3C - 2);
                        }
                        if (p_stElement->xUnknown3E != 0)
                        {
                            GLI_M_vDrawElement(p_stBuffers, lStage, D3DPT_TRIANGLELIST, p_stElement->xUnknown3C, p_stElement->xUnknown3E);
                        }
                    }
                } while (FUN_00497a40());
            }
            if (p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 5 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6 || p_stElement->ulUnknown48 == 7)
            {
                if (p_stElement->ulUnknown48 != 3 && lStage == 0)
                    lStage = 1;
                GLI_M_vSetTextureBlendState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                GLI_M_vSetTextureBlendState(1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }
            if (p_stElement->lUnknown4C != -1)
                break;
        }
        lStage++;
    } while (FUN_00483760(&lStage, p_stBuffers, p_stElement->ulUnknown48));
    FUN_00497a70();
}

void FUN_00494a30(void)
{
    struct GLI_tdstDrawList_ *p_stList = NULL;
    unsigned long ulList;

    for (ulList = 0; ulList < GLI_C_lNbDrawLists; ulList++)
    {
        switch (ulList)
        {
        case 0:
            p_stList = (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A668;
            break;
        case 1:
            p_stList = (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A66C;
            break;
        case 2:
            p_stList = (struct GLI_tdstDrawList_ *)GLI_BIG_GLOBALS->pvUnknown_5A670;
            break;
        }
        if (p_stList == NULL)
            return;
        p_stList->stElements.lNbInBlock = 0;
        p_stList->stElements.lCurrentBlock = 0;
        p_stList->stElements.p_stCurrentBlock = &p_stList->stElements.stFirstBlock;
        p_stList->stElements.p_stCurrent = p_stList->stElements.stFirstBlock.a_stElement;
        p_stList->stMatrices.lNbInBlock = 0;
        p_stList->stMatrices.lCurrentBlock = 0;
        p_stList->stMatrices.p_stCurrentBlock = &p_stList->stMatrices.stFirstBlock;
        p_stList->stMatrices.p_stCurrent = p_stList->stMatrices.stFirstBlock.a_stMatrix - 1;
        p_stList->p_stFirstSorted = NULL;
    }
    FUN_00495890();
    FUN_00472420();
}

void FUN_00494ad0(void *p_vElement, long lType, struct GLI_tdstDrawList_ *p_stList, long lUnknown)
{
    struct GLI_tdstDrawElement_ *p_stElement, *p_stPrevious, *p_stNext;

    if (p_stList->stElements.lNbInBlock == GLI_C_lNbDrawElementsPerBlock)
    {
        if (p_stList->stElements.lCurrentBlock == p_stList->stElements.lNbBlocks)
        {
            GAM_fn_vPushAllocMode(0);
            p_stList->stElements.p_stCurrentBlock->p_stNext = (struct GLI_tdstDrawElementBlock_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawElementBlock_), 1);
            GAM_fn_vPopAllocMode();
            p_stList->stElements.p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->stElements.lNbBlocks++;
        }
        p_stList->stElements.p_stCurrentBlock = p_stList->stElements.p_stCurrentBlock->p_stNext;
        p_stList->stElements.lCurrentBlock++;
        p_stList->stElements.p_stCurrent = p_stList->stElements.p_stCurrentBlock->a_stElement;
        p_stList->stElements.lNbInBlock = 0;
    }
    p_stList->stElements.p_stCurrent->p_vElement = p_vElement;
    p_stList->stElements.p_stCurrent->hIPO = DAT_00841670;
    p_stList->stElements.p_stCurrent->p_stObj = GLI_BIG_GLOBALS->p_stObj;
    p_stList->stElements.p_stCurrent->lType = lType;
    p_stList->stElements.p_stCurrent->p_stRLI = DAT_007eb184;
    p_stList->stElements.p_stCurrent->p_stMatrix = GLI_DRAW_LIST->stMatrices.p_stCurrent;
    p_stList->stElements.p_stCurrent->stMatrix = *GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
    FUN_00495850();
    p_stList->stElements.p_stCurrent->p_stState = GLI_DRAW_LIST->stStates.p_stCurrent;
    if (GLI_BIG_GLOBALS->p_stActiveFog)
        p_stList->stElements.p_stCurrent->stFog = *GLI_BIG_GLOBALS->p_stActiveFog;
    else
        p_stList->stElements.p_stCurrent->stFog.stColor.xR = -10001.0f;
    p_stList->stElements.p_stCurrent->lCurrentDrawMask = GLI_BIG_GLOBALS->lCurrentDrawMask;
    p_stList->stElements.p_stCurrent->xSkinIndex = GLI_g_CurrentSkinIndex;
    p_stList->stElements.p_stCurrent->hSkinMaterial = GLI_g_CurrentSkinMaterial;
    p_stList->stElements.p_stCurrent->lUnknown_A0 = lUnknown;
    p_stList->stElements.p_stCurrent->lPriority = g_lDisplayPriority;
    p_stElement = p_stList->stElements.p_stCurrent++;
    p_stList->stElements.lNbInBlock++;
    p_stNext = p_stList->p_stFirstSorted;
    if (p_stNext == NULL)
    {
        p_stElement->p_stNext = NULL;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else if (p_stNext->lPriority > p_stElement->lPriority)
    {
        p_stElement->p_stNext = p_stNext;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else
    {
        p_stPrevious = p_stNext;
        p_stNext = p_stNext->p_stNext;
        while (p_stNext != NULL)
        {
            if (p_stElement->lPriority < p_stNext->lPriority)
            {
                p_stElement->p_stNext = p_stNext;
                p_stPrevious->p_stNext = p_stElement;
                return;
            }
            p_stPrevious = p_stNext;
            p_stNext = p_stNext->p_stNext;
        }
        p_stElement->p_stNext = NULL;
        p_stPrevious->p_stNext = p_stElement;
    }
}

void FUN_00494d40(void *p_vElement, long lType, long lUnknown)
{
    FUN_00494ad0(p_vElement, lType, GLI_DRAW_LIST, lUnknown);
}

void FUN_00494d70(D3DMATRIX *p_stMatrix)
{
    struct GLI_tdstDrawMatrixList_ *p_stList = &GLI_DRAW_LIST->stMatrices;

    if (p_stMatrix == NULL)
        p_stMatrix = &DAT_005c0338;
    if (p_stList->lNbInBlock == GLI_C_lNbDrawMatricesPerBlock)
    {
        if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
        {
            p_stList->p_stCurrentBlock->p_stNext = (struct GLI_tdstDrawMatrixBlock_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawMatrixBlock_), 1);
            p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->lNbBlocks++;
        }
        p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
        p_stList->lNbInBlock = 0;
        p_stList->lCurrentBlock++;
        p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stMatrix;
    }
    else
        p_stList->p_stCurrent++;
    *p_stList->p_stCurrent = *p_stMatrix;
    p_stList->lNbInBlock++;
}

void FUN_00494e50(void)
{
    struct GLI_tdstDrawStateList_ *p_stList = &GLI_DRAW_LIST->stStates;

    if (p_stList->lFlags & 1)
    {
        if (p_stList->lNbInBlock == GLI_C_lNbDrawStatesPerBlock)
        {
            if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
            {
                p_stList->p_stCurrentBlock->p_stNext = (struct GLI_tdstDrawStateBlock_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawStateBlock_), 1);
                p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
                p_stList->lNbBlocks++;
            }
            p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
            p_stList->lNbInBlock = 0;
            p_stList->lCurrentBlock++;
            p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stState;
        }
        else
            p_stList->p_stCurrent++;
    }
    p_stList->p_stCurrent->ucNbLights = 0;
    p_stList->p_stCurrent->ulAmbientColor = 0;
    p_stList->lFlags = 0;
    if (GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lIsNotGrided)
        p_stList->p_stCurrent->xGlobalAlpha = 1.0f;
    else
        p_stList->p_stCurrent->xGlobalAlpha = GLI_BIG_GLOBALS->xGlobalAlpha;
    p_stList->p_stCurrent->lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
}

void FUN_00494f60(struct GLI_tdstLight_ *p_stLight)
{
    struct GLI_tdstDrawList_ *p_stList = GLI_DRAW_LIST;

    if (p_stList->stStates.p_stCurrent->ucNbLights < GLI_C_lNbLightsPerDrawState)
    {
        p_stList->stStates.p_stCurrent->a8_p_stLight[p_stList->stStates.p_stCurrent->ucNbLights] = p_stLight;
        p_stList->stStates.p_stCurrent->ucNbLights++;
    }
}

void FUN_00494f90(unsigned long ulColor)
{
    GLI_DRAW_LIST->stStates.p_stCurrent->ulAmbientColor = ulColor;
}

#include <math.h>
#include <float.h>
#include "GLI/Specif/light_st.h"
typedef struct _D3DVECTOR { float x, y, z; } D3DVECTOR;
struct _D3DLIGHT8
{
    DWORD Type;
    D3DCOLORVALUE Diffuse, Specular, Ambient;
    D3DVECTOR Position, Direction;
    float Range, Falloff, Attenuation0, Attenuation1, Attenuation2, Theta, Phi;
};
#define D3DCOLOR_RGBA(r,g,b,a) D3DCOLOR_ARGB(a,r,g,b)
#define D3DCOLOR_COLORVALUE(r,g,b,a) \
    D3DCOLOR_RGBA((DWORD)((r)*255.f),(DWORD)((g)*255.f),(DWORD)((b)*255.f),(DWORD)((a)*255.f))
#define D3DLIGHT_POINT          1
#define D3DLIGHT_SPOT           2
#define D3DLIGHT_DIRECTIONAL    3
#define D3DRS_AMBIENT           139
#define D3DRS_DIFFUSEMATERIALSOURCE 145
#define D3DRS_AMBIENTMATERIALSOURCE 147
#define D3DRS_EMISSIVEMATERIALSOURCE 148
#define D3DMCS_MATERIAL         0
#define D3DMCS_COLOR1           1
extern D3DMATERIAL8      DAT_007eafc0;
extern unsigned char     DAT_007e6418;
extern unsigned char     DAT_0063bebc;
extern unsigned long     DAT_005c0518;
extern float             DAT_005f5e20;
struct GEO_tdstColor_    DAT_0063be2c;

void FUN_00494fb0(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstDrawList_ **p_p_stList = (struct GLI_tdstDrawList_ **)&GLI_BIG_GLOBALS->pvUnknown_5A668;
    struct GLI_tdstDrawState_ *p_stState = (*p_p_stList)->stStates.p_stCurrent;
    struct GLI_tdstLight_ *p_stLight;
    struct GEO_tdstColor_ *p_stColor;
    D3DLIGHT8 stLight;
    struct GLI_tdstLight_ **d_p_stLight;
    unsigned char i, ucLight;
    long bLights = FUN_00492730();

    GLI_BIG_GLOBALS->lDrawModeMask = p_stState->lDrawModeMask;
    GLI_BIG_GLOBALS->lCurrentDrawMask = p_stGlobals->hCurrentMaterial->ulMaterialType & p_stState->lDrawModeMask;
    if (DAT_007eb184 == NULL && !DAT_007e6418)
    {
        if (DAT_0063bebc)
        {
            DAT_007eafc0.Diffuse.r = 0.2f;
            DAT_007eafc0.Diffuse.g = 0.2f;
            DAT_007eafc0.Diffuse.b = 0.2f;
            DAT_007eafc0.Emissive.r = ((DAT_005c0518 >> 16) & 0xff) * 0.0039f;
            DAT_007eafc0.Emissive.g = ((DAT_005c0518 >> 8) & 0xff) * 0.0039f;
            DAT_007eafc0.Emissive.b = (DAT_005c0518 & 0xff) * 0.0039f;
        }
        else
        {
            DAT_007eafc0.Diffuse.r = p_stGlobals->hCurrentMaterial->stDiffuse.xR;
            DAT_007eafc0.Diffuse.g = p_stGlobals->hCurrentMaterial->stDiffuse.xG;
            DAT_007eafc0.Diffuse.b = p_stGlobals->hCurrentMaterial->stDiffuse.xB;
            DAT_007eafc0.Emissive.r = p_stGlobals->hCurrentMaterial->stAmbient.xR + DAT_005f5e20;
            DAT_007eafc0.Emissive.g = p_stGlobals->hCurrentMaterial->stAmbient.xG + DAT_005f5e20;
            DAT_007eafc0.Emissive.b = p_stGlobals->hCurrentMaterial->stAmbient.xB + DAT_005f5e20;
        }
    }
    else
    {
        DAT_007eafc0.Diffuse.r = 1.0f;
        DAT_007eafc0.Diffuse.g = 1.0f;
        DAT_007eafc0.Diffuse.b = 1.0f;
        DAT_007eafc0.Emissive.r = 0.0f;
        DAT_007eafc0.Emissive.g = 0.0f;
        DAT_007eafc0.Emissive.b = 0.0f;
    }
    DAT_007eafc0.Emissive.a = DAT_007eafc0.Diffuse.a = p_stState->xGlobalAlpha;
    DAT_007eafc0.Ambient = DAT_007eafc0.Diffuse;
    if (FUN_00492730())
    {
        short xElement = 0;

        while (p_stGlobals->p_stObj->d_xListOfElementsTypes[xElement] != 1 && xElement < p_stGlobals->p_stObj->xNbElements)
            xElement++;
        if (xElement < p_stGlobals->p_stObj->xNbElements && ((struct GEO_tdstElementIndexedTriangles_ *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48 == 7)
        {
            DAT_007eafc0.Diffuse.r *= 0.75f;
            DAT_007eafc0.Diffuse.g *= 0.75f;
            DAT_007eafc0.Diffuse.b *= 0.75f;
        }
        else
        {
            DAT_007eafc0.Diffuse.r *= 0.5f;
            DAT_007eafc0.Diffuse.g *= 0.5f;
            DAT_007eafc0.Diffuse.b *= 0.5f;
        }
        DAT_007eafc0.Emissive.r *= 0.5f;
        DAT_007eafc0.Emissive.g *= 0.5f;
        DAT_007eafc0.Emissive.b *= 0.5f;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, &DAT_007eafc0);
    if (((*p_p_stList)->stStates.lFlags & 2) && !DAT_007e6418)
        return;
    if ((DAT_007eb184 != NULL && p_stState->ucNbLights == 0 && p_stState->ulAmbientColor == 0) || DAT_007e6418)
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulLighting, D3DRS_LIGHTING, FALSE);
        return;
    }
    GLI_M_vSetRenderState(DAT_007eaf60.ulLighting, D3DRS_LIGHTING, TRUE);
    if (DAT_007eb184 != NULL)
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown20, D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1);
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown24, D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1);
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown28, D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown0C, D3DRS_AMBIENT, D3DCOLOR_COLORVALUE(DAT_007eafc0.Ambient.r, DAT_007eafc0.Ambient.g, DAT_007eafc0.Ambient.b, DAT_007eafc0.Ambient.a));
    }
    else
    {
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown20, D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown24, D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown28, D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
        GLI_M_vSetRenderState(DAT_007eaf60.ulUnknown0C, D3DRS_AMBIENT, p_stState->ulAmbientColor);
    }
    for (ucLight = p_stState->ucNbLights; ucLight < (unsigned long)(*p_p_stList)->stStates.lNbLightsEnabled; ucLight++)
        GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, ucLight, FALSE);
    for (i = 0, ucLight = 0, d_p_stLight = p_stState->a8_p_stLight; i < p_stState->ucNbLights; i++, d_p_stLight++)
    {
        p_stLight = *d_p_stLight;
        p_stColor = &p_stLight->stColor;
        switch (p_stLight->lTypeOfLight)
        {
        case 2:
            if (bLights)
                continue;
            stLight.Type = D3DLIGHT_POINT;
            stLight.Range = p_stLight->xFar;
            stLight.Attenuation0 = 1.0f;
            if (p_stLight->xFar > 0.0f)
            {
                stLight.Attenuation1 = 9.0f / p_stLight->xFar;
            }
            else
            {
                stLight.Attenuation1 = 0.0f;
            }
            stLight.Attenuation2 = 0.0f;
            break;
        case 8:
            if (bLights)
            {
                DAT_0063be2c.xR = p_stColor->xR * 0.5f;
                DAT_0063be2c.xG = p_stColor->xG * 0.5f;
                DAT_0063be2c.xB = p_stColor->xB * 0.5f;
                p_stColor = &DAT_0063be2c;
            }
            p_stLight = *d_p_stLight;
            stLight.Type = D3DLIGHT_POINT;
            stLight.Range = p_stLight->xFar * 1.5f;
            stLight.Attenuation0 = 1.0f;
            stLight.Attenuation1 = 0.0f;
            stLight.Attenuation2 = 10.0f / p_stLight->xFar;
            break;
        case 7:
            stLight.Type = D3DLIGHT_DIRECTIONAL;
            stLight.Direction.x = p_stLight->stMatrix.stTransformMatrix.stCol_2.xX;
            stLight.Direction.y = p_stLight->stMatrix.stTransformMatrix.stCol_2.xY;
            stLight.Direction.z = p_stLight->stMatrix.stTransformMatrix.stCol_2.xZ;
            stLight.Range = (float)sqrt(FLT_MAX);
            p_stColor = &p_stLight->stBackgroundColor;
            break;
        case 1:
            stLight.Type = D3DLIGHT_DIRECTIONAL;
            stLight.Direction.x = p_stLight->stMatrix.stTransformMatrix.stCol_2.xX;
            stLight.Direction.y = p_stLight->stMatrix.stTransformMatrix.stCol_2.xY;
            stLight.Direction.z = p_stLight->stMatrix.stTransformMatrix.stCol_2.xZ;
            stLight.Range = (float)sqrt(FLT_MAX);
            break;
        case 3:
            stLight.Type = D3DLIGHT_SPOT;
            stLight.Falloff = 1.0f;
            stLight.Theta = p_stLight->xLittleAlpha;
            stLight.Phi = p_stLight->xBigAlpha;
            stLight.Range = p_stLight->xFar;
            stLight.Attenuation0 = p_stLight->a3_xAttenuation[0];
            stLight.Attenuation1 = p_stLight->a3_xAttenuation[1];
            stLight.Attenuation2 = p_stLight->a3_xAttenuation[2];
            stLight.Direction.x = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xX;
            stLight.Direction.y = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xY;
            stLight.Direction.z = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xZ;
            break;
        }
        if (p_stLight->bIsPainting)
        {
            stLight.Ambient = *(D3DCOLORVALUE *)p_stColor;
            stLight.Diffuse.r = 1.0f;
            stLight.Diffuse.g = 1.0f;
            stLight.Diffuse.b = 1.0f;
            stLight.Specular.r = 1.0f;
            stLight.Specular.g = 1.0f;
            stLight.Specular.b = 1.0f;
        }
        else
        {
            memset(&stLight.Ambient, 0, sizeof(stLight.Ambient));
            stLight.Diffuse.r = p_stColor->xR * 0.5f;
            stLight.Diffuse.g = p_stColor->xG * 0.5f;
            stLight.Diffuse.b = p_stColor->xB * 0.5f;
        }
        stLight.Position.x = p_stLight->stMatrix.stTransformMatrix.stCol_3.xX;
        stLight.Position.y = p_stLight->stMatrix.stTransformMatrix.stCol_3.xY;
        stLight.Position.z = p_stLight->stMatrix.stTransformMatrix.stCol_3.xZ;
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetLight(GLI_g_p_stD3DDevice, ucLight, &stLight)))
        {
            __asm int 3
        }
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->LightEnable(GLI_g_p_stD3DDevice, ucLight, TRUE)))
        {
            __asm int 3
        }
        ucLight++;
    }
    GLI_DRAW_LIST->stStates.lNbLightsEnabled = p_stState->ucNbLights;
    GLI_DRAW_LIST->stStates.lFlags |= 2;
}

void FUN_00495850(void)
{
    if (!(GLI_DRAW_LIST->stStates.lFlags & 1))
    {
        GLI_DRAW_LIST->stStates.lNbInBlock++;
        GLI_DRAW_LIST->stStates.lFlags |= 1;
    }
}

void FUN_00495890(void)
{
    struct GLI_tdstDrawList_ *p_stDrawList = GLI_DRAW_LIST;
    struct GLI_tdstDrawStateList_ *p_stList;

    p_stDrawList->stStates.lFlags = 0x80;
    p_stList = &p_stDrawList->stStates;
    p_stList->lCurrentBlock = 0;
    p_stList->lNbInBlock = 0;
    p_stList->p_stCurrentBlock = &p_stList->stFirstBlock;
    p_stList->p_stCurrent = p_stList->stFirstBlock.a_stState;
}

void GLI_vSetScissors(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct _D3DVIEWPORT8 stViewport;

    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = p_stVpt->dwLeftInPixForClip;
    stViewport.Y = p_stVpt->dwTopInPixForClip;
    stViewport.Width = p_stVpt->dwRightInPixForClip - p_stVpt->dwLeftInPixForClip + 1;
    stViewport.Height = p_stVpt->dwBottomInPixForClip - p_stVpt->dwTopInPixForClip + 1;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
}

void FUN_00495930(void)
{
    GLI_BIG_GLOBALS->wUnknown_5A6DC = 0;
}

void FUN_00495940(struct MTH4D_tdstMatrix_ *p_stMatrix, struct MTH3D_tdstVector_ *d_stPoints, unsigned long ulNbPoints, struct GEO_tdstTripledIndex_ *d_stFaces, unsigned long ulNbFaces)
{
    if (DAT_0063be40 == NULL)
        DAT_0063be40 = FUN_00489e30(5000);
    if (ulNbPoints < 5000)
        FUN_00489ea0(DAT_0063be40, d_stPoints, ulNbPoints);
    else
    {
        __asm int 3
    }
    if (DAT_0063be44 == NULL)
        DAT_0063be44 = FUN_00489f20(5000);
    if (ulNbFaces < 5000)
        FUN_00489f70(DAT_0063be44, (short *)d_stFaces, ulNbFaces);
    else
    {
        __asm int 3
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, (D3DMATRIX *)p_stMatrix);
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_0063be40, sizeof(struct MTH3D_tdstVector_));
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_0063be44, 0);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbPoints, 0, ulNbFaces);
}

void FUN_00495a30(void)
{
    if (DAT_0063be40)
    {
        FUN_00489e80(DAT_0063be40);
        DAT_0063be40 = NULL;
    }
    if (DAT_0063be44)
    {
        FUN_00489e80((IDirect3DVertexBuffer8 *)DAT_0063be44);
        DAT_0063be44 = NULL;
    }
}
