#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"

#include "GEO.h"
#include "GLI/Specif/d3d8.h"

#include "GAM.h"

static __inline long GLI_lGetTextureEffect(char* p_szName);

extern long              DAT_005bfaf8;
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern ACP_tdxHandleOfObject *DAT_005f5e74;
extern long              DAT_005f5e78;
extern long             *DAT_005f5e7c;
extern char             *DAT_005f5e8c;
extern ACP_tdxHandleOfObject *DAT_007efbbc;
extern long              DAT_007eeeec;
extern char             *DAT_007eeee0;

unsigned char            GLI_g_a2_bVertexBufferLocked[2];
long                     GLI_g_lCurrentVertexBuffer;
IDirect3DVertexBuffer8  *GLI_g_p_stDynamicVertexBuffer;

typedef struct GLI_tdstElementBuffers_ {
    unsigned long ulUnknown00;
    unsigned long ulUnknown04;
    IDirect3DVertexBuffer8* p_stVertexBuffer;
    void* p_vUnknown0C;
    IDirect3DVertexBuffer8* a5_p_stUVBuffer[5];
    unsigned long a3_ulUnknown24[3];
    IDirect3DIndexBuffer8* p_stIndexBuffer;
    long bShared;
} GLI_tdstElementBuffers;

void FUN_00488260(ACP_tdxHandleOfObject hObject, long lFirstPoint, short xElement, long lNbPoints, long bShared);
BOOL FUN_00488b30(ACP_tdxHandleOfObject hObject, IDirect3DVertexBuffer8** p_p_stVertexBuffer, void** p_p_vVertex);
BOOL FUN_00488ca0(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject, short xElement, IDirect3DVertexBuffer8* p_stVertexBuffer, void* p_vVertex, long* p_lOffset);
unsigned char FUN_00470670(void);
void FUN_00470b30(HRESULT hr);
long FUN_004863a0(struct GLI_tdstMaterial_* p_stMaterial);
void FUN_00491810(void);
long FUN_00492580(struct GEO_tdstElementIndexedTriangles_* p_stElement);
void FUN_00497590(struct GEO_tdstElementIndexedTriangles_* p_stElement);
long FUN_004975e0(struct GEO_tdstElementIndexedTriangles_* p_stElement);
void FUN_00497980(struct GEO_tdstElementIndexedTriangles_* p_stElement);
long FUN_00497ac0(struct GEO_tdstElementIndexedTriangles_* p_stElement);
void FUN_00499630(ACP_tdxHandleOfObject hObject, struct GEO_tdstElementIndexedTriangles_* p_stElement, long lFirstPoint);
long FUN_004997b0(struct GEO_tdstElementIndexedTriangles_* p_stElement);
unsigned char FUN_00447580(void);
void FUN_00499620(void);
void FUN_00497ab0(void);
void FUN_00497580(void);
void FUN_0049a250(void);
long FUN_0049a3d0(struct GEO_tdstElementIndexedTriangles_* p_stElement);
long FUN_00487170(ACP_tdxHandleOfObject hObject, void* p_vUnknown1, short xElement, void* p_vUnknown2, void* p_vUnknown3);
long FUN_00489020(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00489510(short xElement, ACP_tdxHandleOfObject hObject);

ACP_tdxHandleOfMaterial  GLI_g_hShadowMaterial;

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
struct GLI_tdstMaterial_ *DAT_005f5de4;
struct GLI_tdstTexture_  *DAT_005f5de8;
unsigned long            DAT_005f5dec;
BYTE                    *DAT_007eb1ec;
unsigned long            DAT_007eb1f0;
unsigned long            DAT_00637dbc;
IDirect3DIndexBuffer8   *DAT_00637dc0;
IDirect3DIndexBuffer8   *DAT_00637dc4;
IDirect3DVertexBuffer8  *DAT_005f5df8[2];
void                    *DAT_007eb1dc;
void                    *DAT_007eb1e0;
unsigned long            DAT_007eb1e8;
extern D3DMATRIX         DAT_005c0338;
extern unsigned char     DAT_007e6418;

BOOL                     DAT_005f5e0c;
struct GLI_tdstMaterial_ DAT_005e6c58;

extern unsigned char     DAT_0063be50;
extern unsigned char     DAT_00637d8c;
extern BOOL              DAT_007eb184;
unsigned long            DAT_00637d98;
unsigned long            DAT_005f5ea0;
unsigned long            DAT_005f5ea4;
unsigned long            DAT_005f5ea8;
unsigned long            DAT_007e7270;

void FUN_0048b6c0(unsigned char bFirstPass);
void FUN_00492720(unsigned char bValue);
void FUN_00496bf0(void);
void FUN_00496cb0(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_00496d50(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_00496ee0(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_00496f30(struct GLD_tdstViewportAttributes_ *p_stVpt);

void FUN_0047fe10(void);
void FUN_00485e60(struct GLI_tdstMaterial_ *hMaterial);
void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat);
void FUN_00477cb0(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor);

typedef struct GLI_tdstSpriteToDraw_ {
    char  cType;
    struct GLI_tdstMaterial_ *hMaterial;
    struct MTH3D_tdstVector_ stCenter;
    float xSizeX;
    float xSizeY;
    float a_xUnknown1C[7];
    long  lColor;
} GLI_tdstSpriteToDraw;

void FUN_0047cdc0(void);
void FUN_0047ea10(void);
void FUN_00494e50(void);
void FUN_004732b0(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void FUN_00473590(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, float xAngle);
void FUN_004739e0(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void FUN_00474130(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor, float *p_xUnknown1, float *p_xUnknown2);
void FUN_004745a0(struct MTH3D_tdstVector_ *p_stCenter, float *p_xUnknown1, float *p_xUnknown2, float *p_xUnknown3, long lColor);

void FUN_00473170(void);
long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement);
long FUN_004891c0(ACP_tdxHandleOfObject hObject, long lFirstPoint);
void FUN_004894b0(ACP_tdxHandleOfObject hObject, long lDrawMask);

void FUN_00470200(ACP_tdxHandleOfObject hObject)
{
    struct GEO_tdstElementIndexedTriangles_* p_stElement;
    struct GLI_tdstMaterial_* p_stMaterial;
    long  bFound = FALSE;
    long  i;
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[xElement];
            p_stMaterial = p_stElement->hVisualMaterial;
            for (i = 0; i < 4; i++)
            {
                if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
                {
                    switch (GLI_lGetTextureEffect(p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName))
                    {
                        case 1:
                            hObject->ulUnknown58 |= 0x10;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = 9;
                            bFound = TRUE;
                            break;
                        case 2:
                            hObject->ulUnknown58 |= 0x20;
                            bFound = TRUE;
                            break;
                        case 3:
                            hObject->ulUnknown58 |= 8;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = 9;
                            bFound = TRUE;
                            break;
                    }
                }
            }
            if (bFound)
                break;
        }
    }
}

void FUN_00470350(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    long          *p_lFirstPoint;
    unsigned char  ucModeChanged;
    short          i;

    p_lFirstPoint = DAT_005f5e7c;
    p_hLast = DAT_005f5e74 + DAT_005f5e78;
    i = 0;
    for (p_hObject = DAT_005f5e74; p_hObject < p_hLast; i++, p_hObject++, p_lFirstPoint++)
    {
        ucModeChanged = FALSE;
        if (fn_bLevelHasTransitionMemory() && DAT_005f5e8c[i])
        {
            GAM_fn_vSetEngineInTransitionMode();
            ucModeChanged = TRUE;
        }
        FUN_004891c0(*p_hObject, *p_lFirstPoint);
        if ((GLI_BIG_GLOBALS->lUnknown_5A6E0 & 1) == 1 && (GLI_BIG_GLOBALS->lUnknown_5A6E4 & 1) == 1)
            FUN_00470200(*p_hObject);
        if (ucModeChanged)
            GAM_fn_vSetEngineInLevelMode();
    }
}

void FUN_00470410(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    long i;

    p_hLast = DAT_005f5e74 + DAT_005f5e78;
    for (i = 0, p_hObject = DAT_005f5e74; p_hObject < p_hLast; i++, p_hObject++)
    {
        if (fn_bLevelHasTransitionMemory() && DAT_005f5e8c[i] && FUN_00447580())
            continue;
        if (*p_hObject != NULL)
            FUN_004894b0(*p_hObject, 1);
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, NULL, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, NULL, 0);
    FUN_00499620();
    FUN_00497ab0();
    FUN_00497580();
}

void FUN_004704a0(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    long i;

    i = 0;
    p_hObject = DAT_007efbbc;
    p_hLast = p_hObject + DAT_007eeeec;
    for (; p_hObject < p_hLast; p_hObject++, i++)
    {
        if (DAT_007eeee0[i] && *p_hObject != NULL)
            FUN_004894b0(*p_hObject, 1);
    }
}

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

static __inline long GLI_lGetTextureEffect(char* p_szName)
{
    if (p_szName != NULL && *p_szName != 0)
    {
        if (strstr(p_szName, "_reflect1") != NULL)
            return 1;
        if (strstr(p_szName, "_REFLECT1") != NULL)
            return 1;
        if (strstr(p_szName, "_reflect2") != NULL)
            return 2;
        if (strstr(p_szName, "_REFLECT2") != NULL)
            return 2;
        if (strstr(p_szName, "_heatfx") != NULL)
            return 3;
        if (strstr(p_szName, "_HEATFX") != NULL)
            return 3;
    }
    return 0;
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
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, &DAT_007eb1ec, D3DLOCK_NOOVERWRITE)))
        {
            DAT_007eb1ec = NULL;
            return;
        }
        GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = TRUE;
    }
    else
    {
        FUN_00473170();
        if (FAILED(GLI_g_p_stDynamicVertexBuffer->lpVtbl->Lock(GLI_g_p_stDynamicVertexBuffer, 0, 0, &DAT_007eb1ec, D3DLOCK_DISCARD)))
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
            FUN_004732b0(&p_stSprite->stCenter, p_stSprite->xSizeX, p_stSprite->xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor);
            break;
        case 1:
            FUN_004739e0(&p_stSprite->stCenter, p_stSprite->xSizeX, p_stSprite->xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor);
            break;
        case 2:
            FUN_00474130(&p_stSprite->stCenter, p_stSprite->xSizeX, p_stSprite->xSizeY, p_stGlobals->p_stVpt, p_stSprite->lColor, &p_stSprite->a_xUnknown1C[0], &p_stSprite->a_xUnknown1C[3]);
            break;
        case 3:
            FUN_004745a0(&p_stSprite->stCenter, &p_stSprite->xSizeX, &p_stSprite->a_xUnknown1C[1], &p_stSprite->a_xUnknown1C[4], p_stSprite->lColor);
            break;
    }
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType;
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

