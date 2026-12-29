#include <float.h>
#include <string.h>
#include "GLI.h"
#include "GEO.h"
#include "HMU.h"
#include "GAM.h"
#include "ago.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/PC_DrawList.h"
#include <stdlib.h>
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_WaterEffect.h"

BOOL                     DAT_0063be24;
void FUN_00491eb0(void);

#define GLI_M_fRandom() (rand() * (1.0f / RAND_MAX))

BOOL                      DAT_0063bdf0;

BOOL                      DAT_0063bdf4;
BOOL                      DAT_0063bdf8;
BOOL                      DAT_0063bdfc;
PALETTEENTRY             *DAT_0063be00;
PALETTEENTRY             *DAT_0063be04;
IDirect3DTexture8        *DAT_0063be0c[2];
IDirect3DVertexBuffer8   *DAT_0063be14;
unsigned long             DAT_0063be18;
unsigned long             DAT_0063be1c;
unsigned long             DAT_0063be20;
unsigned long             DAT_007e639c;
IDirect3DTexture8        *DAT_007e63a0;
IDirect3DTexture8        *DAT_007e63a4;
unsigned long             DAT_007e63a8;
unsigned long             DAT_007e63ac;
unsigned long             DAT_007e63b0;
long                      DAT_007e63fc;
void                     *DAT_007e6400;
void                     *DAT_007e6404;
signed char              *DAT_007e6408;
signed char              *DAT_007e640c;
unsigned long             DAT_005c031c = 256;
unsigned long             DAT_005c0320 = 127;
unsigned long             DAT_005c0324 = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
static const unsigned long DAT_005aa0d4[4] = { D3DFVF_TEX1, D3DFVF_TEX2, D3DFVF_TEX3, D3DFVF_TEX4 };

struct MTH3D_tdstVector_ DAT_007e63c0;
struct MTH3D_tdstVector_ DAT_007e63d8;

void FUN_004914f0(unsigned long ulSize)
{
    DAT_005c031c = ulSize;
    DAT_005c0320 = ulSize / 2 - 1;
}

BOOL FUN_00491510(D3DCAPS8 *p_stCaps)
{
    if (!DAT_0063bdf4 && p_stCaps != NULL)
    {
        DAT_0063bdf8 = (p_stCaps->TextureOpCaps & (D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_SUBTRACT)) == (D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_SUBTRACT);
        DAT_0063bdf4 = TRUE;
    }
    return DAT_0063bdf8;
}

