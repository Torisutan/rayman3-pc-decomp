#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "GLI.h"
#include "GEO.h"
#include "GAM.h"
#include "HMU.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/textu_st.h"

#include "ago.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_HeatFx.h"

BOOL                      DAT_0063be8c;
BOOL                      DAT_0063be90;
BOOL                      DAT_0063be94;
IDirect3DTexture8        *DAT_0063be98;
PALETTEENTRY             *DAT_0063be9c;
unsigned long             DAT_0063bea0;
unsigned long             DAT_0063bea4;
signed char              *DAT_0063bea8;
unsigned long             DAT_0063beac;
unsigned long             DAT_0063be88;
unsigned long             DAT_007e3a80;
unsigned long             DAT_007e3a84;
signed char              *DAT_007e3a88;
unsigned long             DAT_005c0514 = 32;

void FUN_0049a150(void);

void FUN_00499fd0(unsigned long ulSize)
{
    DAT_005c0514 = ulSize / 4;
}

BOOL FUN_00499fe0(D3DCAPS8 *p_stCaps)
{
    if (!DAT_0063be8c && p_stCaps != NULL)
    {
        DAT_0063be90 = p_stCaps->TextureOpCaps & D3DTEXOPCAPS_DISABLE;
        DAT_0063be8c = TRUE;
    }
    return DAT_0063be90;
}

BOOL FUN_0049a010(unsigned long ulParam)
{
    long i;
    long lColor;

    if (!DAT_0063be94)
    {
        DAT_007e3a84 = ulParam;
        DAT_0063bea4 = (long)(g_stEngineStructure.stEngineTimer.xFrameLength * 1000.0f) * 3;
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, DAT_005c0514, DAT_005c0514, 1, 0, D3DFMT_P8, D3DPOOL_MANAGED, &DAT_0063be98)))
            return FALSE;
        DAT_0063bea8 = (signed char *)HMU_fn_p_vMalloc(DAT_005c0514 * DAT_005c0514, 1);
        FUN_0049a150();
        DAT_0063be9c = (PALETTEENTRY *)HMU_fn_p_vMalloc(256 * sizeof(PALETTEENTRY), 1);
        for (i = 0; i < 127; i++)
        {
            lColor = i * 2;
            DAT_0063be9c[i].peRed = (BYTE)lColor;
            DAT_0063be9c[i].peGreen = (BYTE)lColor;
            DAT_0063be9c[i].peBlue = (BYTE)lColor;
            DAT_0063be9c[i].peFlags = (BYTE)lColor;
        }
        for (i = 127; i < 256; i++)
        {
            lColor = (255 - i) * 2;
            DAT_0063be9c[i].peRed = (BYTE)lColor;
            DAT_0063be9c[i].peGreen = (BYTE)lColor;
            DAT_0063be9c[i].peBlue = (BYTE)lColor;
            DAT_0063be9c[i].peFlags = (BYTE)lColor;
        }
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, 2, DAT_0063be9c)))
        {
            FUN_0049a250();
            return FALSE;
        }
        DAT_007e3a80 = 0;
        DAT_0063be94 = TRUE;
    }
    return TRUE;
}

void FUN_0049a150(void)
{
    struct _D3DLOCKED_RECT stRect;
    unsigned long  i;
    HRESULT        hr;

    hr = DAT_0063be98->lpVtbl->LockRect(DAT_0063be98, 0, &stRect, NULL, 0);
    if (SUCCEEDED(hr))
    {
        DAT_007e3a88 = (signed char *)stRect.pBits;
        for (i = 0; i < DAT_005c0514 * DAT_005c0514; i++)
            DAT_007e3a88[i] = (signed char)FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
        hr = DAT_0063be98->lpVtbl->UnlockRect(DAT_0063be98, 0);
    }
    if (FAILED(hr))
    {
        FUN_0049a250();
        return;
    }
    DAT_007e3a88 = NULL;
    for (i = 0; i < DAT_005c0514 * DAT_005c0514; i++)
        DAT_0063bea8[i] = (FLOAT_RANGED_RANDOM(-1.0f, 1.0f) > 0.0f) ? 1 : -1;
}

void FUN_0049a250(void)
{
    if (DAT_0063bea8 != NULL)
    {
        HMU_fn_vFree((void **)&DAT_0063bea8, 1);
        DAT_0063bea8 = NULL;
    }
    if (DAT_0063be9c != NULL)
    {
        HMU_fn_vFree((void **)&DAT_0063be9c, 1);
        DAT_0063be9c = NULL;
    }
    if (DAT_0063be98 != NULL)
    {
        DAT_0063be98->lpVtbl->Release(DAT_0063be98);
        DAT_0063be98 = NULL;
    }
    DAT_0063be94 = FALSE;
    DAT_0063be88 = 0;
    DAT_0063bea0 = 0;
}

BOOL FUN_0049a2c0(void)
{
    struct _D3DLOCKED_RECT stRect;

    if (DAT_007e3a88 == NULL && DAT_0063be98 != NULL)
    {
        DAT_0063be98->lpVtbl->LockRect(DAT_0063be98, 0, &stRect, NULL, 0);
        DAT_007e3a88 = (signed char *)stRect.pBits;
        return TRUE;
    }
    return FALSE;
}

void FUN_0049a300(void)
{
    DAT_0063be98->lpVtbl->UnlockRect(DAT_0063be98, 0);
    DAT_007e3a88 = NULL;
}

void FUN_0049a320(void)
{
    signed char   *p_cTexel;
    signed char   *p_cStep;
    signed char    cStep;
    signed char    cTexel;
    unsigned long  i;
    unsigned long  ulTime;

    if (FUN_0049a2c0())
    {
        ulTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        if (!DAT_0063bea0 || DAT_0063bea0 > ulTime)
            DAT_0063bea0 = ulTime;
        while (DAT_0063bea0 < g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
        {
            DAT_0063beac++;
            p_cStep = DAT_0063bea8;
            p_cTexel = DAT_007e3a88;
            for (i = DAT_005c0514 * DAT_005c0514; i != 0; i--)
            {
                cTexel = *p_cTexel;
                cStep = *p_cStep;
                if (cTexel == cStep * 10)
                {
                    cStep = -cStep;
                    *p_cStep = cStep;
                }
                *p_cTexel = cStep + cTexel;
                p_cTexel++;
                p_cStep++;
            }
            DAT_0063bea0 += DAT_0063bea4;
        }
        FUN_0049a300();
    }
}

long FUN_0049a3d0(struct GEO_tdstElementIndexedTriangles_* p_stElement)
{
    struct GLI_tdstMaterial_* p_stMaterial = p_stElement->hVisualMaterial;
    long bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && (strstr(p_szName, "_heatfx") != NULL || strstr(p_szName, "_HEATFX") != NULL))
            {
                DAT_007e3a80 = i;
                bFound = TRUE;
                break;
            }
        }
    }
    return bFound;
}

void FUN_0049a440(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, 2);
    GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, DAT_0063be98);
}
