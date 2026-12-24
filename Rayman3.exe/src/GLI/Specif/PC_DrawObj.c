#include "GLI.h"
#include "AI.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"
#include "GEO.h"
#include "GLI/Specif/d3d8.h"
#include "GAM.h"
#include "MTH.h"

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
unsigned char            GLI_g_a2_bVertexBufferLocked[2];
long                     GLI_g_lCurrentVertexBuffer;
IDirect3DVertexBuffer8  *GLI_g_p_stDynamicVertexBuffer;
unsigned char FUN_00470670(void);
void FUN_00470b30(HRESULT hr);
unsigned long            DAT_005bf810 = 1;
unsigned long            DAT_007eafa0;
unsigned long            DAT_005f5e00;
unsigned long            DAT_005f5e04;
unsigned long            DAT_005f5e08;
float                    DAT_005f5e10;
float                    DAT_005f5e14;
float                    DAT_005f5e18;
float                    DAT_005f5e1c;
unsigned long            DAT_007eb198;
long                     DAT_007eb1a0[6];
long                     DAT_007eb1c0[7];
float                    DAT_007eaf50;
unsigned char            DAT_005f5e5c;
unsigned char            DAT_005f5e5d;
unsigned char            DAT_005f5e5e;
extern float             DAT_0063c03c;

#define C_SpriteVertices 4000
#define C_ScreenVertices 1000
typedef struct GLI_tdstSpriteVertex_ {
    struct MTH3D_tdstVector_ stPosition;
    unsigned long ulColor;
    float xU;
    float xV;
} GLI_tdstSpriteVertex;
typedef struct GLI_tdstScreenVertex_ {
    float xX;
    float xY;
    float xZ;
    float xRHW;
    unsigned long ulColor;
    float xU;
    float xV;
} GLI_tdstScreenVertex;
struct GLI_tdstMaterial_ *DAT_005f5de4;
struct GLI_tdstTexture_  *DAT_005f5de8;
unsigned long            DAT_005f5dec;
GLI_tdstSpriteVertex    *DAT_007eb1ec;
unsigned long            DAT_007eb1f0;
unsigned long            DAT_00637dbc;
IDirect3DIndexBuffer8   *DAT_00637dc0;
IDirect3DIndexBuffer8   *DAT_00637dc4;
IDirect3DVertexBuffer8  *DAT_005f5df8[2];
void                    *DAT_007eb1dc;
GLI_tdstScreenVertex    *DAT_007eb1e0;
unsigned long            DAT_007eb1e4;
unsigned long            DAT_007eb1e8;
extern D3DMATRIX         DAT_005c0338;
extern unsigned char     DAT_007e6418;
extern struct MAT_tdstTransformation_ DAT_007e6340;

BOOL                     DAT_005f5e0c;
struct GLI_tdstMaterial_ DAT_005e6c58;
void FUN_0047fe10(void);
void FUN_00485e60(struct GLI_tdstMaterial_ *hMaterial);
void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat);
void FUN_00477cb0(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor);
typedef struct GLI_tdstSpriteToDraw_ {
    char  cType;
    struct GLI_tdstMaterial_ *hMaterial;
    struct MTH3D_tdstVector_ stCenter;
    union {
        struct {
            float xSizeX;
            float xSizeY;
            struct MTH3D_tdstVector_ stAxisX;
            struct MTH3D_tdstVector_ stAxisZ;
        } stSize;
        struct MTH3D_tdstVector_ a3_stCorner[3];
    } u;
    long  lColor;
} GLI_tdstSpriteToDraw;
void FUN_0047ea10(void);
void FUN_00494e50(void);
void FUN_004739e0(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
extern BOOL              DAT_005f5e30;
extern float             DAT_007eb040;
IDirect3DIndexBuffer8   *FUN_0048f020(long lNbQuads);

#define GLI_M_vTestSpriteVertices(_lNb) \
    if (((DAT_007eb1f0 + (_lNb)) & ~3) >= C_SpriteVertices) \
    { \
        DAT_007eb1f0 = 0; \
        DAT_005f5dec = 0; \
    }

#define GLI_M_vLockSpriteVertices(_lNb) \
    if (((DAT_007eb1f0 + (_lNb)) & ~3) <= C_SpriteVertices) \
    { \
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&DAT_007eb1ec, D3DLOCK_NOOVERWRITE))) \
        { \
            DAT_007eb1ec = NULL; \
            return; \
        } \
    } \
    else \
    { \
        GLI_g_lCurrentVertexBuffer = 1 - GLI_g_lCurrentVertexBuffer; \
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&DAT_007eb1ec, D3DLOCK_DISCARD))) \
        { \
            DAT_007eb1ec = NULL; \
            return; \
        } \
        DAT_007eb1f0 = 0; \
        DAT_005f5dec = 0; \
    }