long FUN_00473090(struct MTH3D_tdstVector_ *p_stCenter, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, void *p_vViewport, unsigned long ulDepth, float xAngle)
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
        FUN_00473590(p_stCenter, xSizeX, xSizeY, p_vViewport, xAngle);
    else
        FUN_00473590(p_stCenter, xSizeX, xSizeY, p_vViewport, xAngle);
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

void FUN_0047cc80(float xAlpha)
{
    if (xAlpha > 1.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha;
}

float FUN_0047cd00(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha;
}

long FUN_00488210(ACP_tdxHandleOfObject hObject, void* p_vUnknown1, void* p_vUnknown2, void* p_vUnknown3)
{
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00487170(hObject, p_vUnknown1, xElement, p_vUnknown2, p_vUnknown3);
            break;
        }
    }
    return 1;
}

long FUN_00488f40(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00488f80(hObject, xElement);
            break;
        }
    }
    return 1;
}

long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_xSpecialValue;

    while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
        ;
    while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
        ;
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->p_xSpecialValue = 0;
    return 1;
}

long FUN_00488fe0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00489020(hObject, xElement);
            break;
        }
    }
    return 1;
}

long FUN_004891c0(ACP_tdxHandleOfObject hObject, long lFirstPoint)
{
    short                            xElement;
    struct GEO_tdstElementIndexedTriangles_ *p_stElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00488260(hObject, lFirstPoint, xElement, hObject->xNbPoints, 1);
            p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
            if (p_stElement != NULL)
            {
                if (FUN_004997b0(p_stElement))
                {
                    FUN_00499630(hObject, p_stElement, lFirstPoint);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x1000;
                }
                if (FUN_00497ac0(p_stElement))
                {
                    FUN_00497980(p_stElement);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x2000;
                }
                if (FUN_004975e0(p_stElement))
                {
                    FUN_00497590(p_stElement);
                    p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulTextureProperties |= 0x4000;
                }
            }
            break;
        }
    }
    return 1;
}