BOOL FUN_00491550(void)
{
    struct _D3DLOCKED_RECT stRect1, stRect2;
    long           i;
    long           lColor;
    unsigned long  ulPixel;

    if (DAT_0063bdfc)
        return TRUE;

    DAT_007e63fc = 0;
    DAT_0063be00 = (PALETTEENTRY *)HMU_fn_p_vMalloc(256 * sizeof(PALETTEENTRY), 1);
    DAT_0063be04 = (PALETTEENTRY *)HMU_fn_p_vMalloc(256 * sizeof(PALETTEENTRY), 1);
    for (i = 0; i < 127; i++)
    {
        lColor = i >> 1;
        DAT_0063be04[i].peRed = 0;
        DAT_0063be04[i].peGreen = 0;
        DAT_0063be04[i].peBlue = 0;
        DAT_0063be04[i].peFlags = (BYTE)(i * 2);
        DAT_0063be00[i].peRed = (BYTE)lColor;
        DAT_0063be00[i].peGreen = (BYTE)lColor;
        DAT_0063be00[i].peBlue = (BYTE)lColor;
        DAT_0063be00[i].peFlags = (BYTE)lColor;
    }
    for (i = 127; i < 256; i++)
    {
        lColor = (255 - i) * 2;
        DAT_0063be00[i].peRed = 0;
        DAT_0063be00[i].peGreen = 0;
        DAT_0063be00[i].peBlue = 0;
        DAT_0063be00[i].peFlags = (BYTE)((255 - i) >> 1);
        DAT_0063be04[i].peRed = (BYTE)lColor;
        DAT_0063be04[i].peGreen = (BYTE)lColor;
        DAT_0063be04[i].peBlue = (BYTE)lColor;
        DAT_0063be04[i].peFlags = (BYTE)lColor;
    }
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, 0, DAT_0063be04)) || FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, 1, DAT_0063be00)))
    {
        FUN_00491810();
        return FALSE;
    }
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, DAT_005c031c, DAT_005c031c, 1, 0, D3DFMT_P8, D3DPOOL_MANAGED, &DAT_0063be0c[0])))
        return FALSE;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, DAT_005c031c, DAT_005c031c, 1, 0, D3DFMT_P8, D3DPOOL_MANAGED, &DAT_0063be0c[1])))
    {
        FUN_00491810();
        return FALSE;
    }
    if (FAILED(DAT_0063be0c[0]->lpVtbl->LockRect(DAT_0063be0c[0], 0, &stRect1, NULL, 0)))
    {
        FUN_00491810();
        return FALSE;
    }
    DAT_007e6408 = (signed char *)stRect1.pBits;
    if (FAILED(DAT_0063be0c[1]->lpVtbl->LockRect(DAT_0063be0c[1], 0, &stRect2, NULL, 0)))
    {
        FUN_00491810();
        return FALSE;
    }
    DAT_007e640c = (signed char *)stRect2.pBits;
    for (ulPixel = 0; ulPixel < DAT_005c031c * DAT_005c031c; ulPixel++)
    {
        DAT_007e6408[ulPixel] = (signed char)FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
        DAT_007e640c[ulPixel] = (signed char)FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
    }
    if (FAILED(DAT_0063be0c[0]->lpVtbl->UnlockRect(DAT_0063be0c[0], 0)) || FAILED(DAT_0063be0c[1]->lpVtbl->UnlockRect(DAT_0063be0c[1], 0)))
    {
        FUN_00491810();
        return FALSE;
    }
    DAT_007e6404 = NULL;
    DAT_007e6400 = NULL;
    DAT_007e639c = 0;
    DAT_0063bdfc = TRUE;
    return TRUE;
}

void FUN_00491810(void)
{
    if (DAT_0063be0c[0] != NULL)
    {
        DAT_0063be0c[0]->lpVtbl->Release(DAT_0063be0c[0]);
        DAT_0063be0c[0] = NULL;
    }
    if (DAT_0063be0c[1] != NULL)
    {
        DAT_0063be0c[1]->lpVtbl->Release(DAT_0063be0c[1]);
        DAT_0063be0c[1] = NULL;
    }
    if (DAT_0063be00 != NULL)
    {
        HMU_fn_vFree((void **)&DAT_0063be00, 1);
        DAT_0063be00 = NULL;
    }
    if (DAT_0063be04 != NULL)
    {
        HMU_fn_vFree((void **)&DAT_0063be04, 1);
        DAT_0063be04 = NULL;
    }
    if (DAT_0063be14 != NULL)
    {
        DAT_0063be14->lpVtbl->Release(DAT_0063be14);
        DAT_0063be14 = NULL;
    }
    FUN_00491da0(0, 0);
    DAT_0063bdfc = FALSE;
    DAT_0063bdf0 = FALSE;
}