#define GLI_M_vResetTextureTransform() \
    if (DAT_005f5e30) \
    { \
        if (DAT_007eb040 != 0.0f) \
        { \
            GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE); \
            DAT_007eb040 = 0.0f; \
        } \
        DAT_005f5e30 = FALSE; \
    }

#define GLI_M_vDrawSpriteQuad() \
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, DAT_007eb1f0); \
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(GLI_tdstSpriteVertex)); \
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1); \
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, 4, 0, 2); \
    DAT_007eb1f0 += 4; \
    DAT_005f5dec += 4

void FUN_0047cdc0(void);
long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement);
long FUN_004891c0(ACP_tdxHandleOfObject hObject, long lFirstPoint);
void FUN_004894b0(ACP_tdxHandleOfObject hObject, long lDrawMask);

void FUN_00473170(void);
void FUN_004732b0(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void FUN_00473590(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void FUN_00474130(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ);
void FUN_004745a0(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, long lColor);

void FUN_004722a0(void)
{
    FUN_00473170();
    GLI_g_p_stD3DDevice->lpVtbl->GetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, &DAT_005bf810);
    if (DAT_007eafa0 != 0)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, 0);
        DAT_007eafa0 = 0;
    }
}

void FUN_004722e0(void)
{
    FUN_00473170();
    if (DAT_007eafa0 != DAT_005bf810)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, DAT_005bf810);
        DAT_007eafa0 = DAT_005bf810;
    }
}

void FUN_00472310(unsigned long ulNbVertices)
{
    if (DAT_007eb1f0 + ulNbVertices < C_SpriteVertices)
    {
        if (DAT_005f5de8 == GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture)
            return;
        FUN_00473170();
        DAT_005f5de4 = GLI_BIG_GLOBALS->hCurrentMaterial;
        DAT_005f5de8 = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture;
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&DAT_007eb1ec, D3DLOCK_NOOVERWRITE)))
        {
            DAT_007eb1ec = NULL;
            return;
        }
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = TRUE;
    }
    else
    {
        FUN_00473170();
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, (BYTE **)&DAT_007eb1ec, D3DLOCK_DISCARD)))
        {
            DAT_007eb1ec = NULL;
            return;
        }
        DAT_007eb1f0 = 0;
        DAT_005f5dec = 0;
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = TRUE;
    }
}

void FUN_004723f0(void)
{
    if (GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer])
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 0;
}

void FUN_00472420(void)
{
    DAT_005f5e00 = 0;
}