long FUN_00489280(ACP_tdxHandleOfObject hDestObject, ACP_tdxHandleOfObject hObject)
{
    short xElement;
    BOOL bLocked;
    long lOffset = 0;
    void *p_vVertex;
    IDirect3DVertexBuffer8 *p_stVertexBuffer;

    bLocked = FUN_00488b30(hObject, &p_stVertexBuffer, &p_vVertex);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            if (bLocked)
            {
                if (!FUN_00488ca0(hDestObject, hObject, xElement, p_stVertexBuffer, p_vVertex, &lOffset))
                {
                    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
                    p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer);
                    FUN_00488260(hDestObject, 0, xElement, hDestObject->xNbPoints, 1);
                    return 0;
                }
            }
            else
                FUN_00488260(hDestObject, 0, xElement, hDestObject->xNbPoints, 1);
            break;
        }
    }
    if (bLocked)
        p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
    return 1;
}

void FUN_00489350(ACP_tdxHandleOfObject hObject, short xElement, long lDrawMask)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers          *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_xSpecialValue;
    GLI_tdstElementBuffers          *p_stOther;
    ACP_tdxHandleOfObject           *p_hObject;
    ACP_tdxHandleOfObject           *p_hLastObject;
    void                            *p_vShared;
    long                             i;

    if (p_stBuffers != NULL && !FUN_004863a0(p_stElement->hVisualMaterial))
    {
        if (!p_stBuffers->bShared)
        {
            while (p_stBuffers->p_stVertexBuffer->lpVtbl->Release(p_stBuffers->p_stVertexBuffer) != 0)
                ;
            for (i = 0; i < 5; i++)
            {
                if (p_stBuffers->a5_p_stUVBuffer[i] != NULL)
                {
                    while (p_stBuffers->a5_p_stUVBuffer[i]->lpVtbl->Release(p_stBuffers->a5_p_stUVBuffer[i]) != 0)
                        ;
                }
            }
        }
        while (p_stBuffers->p_stIndexBuffer->lpVtbl->Release(p_stBuffers->p_stIndexBuffer) != 0)
            ;
        p_vShared = p_stBuffers->p_vUnknown0C;
        if (p_vShared != NULL && lDrawMask)
        {
            p_hObject = DAT_005f5e74;
            p_hLastObject = p_hObject + DAT_005f5e78;
            HMU_fn_vFree(&p_stBuffers->p_vUnknown0C, 1);
            for (; p_hObject < p_hLastObject; p_hObject++)
            {
                for (i = 0; i < (*p_hObject)->xNbElements; i++)
                {
                    if ((*p_hObject)->d_xListOfElementsTypes[i] == GEO_C_xElementIndexedTriangles)
                    {
                        p_stOther = (GLI_tdstElementBuffers *)((struct GEO_tdstElementIndexedTriangles_ *)(*p_hObject)->d_stListOfElements[i])->p_xSpecialValue;
                        if (p_stOther != NULL && p_stOther->p_vUnknown0C == p_vShared)
                            p_stOther->p_vUnknown0C = NULL;
                    }
                }
            }
        }
        HMU_fn_vFree((void **)&p_stBuffers, 1);
    }
    ((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[xElement])->p_xSpecialValue = 0;
    if (FUN_00492580(p_stElement))
        FUN_00491810();
    if (FUN_0049a3d0(p_stElement))
        FUN_0049a250();
}