void FUN_004918b0(unsigned long ulFVF, float *p_xSource, unsigned long ulPrimitiveType, unsigned long ulNbVertices, unsigned long ulNbPrimitives, unsigned long ulBase)
{
    struct GLI_tdstSpriteVertex_ *p_stVertex;
    unsigned long i, j;

    if (DAT_0063be14 == NULL)
    {
        DAT_007e63b0 = ulPrimitiveType;
        DAT_007e63a8 = ulNbVertices;
        DAT_007e63ac = ulNbPrimitives;
        DAT_0063be18 = ulBase;
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, ulNbVertices * sizeof(struct GLI_tdstSpriteVertex_), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | (FUN_00470670() ? 0 : D3DUSAGE_SOFTWAREPROCESSING), DAT_005c0324, D3DPOOL_DEFAULT, &DAT_0063be14)))
            return;
        if (FAILED(DAT_0063be14->lpVtbl->Lock(DAT_0063be14, 0, ulNbVertices * sizeof(struct GLI_tdstSpriteVertex_), (BYTE **)&p_stVertex, D3DLOCK_DISCARD)))
        {
            DAT_0063be14->lpVtbl->Release(DAT_0063be14);
            DAT_0063be14 = NULL;
            return;
        }
        DAT_007e63c0.xX = DAT_007e63c0.xY = FLT_MAX;
        DAT_007e63d8.xX = DAT_007e63d8.xY = -FLT_MAX;
        for (i = 0; i < ulNbVertices; i++)
        {
            if (ulFVF & D3DFVF_POSITION_MASK)
            {
                p_stVertex->stPosition.xX = *p_xSource++;
                p_stVertex->stPosition.xY = *p_xSource++;
                p_stVertex->stPosition.xZ = *p_xSource++;
                if ((ulFVF & D3DFVF_XYZRHW) == D3DFVF_XYZRHW)
                    p_xSource++;
                if ((ulFVF & D3DFVF_XYZB1) == D3DFVF_XYZB1)
                    p_xSource++;
                if ((ulFVF & D3DFVF_XYZB2) == D3DFVF_XYZB2)
                    p_xSource += 2;
                if ((ulFVF & D3DFVF_XYZB3) == D3DFVF_XYZB3)
                    p_xSource += 3;
                if ((ulFVF & D3DFVF_XYZB4) == D3DFVF_XYZB4)
                    p_xSource += 4;
                if ((ulFVF & D3DFVF_XYZB5) == D3DFVF_XYZB5)
                    p_xSource += 5;
            }
            if ((ulFVF & D3DFVF_PSIZE) == D3DFVF_PSIZE)
                p_xSource++;
            if ((ulFVF & D3DFVF_NORMAL) == D3DFVF_NORMAL)
                p_xSource += 3;
            if ((ulFVF & D3DFVF_DIFFUSE) == D3DFVF_DIFFUSE)
                p_xSource++;
            if ((ulFVF & D3DFVF_SPECULAR) == D3DFVF_SPECULAR)
                p_xSource++;
            for (j = 0; j < 4; j++)
            {
                if ((ulFVF & D3DFVF_TEXCOUNT_MASK) == DAT_005aa0d4[j])
                {
                    p_xSource += DAT_007e639c * 2;
                    p_stVertex->xU = *p_xSource++;
                    p_stVertex->xV = *p_xSource++;
                    p_xSource += (j - DAT_007e639c) * 2;
                }
            }
            p_stVertex->ulColor = 0x5F33727F;
            if (p_stVertex->stPosition.xX < DAT_007e63c0.xX)
                DAT_007e63c0.xX = p_stVertex->stPosition.xX;
            if (p_stVertex->stPosition.xY < DAT_007e63c0.xY)
                DAT_007e63c0.xY = p_stVertex->stPosition.xY;
            if (p_stVertex->stPosition.xX > DAT_007e63d8.xX)
                DAT_007e63d8.xX = p_stVertex->stPosition.xX;
            if (p_stVertex->stPosition.xY > DAT_007e63d8.xY)
                DAT_007e63d8.xY = p_stVertex->stPosition.xY;
            p_stVertex++;
        }
        DAT_0063be14->lpVtbl->Unlock(DAT_0063be14);
        DAT_0063bdf0 = TRUE;
    }
}

void FUN_00491b60(void)
{
    struct _D3DLOCKED_RECT stRect1, stRect2;

    if (DAT_007e6404 == NULL)
    {
        DAT_007e63a4 = DAT_0063be0c[DAT_007e63fc ^ 1];
        DAT_007e63a0 = DAT_0063be0c[DAT_007e63fc];
        DAT_007e63a4->lpVtbl->LockRect(DAT_007e63a4, 0, &stRect1, NULL, 0);
        DAT_007e6400 = stRect1.pBits;
        DAT_007e63a0->lpVtbl->LockRect(DAT_007e63a0, 0, &stRect2, NULL, 0);
        DAT_007e6404 = stRect2.pBits;
    }
}