void FUN_00472430(void)
{
    DWORD   ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY;
    HRESULT hr;
    unsigned long i;

    if (!FUN_00470670())
    ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_SOFTWAREPROCESSING | D3DUSAGE_WRITEONLY;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, C_SpriteVertices * sizeof(struct GLI_tdstSpriteVertex_), ulUsage, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, D3DPOOL_DEFAULT, &GLI_g_p_stDynamicVertexBuffer);
    if (FAILED(hr))
    {
        FUN_00470b30(hr);
        return;
    }
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, 4 * C_ScreenVertices * sizeof(struct GLI_tdstScreenVertex_), ulUsage, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, D3DPOOL_DEFAULT, &DAT_005f5df8[0]);
    if (FAILED(hr))
    {
        FUN_00470b30(hr);
        return;
    }
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, 64 * sizeof(struct GLI_tdstScreenVertex_), ulUsage, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, D3DPOOL_DEFAULT, &DAT_005f5df8[1]);
    if (FAILED(hr))
    {
        FUN_00470b30(hr);
        return;
    }
    DAT_007eb1f0 = 0;
    DAT_007eb1e8 = 0;
    DAT_007eb1e4 = 0;
    DAT_005f5dec = 0;
    if (DAT_005f5df8[0] != NULL && SUCCEEDED(DAT_005f5df8[0]->lpVtbl->Lock(DAT_005f5df8[0], 0, 0, (BYTE **)&DAT_007eb1e0, D3DLOCK_NOOVERWRITE)))
    {
        for (i = 0; i < C_ScreenVertices; i++)
        {
            DAT_007eb1e0[i].xZ = 0.0f;
            DAT_007eb1e0[i].xRHW = 0.99999f;
        }
        DAT_005f5df8[0]->lpVtbl->Unlock(DAT_005f5df8[0]);
        if (DAT_005f5df8[1] != NULL)
        {
            if (FAILED(DAT_005f5df8[1]->lpVtbl->Lock(DAT_005f5df8[1], 0, 0, (BYTE **)&DAT_007eb1dc, D3DLOCK_DISCARD)))
            {
                DAT_007eb1dc = NULL;
                return;
            }
            DAT_005f5df8[1]->lpVtbl->Unlock(DAT_005f5df8[1]);
        }
        else
        {
            DAT_007eb1dc = NULL;
            return;
        }
        if (DAT_00637dc4 == NULL)
            DAT_00637dc4 = FUN_0048f020(C_SpriteVertices / 4);

        return;
    }
    DAT_007eb1e0 = NULL;
}

void FUN_004725a0(void)
{
    DAT_005f5df8[0]->lpVtbl->Release(DAT_005f5df8[0]);
    DAT_007eb1e0 = NULL;
    DAT_005f5df8[1]->lpVtbl->Release(DAT_005f5df8[1]);
    DAT_007eb1dc = NULL;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Release(GLI_g_p_stDynamicVertexBuffer);
    DAT_007eb1ec = NULL;
    if (DAT_00637dc0 != NULL)
    {
        DAT_00637dc0->lpVtbl->Release(DAT_00637dc0);
        DAT_00637dc0 = NULL;
    }
    if (DAT_00637dc4 != NULL)
    {
        while (DAT_00637dc4->lpVtbl->Release(DAT_00637dc4) != 0)
            ;
        DAT_00637dc4 = NULL;
    }
    DAT_007eb1f0 = 0;
    DAT_007eb1e8 = 0;
    DAT_005f5dec = 0;
    DAT_00637dbc = 0;
    DAT_005f5de4 = NULL;
    DAT_005f5de8 = NULL;
}

void FUN_00472640(GLI_tdstSpriteToDraw *p_stSprite)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulMaterialType;

    p_stGlobals->hCurrentMaterial = p_stSprite->hMaterial;
    ulMaterialType = p_stGlobals->hCurrentMaterial->ulMaterialType;
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType & ~0x400;
    FUN_0047cdc0();
    FUN_00494e50();
    FUN_0047ea10();
    switch (p_stSprite->cType)
    {
        case 0:
            FUN_004732b0(&p_stSprite->stCenter, p_stSprite->u.stSize.xSizeX, p_stSprite->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor);
            break;
        case 1:
            FUN_004739e0(&p_stSprite->stCenter, p_stSprite->u.stSize.xSizeX, p_stSprite->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor);
            break;
        case 2:
            FUN_00474130(&p_stSprite->stCenter, p_stSprite->u.stSize.xSizeX, p_stSprite->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor, &p_stSprite->u.stSize.stAxisX, &p_stSprite->u.stSize.stAxisZ);
            break;
        case 3:
            FUN_004745a0(&p_stSprite->stCenter, &p_stSprite->u.a3_stCorner[0], &p_stSprite->u.a3_stCorner[1], &p_stSprite->u.a3_stCorner[2], p_stSprite->lColor);
            break;
    }
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType;
}