void FUN_004894b0(ACP_tdxHandleOfObject hObject, long lDrawMask)
{
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00489350(hObject, xElement, lDrawMask);
            break;
        }
    }
}

void FUN_00489aa0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00489510(xElement, hObject);
            break;
        }
    }
}

void FUN_00489e80(IDirect3DVertexBuffer8 *p_stVertexBuffer)
{
    while (p_stVertexBuffer->lpVtbl->Release(p_stVertexBuffer) != 0)
        ;
}

void FUN_00489ea0(IDirect3DVertexBuffer8 *p_stVertexBuffer, struct MTH3D_tdstVector_ *d_stVertices, unsigned long ulNbVertices)
{
    float         *p_xVertex;
    unsigned long  i;
    HRESULT        hr;

    hr = p_stVertexBuffer->lpVtbl->Lock(p_stVertexBuffer, 0, 0, (BYTE **)&p_xVertex, D3DLOCK_DISCARD);
    if (FAILED(hr))
    {
        FUN_00470b30(hr);
        return;
    }
    for (i = 0; i < ulNbVertices; i++)
    {
        *p_xVertex++ = d_stVertices[i].xX;
        *p_xVertex++ = d_stVertices[i].xY;
        *p_xVertex++ = d_stVertices[i].xZ;
    }
    p_stVertexBuffer->lpVtbl->Unlock(p_stVertexBuffer);
}

