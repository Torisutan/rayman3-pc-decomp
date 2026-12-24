#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "HMU.h"
#include "SPO.h"
#include <string.h>
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"

#include "GEO.h"
#include "GLI/Specif/d3d8.h"

#include "GAM.h"

#include "MTH.h"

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

#define GLI_M_ulColor(_A, _R, _G, _B) \
    ((((((((unsigned long)(_A) << 8) | ((unsigned long)(long)(_R) & 0xFF)) << 8) | ((unsigned long)(long)(_G) & 0xFF)) << 8) | ((unsigned long)(long)(_B) & 0xFF)))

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

extern unsigned char     DAT_0063be50;
extern unsigned char     DAT_00637d8c;
extern BOOL              DAT_007eb184;
unsigned long            DAT_00637d98;
unsigned long            DAT_005f5ea0;
unsigned long            DAT_005f5ea4;
unsigned long            DAT_005f5ea8;
unsigned long            DAT_007e7270;

typedef struct GLI_tdstShadowVolume_ {
    void *p_vUnknown00;
    void *p_vUnknown04;
    void *p_vUnknown08;
    unsigned long ulUnknown0C;
    unsigned long ulUnknown10;
    unsigned long ulUnknown14;
    unsigned long ulUnknown18;
    unsigned long ulUnknown1C;
    unsigned long ulUnknown20;
} GLI_tdstShadowVolume;

extern GLI_tdstShadowVolume DAT_007e6460[];
extern unsigned char     DAT_007e758d;

void FUN_0048b1d0(GLI_tdstShadowVolume *p_stVolume);
void FUN_00495940(void *p_vUnknown08, unsigned long ulUnknown18, unsigned long ulUnknown10, unsigned long ulUnknown1C, unsigned long ulUnknown14);
void FUN_004943a0(void *p_vUnknown04);
void FUN_00492720(unsigned char bValue);
void FUN_00492980(ACP_tdxIndex xElement);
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

extern struct GLI_tdstMaterial_ *DAT_007eb180;
extern float             DAT_005f5e20;
extern float             DAT_007eaf68;
extern void             *DAT_007e6440;
extern unsigned long     DAT_007eaf9c;
extern unsigned char     DAT_005bfa11;

void FUN_0047d090(struct tdstFogParams_ *p_stFog);
void FUN_0047d3a0(void);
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

void FUN_00473170(void);
void FUN_004732b0(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void FUN_00473590(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor);
void FUN_00474130(struct MTH3D_tdstVector_ *p_stCenter, float xSizeX, float xSizeY, void *p_vViewport, long lColor, struct MTH3D_tdstVector_ *p_stAxisX, struct MTH3D_tdstVector_ *p_stAxisZ);
void FUN_004745a0(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, long lColor);
void FUN_0047cdc0(void);
long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement);
long FUN_004891c0(ACP_tdxHandleOfObject hObject, long lFirstPoint);
void FUN_004894b0(ACP_tdxHandleOfObject hObject, long lDrawMask);
long FUN_004928a0(struct GLI_tdstCamera_ *p_stCam);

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

void FUN_0047cd10(void)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    if (!(p_stGlobals->lDrawModeMask & GLI_C_lIsNotForceDefaultMaterial) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = DAT_007eb180;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    FUN_00485e60(p_stGlobals->hCurrentMaterial);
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
        p_stGlobals->hCurrentMaterial = DAT_007eb180;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    FUN_00485e60(p_stGlobals->hCurrentMaterial);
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
    if (DAT_007eaf9c != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
        DAT_007eaf9c = TRUE;
    }
    DAT_005bfa11 = 0xFF;
}

long FUN_0047d390(void)
{
    FUN_0047d360();
    return 1;
}

void FUN_0047e9b0(void)
{
    if (GLI_BIG_GLOBALS->lCurrentDrawMask & GLI_C_lIsWriteZBuffer)
    {
        if (DAT_007eaf9c != FALSE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
            DAT_007eaf9c = FALSE;
        }
    }
    else
    {
        if (DAT_007eaf9c != TRUE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
            DAT_007eaf9c = TRUE;
        }
    }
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

void FUN_0048b6c0(unsigned char bFirstPass)
{
    unsigned char bSaved = DAT_007e758d;
    unsigned long i;

    DAT_007e758d = FALSE;
    if (bFirstPass)
    {
        for (i = 0; i < DAT_005f5ea0; i++)
        {
            if (DAT_007e6460[i].p_vUnknown04 != NULL)
                FUN_0048b1d0(&DAT_007e6460[i]);
        }
    }
    for (i = 0; i < DAT_005f5ea0; i++)
    {
        if (DAT_007e6460[i].ulUnknown10 != 0)
            FUN_00495940(DAT_007e6460[i].p_vUnknown08, DAT_007e6460[i].ulUnknown18, DAT_007e6460[i].ulUnknown10, DAT_007e6460[i].ulUnknown1C, DAT_007e6460[i].ulUnknown14);
        if (DAT_007e6460[i].p_vUnknown04 != NULL)
            FUN_004943a0(DAT_007e6460[i].p_vUnknown04);
    }
    DAT_007e758d = bSaved;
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

long FUN_00492740(struct GLI_tdstCamera_ *p_stCam)
{
    D3DMATRIX stView;
    struct MAT_tdstTransformation_ *p_stMatrix = &p_stCam->stMatrix;

    FUN_00473170();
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
        if (DAT_007eaf68 != (float)D3DCULL_CW)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CW);
            DAT_007eaf68 = (float)D3DCULL_CW;
        }
    }
    else
    {
        stView.m[3][0] = p_stMatrix->stTransformMatrix.stCol_3.xX;
        stView.m[0][0] = p_stMatrix->stTransformMatrix.stCol_0.xX;
        stView.m[1][0] = p_stMatrix->stTransformMatrix.stCol_1.xX;
        stView.m[2][0] = p_stMatrix->stTransformMatrix.stCol_2.xX;
        if (DAT_007eaf68 != (float)D3DCULL_CCW)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CCW);
            DAT_007eaf68 = (float)D3DCULL_CCW;
        }
    }
    stView.m[3][1] = p_stMatrix->stTransformMatrix.stCol_3.xY;
    stView.m[3][2] = p_stMatrix->stTransformMatrix.stCol_3.xZ;
    stView.m[0][3] = stView.m[1][3] = stView.m[2][3] = 0.0f;
    stView.m[3][3] = 1.0f;
    MAT_fn_vInvert(&DAT_007e6340, p_stMatrix);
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

void FUN_00492930(BOOL bValue)
{
    DAT_007eb184 = bValue;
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

void FUN_004958d0(struct GLD_tdstViewportAttributes_ *p_stVpt)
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