void FUN_00472ba0(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial)
{
    long lDrawModeMask;
    long i;

    FUN_00473170();
    GLI_M_vTestSpriteVertices(4);
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask & 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    FUN_0047cdc0();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
        FUN_0047ea10();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vResetTextureTransform();
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &DAT_005c0338);
    GLI_M_vLockSpriteVertices(3);
    for (i = 0; i < 3; i++)
    {
        DAT_007eb1ec[DAT_007eb1f0 + i].stPosition.xX = a3_stPoint[i].xX;
        DAT_007eb1ec[DAT_007eb1f0 + i].stPosition.xY = a3_stPoint[i].xY;
        DAT_007eb1ec[DAT_007eb1f0 + i].stPosition.xZ = a3_stPoint[i].xZ;
        DAT_007eb1ec[DAT_007eb1f0 + i].ulColor = 0xFFFFFFFF;
        DAT_007eb1ec[DAT_007eb1f0 + i].xU = a3_stUV[i].xU;
        DAT_007eb1ec[DAT_007eb1f0 + i].xV = a3_stUV[i].xV;
    }
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, sizeof(struct GLI_tdstSpriteVertex_));
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    GLI_g_p_stD3DDevice->lpVtbl->DrawPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, DAT_007eb1f0, 1);
    GLI_M_vResetTextureTransform();
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    DAT_007eb1f0 += 3;
    DAT_005f5dec += 3;
}

long FUN_00472fc0(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, void *p_vViewport, unsigned long ulDepth)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    DAT_005f5e5d = 1;
    DAT_005f5e5e = 1;
    DAT_007eaf50 = (float)ulDepth;
    DAT_005f5e5c = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
        FUN_004732b0(p_stCenter, xSizeX, xSizeY, p_vViewport, -1);
    else
        FUN_004732b0(p_stCenter, xSizeX, xSizeY, p_vViewport, -1);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    DAT_005f5e5d = 0;
    DAT_005f5e5e = 0;
    return DAT_005f5e5c;
}

long FUN_00473090(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, void *p_vViewport, unsigned long ulDepth, long lColor)
{
    long lDrawModeMask;

    lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
    DAT_005f5e5d = 1;
    DAT_005f5e5e = 1;
    DAT_007eaf50 = (float)ulDepth;
    DAT_005f5e5c = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
        FUN_00473590(p_stCenter, xSizeX, xSizeY, p_vViewport, lColor);
    else
        FUN_00473590(p_stCenter, xSizeX, xSizeY, p_vViewport, lColor);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lDrawModeMask;
    DAT_005f5e5d = 0;
    DAT_005f5e5e = 0;
    return DAT_005f5e5c;
}

void FUN_00473170(void)
{
    struct GLI_tdstMaterial_ *hSavedMaterial;
    unsigned long ulNbVertices;

    if (DAT_005f5de4 == NULL)
    {
        FUN_004723f0();
        DAT_005f5dec = DAT_007eb1f0;
        return;
    }
    if (DAT_007eb1f0 - DAT_005f5dec != 0)
    {
        hSavedMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_BIG_GLOBALS->hCurrentMaterial = DAT_005f5de4;
        DAT_007e6418 = TRUE;
        FUN_00485e60(DAT_005f5de4);
        FUN_00494e50();
        FUN_0047fe10();
        GLI_BIG_GLOBALS->hCurrentMaterial = hSavedMaterial;
        if (SUCCEEDED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &DAT_005c0338)))
        {
            FUN_004723f0();
            GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_00637dc4, DAT_005f5dec);
            GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, GLI_g_p_stDynamicVertexBuffer, 24);
            GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            ulNbVertices = DAT_007eb1f0 - DAT_005f5dec;
            GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLELIST, 0, ulNbVertices, 0, ulNbVertices / 2);
            DAT_007e6418 = FALSE;
            DAT_005f5dec = DAT_007eb1f0;
            if (((DAT_007eb1f0 + 4) & ~3) >= C_SpriteVertices)
            {
                DAT_007eb1f0 = 0;
                DAT_005f5dec = 0;
            }
        }
    }
}