IDirect3DIndexBuffer8 *FUN_00489f20(long lNbFaces)
{
    IDirect3DIndexBuffer8 *p_stIndexBuffer;
    unsigned long          ulUsage = D3DUSAGE_DYNAMIC;
    HRESULT                hr;

    if (!FUN_00470670())
        ulUsage = D3DUSAGE_DYNAMIC | D3DUSAGE_SOFTWAREPROCESSING;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, lNbFaces * 3 * sizeof(short), ulUsage, D3DFMT_INDEX16, D3DPOOL_SYSTEMMEM, &p_stIndexBuffer);
    if (FAILED(hr))
    {
        FUN_00470b30(hr);
        return NULL;
    }
    return p_stIndexBuffer;
}

void FUN_00489f70(IDirect3DIndexBuffer8 *p_stIndexBuffer, short *d_xIndex, long lNbFaces)
{
    short   *p_xIndex;
    HRESULT  hr;

    hr = p_stIndexBuffer->lpVtbl->Lock(p_stIndexBuffer, 0, 0, (BYTE **)&p_xIndex, D3DLOCK_DISCARD);
    if (SUCCEEDED(hr))
    {
        memcpy(p_xIndex, d_xIndex, lNbFaces * 3 * sizeof(short));
        hr = p_stIndexBuffer->lpVtbl->Unlock(p_stIndexBuffer);
        if (SUCCEEDED(hr))
            return;
    }
    FUN_00470b30(hr);
}

void FUN_0048b130(long lParam1, long lParam2)
{
    if (GLI_BIG_GLOBALS->lUnknown_5A6D4 != lParam1 || GLI_BIG_GLOBALS->lUnknown_5A6D8 != lParam2)
    {
        GLI_BIG_GLOBALS->lUnknown_5A6D4 = lParam1;
        DAT_005bfaf8 = lParam1;
        GLI_BIG_GLOBALS->lUnknown_5A6D8 = lParam2;
    }
}

void FUN_0048ca00(void)
{
    struct GEO_tdstColor_ stColor;

    stColor.xA = 0.7f;
    stColor.xG = stColor.xB = stColor.xR = 0.0f;
    GLI_xCreateMaterial(&GLI_g_hShadowMaterial);
    GLI_xSetMaterialAmbientCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_xSetMaterialDiffuseCoef(GLI_g_hShadowMaterial, &stColor);
    GLI_g_hShadowMaterial->a_stMultiMaterial[0].c_Operator = 3;
}

void FUN_0048ca60(void)
{
    if (DAT_0063be50)
    {
        FUN_00496bf0();
        DAT_00637d98 = 0;
        DAT_005f5ea8 = 0;
        DAT_007e7270 = 0;
        DAT_005f5ea4 = 0;
        DAT_005f5ea0 = 0;
    }
}

void FUN_0048caa0(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    struct GLI_tdstSpecificAttributesFor3D_ *p_stSpecific = (struct GLI_tdstSpecificAttributesFor3D_ *)p_stVpt->p_vSpecificToXD;

    if (DAT_0063be50 && !DAT_00637d8c)
    {
        FUN_00496d50(p_stVpt);
        FUN_0048b6c0(TRUE);
        FUN_00496ee0(p_stVpt);
        FUN_0048b6c0(FALSE);
        FUN_00496f30(p_stVpt);
        DAT_007eb184 = TRUE;
        FUN_00492720(FALSE);
        GLI_BIG_GLOBALS->p_stCurrentCamera = p_stSpecific->p_stCam;
        FUN_00477cb0(0.0f, (float)p_stVpt->dwWidth, 0.0f, (float)p_stVpt->dwInitialHeight, GLI_g_hShadowMaterial, 0x55000000);
        FUN_00496cb0(p_stVpt);
    }
}
