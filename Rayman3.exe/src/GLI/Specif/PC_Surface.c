#include "GLI.h"
#include "GAM.h"

typedef enum _D3DFORMAT
{
    D3DFMT_UNKNOWN  = 0,
    D3DFMT_A8R8G8B8 = 21,
    D3DFMT_X8R8G8B8 = 22,
    D3DFMT_R5G6B5   = 23,
    D3DFMT_X1R5G5B5 = 24,
    D3DFMT_D16      = 80,
    D3DFMT_FORCE_DWORD = 0x7fffffff
} D3DFORMAT;
void __cdecl FUN_00475800(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU1, float xU0, float xV1, float xV0, ACP_tdxHandleOfMaterial hMaterial);
ACP_tdxHandleOfMaterial   GLI_g_hBlitMaterial;

long __cdecl FUN_00484ea0(D3DFORMAT eFormat)
{
    if (eFormat == D3DFMT_X1R5G5B5 || eFormat == D3DFMT_R5G6B5)
        return 16;
    if (eFormat == D3DFMT_X8R8G8B8 || eFormat == D3DFMT_A8R8G8B8)
        return 32;
    return 0;
}

void __cdecl FUN_004854f0(struct IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    FUN_00475800(&stViewAttrib, (float)ulLeft, (float)ulRight, (float)ulTop, (float)ulBottom, ulWidth * (1.0f / 512.0f), 0.0f, ulHeight * (1.0f / 512.0f), 0.0f, GLI_g_hBlitMaterial);
}

void __cdecl FUN_00491400(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight)
{
    long lNbPixels;

    for (lNbPixels = lWidth * lHeight; lNbPixels > 0; lNbPixels--)
    {
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst = *p_ucSrc++;
        p_ucDst += 2;
    }
}