void FUN_004732b0(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;
    unsigned long ulColor = ((unsigned long)(unsigned char)(long)(GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;

    stX.xX = DAT_007e6340.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = DAT_007e6340.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = DAT_007e6340.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = DAT_007e6340.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = DAT_007e6340.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = DAT_007e6340.stTransformMatrix.stCol_1.xZ * xSizeY;
    FUN_00472310(4);
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xX = p_stCenter->xX + stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xX = p_stCenter->xX + stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xX = p_stCenter->xX - stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xX = p_stCenter->xX - stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xZ = p_stCenter->xZ + stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xZ = p_stCenter->xZ - stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xZ = p_stCenter->xZ - stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xZ = p_stCenter->xZ + stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xY = p_stCenter->xY + stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = ulColor;
    DAT_007eb1ec[DAT_007eb1f0].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0].xV = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = 0.0f;
    DAT_007eb1f0 += 4;
}

void FUN_00473590(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor)
{
    struct MTH3D_tdstVector_ stX;
    struct MTH3D_tdstVector_ stY;

    stX.xX = DAT_007e6340.stTransformMatrix.stCol_0.xX * xSizeX;
    stX.xY = DAT_007e6340.stTransformMatrix.stCol_0.xY * xSizeX;
    stX.xZ = DAT_007e6340.stTransformMatrix.stCol_0.xZ * xSizeX;
    stY.xX = DAT_007e6340.stTransformMatrix.stCol_1.xX * xSizeY;
    stY.xY = DAT_007e6340.stTransformMatrix.stCol_1.xY * xSizeY;
    stY.xZ = DAT_007e6340.stTransformMatrix.stCol_1.xZ * xSizeY;
    FUN_00472310(4);
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xX = p_stCenter->xX + stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xX = p_stCenter->xX + stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xX = p_stCenter->xX - stX.xX + stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xX = p_stCenter->xX - stX.xX - stY.xX;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xZ = p_stCenter->xZ + stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xZ = p_stCenter->xZ - stX.xZ - stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xZ = p_stCenter->xZ - stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xZ = p_stCenter->xZ + stX.xZ + stY.xZ;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xY = p_stCenter->xY - stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xY = p_stCenter->xY + stX.xY + stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xY = p_stCenter->xY + stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xY = p_stCenter->xY - stX.xY - stY.xY;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = lColor;
    DAT_007eb1ec[DAT_007eb1f0].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0].xV = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = 0.0f;
    DAT_007eb1f0 += 4;
}

void FUN_00474130(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ)
{
    D3DMATRIX *p_stMatrix = (D3DMATRIX *)GLI_BIG_GLOBALS->a4_a4_fUnknown_5A674;
    struct MTH3D_tdstVector_ stAxisY;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00473170();
    DAT_007e6418 = TRUE;
    FUN_0047ea10();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vResetTextureTransform();
    MTH3D_M_vCrossProductVectorWithoutBuffer(&stAxisY, p_stAxisX, p_stAxisZ);
    p_stMatrix->m[0][0] = p_stAxisX->xX;
    p_stMatrix->m[0][1] = p_stAxisX->xY;
    p_stMatrix->m[0][2] = p_stAxisX->xZ;
    p_stMatrix->m[1][0] = p_stAxisZ->xX;
    p_stMatrix->m[1][1] = p_stAxisZ->xY;
    p_stMatrix->m[1][2] = p_stAxisZ->xZ;
    p_stMatrix->m[2][0] = stAxisY.xX;
    p_stMatrix->m[2][1] = stAxisY.xY;
    p_stMatrix->m[2][2] = stAxisY.xZ;
    p_stMatrix->m[0][3] = p_stMatrix->m[1][3] = p_stMatrix->m[2][3] = 0.0f;
    p_stMatrix->m[3][0] = p_stCenter->xX;
    p_stMatrix->m[3][1] = p_stCenter->xY;
    p_stMatrix->m[3][2] = p_stCenter->xZ;
    p_stMatrix->m[3][3] = 1.0f;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, p_stMatrix)))
        return;
    GLI_M_vLockSpriteVertices(4);
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xX = DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xX = -xSizeX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xX = DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xX = xSizeX;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xY = DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xY = -xSizeY;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xY = DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xY = xSizeY;
    DAT_007eb1ec[DAT_007eb1f0].stPosition.xZ = DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition.xZ = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition.xZ = DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition.xZ = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = lColor;
    DAT_007eb1ec[DAT_007eb1f0].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0].xV = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
    DAT_007e6418 = FALSE;
}

