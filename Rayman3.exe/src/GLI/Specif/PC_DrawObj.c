#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "SPO.h"

#include "GEO.h"
#include "GLI/Specif/d3d8.h"

#include "GAM.h"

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
void FUN_00470200(ACP_tdxHandleOfObject hObject);
unsigned char FUN_00447580(void);
void FUN_00499620(void);
void FUN_00497ab0(void);
void FUN_00497580(void);
void FUN_00473170(void);
void FUN_0049a250(void);
long FUN_0049a3d0(struct GEO_tdstElementIndexedTriangles_* p_stElement);
long FUN_00487170(ACP_tdxHandleOfObject hObject, void* p_vUnknown1, short xElement, void* p_vUnknown2, void* p_vUnknown3);
long FUN_00489020(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00489510(short xElement, ACP_tdxHandleOfObject hObject);

ACP_tdxHandleOfMaterial  GLI_g_hShadowMaterial;

unsigned long            DAT_005bf810 = 1;
unsigned long            DAT_007eafa0;
unsigned long            DAT_005f5e00;

long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement);
long FUN_004891c0(ACP_tdxHandleOfObject hObject, long lFirstPoint);
void FUN_004894b0(ACP_tdxHandleOfObject hObject, long lDrawMask);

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