void FUN_00491bd0(void)
{
    DAT_007e63a4->lpVtbl->UnlockRect(DAT_007e63a4, 0);
    DAT_007e63a0->lpVtbl->UnlockRect(DAT_007e63a0, 0);
    DAT_007e6404 = NULL;
    DAT_007e6400 = NULL;
}

void FUN_00491c00(struct MTH3D_tdstVector_ *p_stPosition)
{
    unsigned long ulX, ulY;
    float fSize;

    if (DAT_0063bdf0 && FUN_00491550())
    {
        FUN_00491b60();
        fSize = (float)DAT_005c031c;
        ulX = (unsigned long)((p_stPosition->xX - DAT_007e63c0.xX) / (DAT_007e63d8.xX - DAT_007e63c0.xX) * fSize);
        ulY = (unsigned long)((p_stPosition->xY - DAT_007e63c0.xY) / (DAT_007e63d8.xY - DAT_007e63c0.xY) * fSize);
        if (ulX >= 5 && ulX < DAT_005c031c - 5 && ulY >= 5 && ulY < DAT_005c031c - 5)
            ((signed char *)DAT_007e6400)[ulY * DAT_005c031c + ulX] = (signed char)(GLI_M_fRandom() * 112.0f + 48.0f);
    }
}

void FUN_00491ce0(void)
{
    unsigned long ulX, ulY;

    if (DAT_0063bdf0 && FUN_00491550())
    {
        FUN_00491b60();
        ulX = (unsigned long)(GLI_M_fRandom() * (DAT_005c031c - 1));
        ulY = (unsigned long)(GLI_M_fRandom() * (DAT_005c031c - 1));
        ((signed char *)DAT_007e6400)[ulY * DAT_005c031c + ulX] = (signed char)(GLI_M_fRandom() * 112.0f + 48.0f);
    }
}

void FUN_00491da0(unsigned long ulUnknown1, unsigned long ulUnknown2)
{
    DAT_0063be1c = ulUnknown1;
    DAT_0063be20 = ulUnknown2;
}

void FUN_00491dc0(struct MTH3D_tdstVector_ *p_stPosition, float fRadius, unsigned long ulNbImpulses)
{
    struct MTH3D_tdstVector_ stImpulse;
    float fSqrDist;
    unsigned long i;

    if (DAT_0063bdf0 && fRadius != 0.0f)
    {
        fRadius *= fRadius;
        for (i = 0; i < ulNbImpulses; i++)
        {
            stImpulse.xX = ((rand() * 2.0f) * (1.0f / RAND_MAX) - 1.0f) * fRadius;
            stImpulse.xY = ((rand() * 2.0f) * (1.0f / RAND_MAX) - 1.0f) * fRadius;
            fSqrDist = stImpulse.xX * stImpulse.xX + stImpulse.xY * stImpulse.xY;
            if (fSqrDist > fRadius)
            {
                fSqrDist = 1.0f / (fSqrDist / fRadius);
                stImpulse.xX *= fSqrDist;
                stImpulse.xY *= fSqrDist;
            }
            stImpulse.xX += p_stPosition->xX;
            stImpulse.xY += p_stPosition->xY;
            stImpulse.xZ = p_stPosition->xZ;
            FUN_00491c00(&stImpulse);
        }
    }
}

unsigned long DAT_0063be08 = 0;

static signed char FUN_00491eb0_cClamp(long lValue)
{
    return (signed char)(lValue < -128 ? -128 : lValue > 127 ? 127 : lValue);
}