void FUN_004745a0(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, long lColor)
{
    FUN_00473170();
    FUN_0047ea10();
    GLI_M_vTestSpriteVertices(4);
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &DAT_005c0338)))
        return;
    GLI_M_vLockSpriteVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    DAT_007eb1ec[DAT_007eb1f0].stPosition = *p_stA;
    DAT_007eb1ec[DAT_007eb1f0 + 1].stPosition = *p_stB;
    DAT_007eb1ec[DAT_007eb1f0 + 2].stPosition = *p_stC;
    DAT_007eb1ec[DAT_007eb1f0 + 3].stPosition = *p_stD;
    DAT_007eb1ec[DAT_007eb1f0].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 1].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 2].ulColor = DAT_007eb1ec[DAT_007eb1f0 + 3].ulColor = lColor;
    DAT_007eb1ec[DAT_007eb1f0].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xU = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xU = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0].xV = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 1].xV = 0.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 2].xV = 1.0f;
    DAT_007eb1ec[DAT_007eb1f0 + 3].xV = 1.0f;
    GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

void FUN_004787a0(long lValue0, long lValue1, long lValue2, long lValue3, long lValue4, long lValue5, long lValue6, float xAlpha)
{
    DAT_007eb1c0[0] = lValue0;
    DAT_007eb1c0[1] = lValue1;
    DAT_007eb1c0[2] = lValue2;
    DAT_007eb1c0[3] = lValue3;
    DAT_007eb1c0[4] = lValue4;
    DAT_007eb1c0[5] = lValue5;
    DAT_007eb1c0[6] = lValue6;
    DAT_005f5e04 = (long)(xAlpha * 255.0f) << 24;
}

void FUN_00478800(void)
{
    DAT_005f5e04 = 0;
}

void FUN_00478810(long lValue0, long lValue1, long lValue2, long lValue3, long lValue4, long lValue5, float xAlpha)
{
    DAT_007eb1a0[0] = lValue0;
    DAT_007eb1a0[1] = lValue1;
    DAT_007eb1a0[2] = lValue2;
    DAT_007eb1a0[3] = lValue3;
    DAT_007eb1a0[4] = lValue4;
    DAT_007eb1a0[5] = lValue5;
    DAT_005f5e08 = (long)(xAlpha * 255.0f) << 24;
}

void FUN_00478870(void)
{
    DAT_005f5e08 = 0;
}

void FUN_0047a6e0(struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulTopInPercent, unsigned long ulHeightInPercent)
{
    long lTop, lBottom;

    if (!DAT_005f5e0c)
    {
        memset(&DAT_005e6c58, 0, sizeof(DAT_005e6c58));
        GLI_Material_fn_vInitMultiTexturePart(&DAT_005e6c58);
        DAT_005f5e0c = TRUE;
    }
    lTop = p_stVpt->dwInitialHeight * ulTopInPercent / 100 + 1;
    lBottom = p_stVpt->dwInitialHeight * ulHeightInPercent / 100 + lTop - 1;
    FUN_00477cb0(0.0f, (float)p_stVpt->dwWidth, 0.0f, (float)lTop, &DAT_005e6c58, 0);
    FUN_00477cb0(0.0f, (float)p_stVpt->dwWidth, (float)lBottom, (float)p_stVpt->dwInitialHeight, &DAT_005e6c58, 0);
}

void FUN_0047b550(BOOL bInvert, struct GEO_tdstColor_ *p_stColor, float xDepth)
{
    if (bInvert)
    {
        DAT_005f5e18 = 0.0f;
        DAT_005f5e1c = 1.0f / xDepth;
    }
    else
    {
        DAT_005f5e18 = 1.0f;
        DAT_005f5e1c = -1.0f / xDepth;
    }
    DAT_005f5e10 = DAT_005f5e18;
    DAT_005f5e14 = DAT_0063c03c;
    DAT_007eb198 = D3DCOLOR_ARGB((unsigned char)(long)(DAT_005f5e18 * 255.0f), (unsigned char)(long)(p_stColor->xR * 255.0f), (unsigned char)(long)(p_stColor->xG * 255.0f), (unsigned char)(long)(p_stColor->xB * 255.0f));
}
