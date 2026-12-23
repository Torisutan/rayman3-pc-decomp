#include "GLI.h"
#include "AI.h"
#include "TXT.h"
#include "SPO.h"

#include "GEO.h"
#include "GLI/Specif/d3d8.h"

extern long              DAT_005bfaf8;

unsigned char            GLI_g_a2_bVertexBufferLocked[2];
long                     GLI_g_lCurrentVertexBuffer;
IDirect3DVertexBuffer8  *GLI_g_p_stDynamicVertexBuffer;

typedef struct GLI_tdstElementBuffers_ {
    unsigned long ulUnknown00;
    unsigned long ulUnknown04;
    IDirect3DVertexBuffer8* p_stVertexBuffer;
    IDirect3DVertexBuffer8* a5_p_stUVBuffer[5];
    unsigned long a3_ulUnknown20[3];
    IDirect3DIndexBuffer8* p_stIndexBuffer;
    long bShared;
} GLI_tdstElementBuffers;

long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement);
long FUN_00489020(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00489510(short xElement, ACP_tdxHandleOfObject hObject);

ACP_tdxHandleOfMaterial  GLI_g_hShadowMaterial;

void FUN_004723f0(void)
{
    if (GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer])
        GLI_g_p_stDynamicVertexBuffer->lpVtbl->Unlock(GLI_g_p_stDynamicVertexBuffer);
    GLI_g_a2_bVertexBufferLocked[GLI_g_lCurrentVertexBuffer] = 0;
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