void FUN_00491eb0(void)
{
    signed char *p_cHeight, *p_cNext;
    unsigned long ulMask, ulTexel, i, ulNb;
    long lUp, lDown, lLeft, lRight, lValue;

    if (!DAT_0063bdf0 || !FUN_00491550())
        return;
    FUN_00491b60();
    if (DAT_0063be1c)
    {
        for (i = 0; i < DAT_0063be20; i++)
            FUN_00491ce0();
    }
    DAT_007e6404 = (signed char *)DAT_007e6404 + DAT_0063be08 * DAT_005c031c * DAT_005c0320;
    DAT_007e6400 = (signed char *)DAT_007e6400 + DAT_0063be08 * DAT_005c031c * DAT_005c0320;
    p_cHeight = DAT_007e6404;
    p_cNext = DAT_007e6400;
    ulMask = 0;
    for (i = DAT_005c031c * DAT_005c031c / 4; i; i >>= 1)
        ulMask |= i;
    ulNb = DAT_005c031c * DAT_005c031c / 16 * 8;
    for (ulTexel = 0; ulTexel < ulNb; ulTexel++)
    {

        i = ulTexel & ~7UL;
        lUp = p_cHeight[((i - DAT_005c031c) & ulMask) + (ulTexel & 7)] >> 1;
        lDown = p_cHeight[((i + DAT_005c031c) & ulMask) + (ulTexel & 7)] >> 1;
        lLeft = p_cHeight[(long)ulTexel - 1] >> 1;
        lRight = p_cHeight[(long)ulTexel + 1] >> 1;
        lValue = FUN_00491eb0_cClamp(lUp + lDown);
        lValue = FUN_00491eb0_cClamp(lValue + lLeft);
        lValue = FUN_00491eb0_cClamp(lValue + lRight);
        lValue = FUN_00491eb0_cClamp(lValue - p_cNext[ulTexel]);
        p_cNext[ulTexel] = FUN_00491eb0_cClamp(lValue - (lValue >> 4));
    }
    FUN_00491bd0();
    DAT_0063be08 ^= 1;
    if (!DAT_0063be08)
        DAT_007e63fc ^= 1;
}

void FUN_00492090(void)
{
    if (FUN_00491550() && DAT_0063be0c[0] != NULL)
    {
        FUN_00491b60();
        if (DAT_0063be24)
        {
            FUN_00491eb0();
            DAT_0063be24 = FALSE;
        }
        GLI_M_vSetRenderState(DAT_007eaf60.ulAlphaBlendEnable, D3DRS_ALPHABLENDENABLE, TRUE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulFogEnable, D3DRS_FOGENABLE, FALSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulLighting, D3DRS_LIGHTING, FALSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulZEnable, D3DRS_ZENABLE, TRUE);
        GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressU, 0, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
        GLI_M_vSetTextureStageState(DAT_007eb020[0].ulAddressV, 0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, DAT_007e63a0);
        GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, 0);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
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
        GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_0063be14, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, DAT_005c0324);
        GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, DAT_0063be18, 0);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, DAT_007e63b0, 0, DAT_007e63a8, 0, DAT_007e63ac);

        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, DAT_007e63a0);
        GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, 1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GLI_M_vSetTextureBlendState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulSrcBlend, D3DRS_SRCBLEND, D3DBLEND_ONE);
        GLI_M_vSetRenderState(DAT_007eaf60.ulDestBlend, D3DRS_DESTBLEND, D3DBLEND_ONE);
        GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, DAT_0063be14, sizeof(struct GLI_tdstSpriteVertex_));
        GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, DAT_005c0324);
        GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, DAT_007e63b0, 0, DAT_007e63a8, 0, DAT_007e63ac);
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_BLENDOP, D3DBLENDOP_ADD);
    }
}

long FUN_00492580(struct GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    struct GLI_tdstMaterial_ *hMaterial = p_stElement->hVisualMaterial;
    BOOL bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (hMaterial->a_stMultiMaterial[i].pst_Texture)
        {
            p_szName = hMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName && *p_szName && strstr(p_szName, "watereffect"))
            {
                bFound = TRUE;
                DAT_007e639c = i;
            }
        }
    }
    return bFound;
}
