#include <string.h>
#include "GLI.h"
#include "GEO.h"
#include "HMU.h"
#include "GAM.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/mater_st.h"
#include <stdlib.h>

extern struct MTH3D_tdstVector_ DAT_007e63c0;
extern struct MTH3D_tdstVector_ DAT_007e63d8;
BOOL FUN_00491550(void);
#define GLI_M_fRandom() (rand() * (1.0f / RAND_MAX))

BOOL                      DAT_0063bdf0;
BOOL                      DAT_0063bdf4;
BOOL                      DAT_0063bdf8;
BOOL                      DAT_0063bdfc;
signed char              *DAT_0063be00;
signed char              *DAT_0063be04;
IDirect3DTexture8        *DAT_0063be0c[2];
IDirect3DTexture8        *DAT_0063be14;
unsigned long             DAT_0063be1c;
unsigned long             DAT_0063be20;
unsigned long             DAT_007e639c;
IDirect3DTexture8        *DAT_007e63a0;
IDirect3DTexture8        *DAT_007e63a4;
long                      DAT_007e63fc;
void                     *DAT_007e6400;
void                     *DAT_007e6404;
unsigned long             DAT_005c031c = 256;
unsigned long             DAT_005c0320 = 127;

void FUN_00491da0(unsigned long ulUnknown1, unsigned long ulUnknown2);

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
