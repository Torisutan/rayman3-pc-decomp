#include "GLI.h"
#include "TEX.H"
#include "GAM.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/cache.h"

#include "ago.h"

void __cdecl FUN_0046fec0(long lParam1, long lParam2, long lParam3, long lParam4);
void __cdecl FUN_00470b30(HRESULT hr);
struct GLI_tdstTexture_ *__cdecl FUN_00471210(unsigned short uwHeight, unsigned short uwWidth);
void __cdecl TEX_vSetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
IDirect3DSurface8        *GLI_g_p_stRenderDepthStencil;
IDirect3DSurface8        *GLI_g_p_stRenderSurface;
struct GLI_tdstTexture_          *GLI_g_p_stRenderTexture;
void TEX_vSetTextureCyclingMode (struct GLI_tdstTexture_ *_p_stTexture, unsigned char _ucNewCyclingMode );
void TEX_vSetTextureTilingMode (struct GLI_tdstTexture_ *p_stTexture, BOOL bTilingX , BOOL bTilingY );

IDirect3DSurface8        *GLI_g_p_stBackBuffer;
struct GLI_tdstTexture_          *GLI_g_p_stBlitTexture;
extern IDirect3DDevice8  *GLI_g_p_stD3DDevice;
IDirect3DSurface8        *GLI_g_p_stDepthStencil;
extern D3DFORMAT          GLI_g_eAdapterFormat;
extern IDirect3D8        *GLI_g_p_stD3D;
extern unsigned long      GLI_g_ulAdapter;

void __cdecl GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU1, float xU0, float xV1, float xV0, ACP_tdxHandleOfMaterial hMaterial);
ACP_tdxHandleOfMaterial   GLI_g_hBlitMaterial;

long __cdecl FUN_00484ea0(D3DFORMAT eFormat)
{
    if (eFormat == D3DFMT_X1R5G5B5 || eFormat == D3DFMT_R5G6B5)
        return 16;
    if (eFormat == D3DFMT_X8R8G8B8 || eFormat == D3DFMT_A8R8G8B8)
        return 32;
    return 0;
}

void __cdecl FUN_00484ed0(IDirect3DSurface8 *p_stDst, RECT *p_stDstRect, IDirect3DSurface8 *p_stSrc, RECT *p_stSrcRect, unsigned long ulFlags, long lParam1, long lParam2)
{
    D3DXLoadSurfaceFromSurface(p_stDst, NULL, p_stDstRect, p_stSrc, NULL, p_stSrcRect, D3DX_FILTER_LINEAR, 0);
}

unsigned char __cdecl FUN_00484f00(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted)
{
    IDirect3DSurface8 *p_stSurface;
    struct _D3DSURFACE_DESC    stDesc;
    unsigned char      ucBitsPerPixel = 0;
    HRESULT            hr;
    D3DFORMAT          eFormat;

    GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
    if (ucBitsPerPixelWanted == 16)
        eFormat = D3DFMT_R5G6B5;
    else
        eFormat = D3DFMT_A8R8G8B8;
    hr = GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, lWidth, lHeight, eFormat, &p_stSurface);
    if (hr < 0)
        FUN_00470b30(hr);
    hr = p_stSurface->lpVtbl->GetDesc(p_stSurface, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8 || stDesc.Format == D3DFMT_A8R8G8B8)
        ucBitsPerPixel = 32;
    else if (stDesc.Format == D3DFMT_R5G6B5)
        ucBitsPerPixel = 16;
    if (hr == 0 && p_stSurface != NULL)
        *pp_stSurface = p_stSurface;
    else
        *pp_stSurface = NULL;
    return ucBitsPerPixel;
}

void GLI_fn_vFreeSurfaceForBlit(IDirect3DSurface8 **pp_stSurface)
{
    (*pp_stSurface)->lpVtbl->Release(*pp_stSurface);
    *pp_stSurface = NULL;
}

unsigned char *__cdecl FUN_00484fd0(IDirect3DSurface8 *p_stSurface)
{
    struct _D3DLOCKED_RECT stLockedRect;

    if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_NOSYSLOCK | D3DLOCK_NO_DIRTY_UPDATE) < 0)
        return NULL;
    return (unsigned char *)stLockedRect.pBits;
}

void __cdecl FUN_00485000(IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer)
{
    p_stSurface->lpVtbl->UnlockRect(p_stSurface);
    *pp_ucBuffer = NULL;
}

void __cdecl FUN_00485020(IDirect3DSurface8 *p_stSurface, struct GLD_stPixelFormat *p_stPixelFormat)
{
    struct _D3DSURFACE_DESC stDesc;

    p_stSurface->lpVtbl->GetDesc(p_stSurface, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8)
    {
        p_stPixelFormat->bAlpha = TRUE;
        p_stPixelFormat->lPixelNbBits = 32;
        p_stPixelFormat->ulPixelMask = 0xFFFFFFFF;
        p_stPixelFormat->lPixelNbBytes = 4;
        p_stPixelFormat->lRedNbBits = 8;
        p_stPixelFormat->lRedShift = 16;
        p_stPixelFormat->ulRedMask = 0x00FF0000;
        p_stPixelFormat->lGreenNbBits = 8;
        p_stPixelFormat->lGreenShift = 8;
        p_stPixelFormat->ulGreenMask = 0x0000FF00;
        p_stPixelFormat->lBlueNbBits = 8;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x000000FF;
        p_stPixelFormat->lAlphaNbBits = 8;
        p_stPixelFormat->lAlphaShift = 24;
        p_stPixelFormat->ulAlphaMask = 0xFF000000;
    }
    else if (stDesc.Format == D3DFMT_R5G6B5)
    {
        p_stPixelFormat->bAlpha = FALSE;
        p_stPixelFormat->lPixelNbBits = 16;
        p_stPixelFormat->ulPixelMask = 0xFFFF;
        p_stPixelFormat->lPixelNbBytes = 2;
        p_stPixelFormat->lRedNbBits = 5;
        p_stPixelFormat->lRedShift = 11;
        p_stPixelFormat->ulRedMask = 0xF800;
        p_stPixelFormat->lGreenNbBits = 6;
        p_stPixelFormat->lGreenShift = 5;
        p_stPixelFormat->ulGreenMask = 0xF7E0;
        p_stPixelFormat->lBlueNbBits = 5;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x1F;
        p_stPixelFormat->lAlphaNbBits = 0;
        p_stPixelFormat->lAlphaShift = 0;
        p_stPixelFormat->ulAlphaMask = 0;
    }
}

void __cdecl GLI_fn_vBlitSurfaceForBlitInBackBuffer(IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam)
{
    RECT stSrcRect;
    RECT stDstRect;

    stSrcRect.left = 0;
    stSrcRect.top = 0;
    stSrcRect.right = lWidth;
    stSrcRect.bottom = lHeight;
    stDstRect.left = lLeft;
    stDstRect.top = lTop;
    stDstRect.right = lRight;
    stDstRect.bottom = lBottom;
    FUN_00484ed0(GLI_g_p_stBackBuffer, &stDstRect, p_stSurface, &stSrcRect, 0x8000000, 0, lParam);
}

void __cdecl FUN_00485180(void)
{
    IDirect3DTexture8 *p_stTexture;
    struct GEO_tdstColor_      stColor = { 1.0f, 1.0f, 1.0f, 1.0f };
    struct _D3DSURFACE_DESC    stDesc;

    if (GLI_g_p_stBlitTexture == NULL || GLI_g_p_stBlitTexture->p_stSpecParam == NULL)
    {
        GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
        D3DXCreateTexture(GLI_g_p_stD3DDevice, 512, 512, 1, 0, stDesc.Format, D3DPOOL_MANAGED, &p_stTexture);
        if (GLI_g_p_stBlitTexture == NULL)
        {
            GLI_xCreateTexture(&GLI_g_p_stBlitTexture);
            TEX_vSetTextureCyclingMode(GLI_g_p_stBlitTexture, 0);
            TEX_vSetTextureQualityLevel(GLI_g_p_stBlitTexture, TEX_C_QHIGH);
            TEX_vSetTextureTilingMode(GLI_g_p_stBlitTexture, FALSE, FALSE);
            strcpy(GLI_g_p_stBlitTexture->szFileName, "BlitTexture");
            GLI_g_p_stBlitTexture->lNumberOfLod = 1;
            GLI_g_p_stBlitTexture->uwWidth = 512;
            GLI_g_p_stBlitTexture->uwRealWidth = 512;
            GLI_g_p_stBlitTexture->uwHeight = 512;
            GLI_g_p_stBlitTexture->uwRealHeight = 512;
            GLI_xCreateMaterial(&GLI_g_hBlitMaterial);
            GLI_xSetMaterialType(GLI_g_hBlitMaterial, 0xFFFFFFF7);
            GLI_xSetMaterialTexture(GLI_g_hBlitMaterial, GLI_g_p_stBlitTexture);
            GLI_Material_fn_lSetTextureOp(GLI_g_hBlitMaterial, 0, 2);
            GLI_xSetMaterialAmbientCoef(GLI_g_hBlitMaterial, &stColor);
        }
        GLI_g_p_stBlitTexture->p_stSpecParam = p_stTexture;
        GLI_g_p_stBlitTexture->ucIsLoaded = 1;
    }
}

void __cdecl FUN_004852f0(void)
{
    IDirect3DTexture8 *p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stBlitTexture->p_stSpecParam;

    p_stTexture->lpVtbl->Release(p_stTexture);
    GLI_g_p_stBlitTexture->p_stSpecParam = NULL;
    GLI_g_p_stBlitTexture->ucIsLoaded = 0;
}

unsigned char __cdecl FUN_00485320(IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP)
{
    struct _D3DSURFACE_DESC stDesc;
    unsigned char   ucBitsPerPixel = 0;

    if (ulWidth > 512 || ulHeight > 512)
        return 0;
    *pp_stTexture = (IDirect3DTexture8 *)GLI_g_p_stBlitTexture->p_stSpecParam;
    ((IDirect3DTexture8 *)GLI_g_p_stBlitTexture->p_stSpecParam)->lpVtbl->GetLevelDesc((IDirect3DTexture8 *)GLI_g_p_stBlitTexture->p_stSpecParam, 0, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8 || stDesc.Format == D3DFMT_A8R8G8B8)
        ucBitsPerPixel = 32;
    else if (stDesc.Format == D3DFMT_R5G6B5)
        ucBitsPerPixel = 16;
    return ucBitsPerPixel;
}

void __cdecl FUN_00485390(IDirect3DTexture8 **pp_stTexture)
{
    *pp_stTexture = NULL;
}

void *__cdecl FUN_004853a0(IDirect3DTexture8 *p_stTexture, long *p_lPitch)
{
    struct _D3DLOCKED_RECT stLockedRect;

    if (p_stTexture->lpVtbl->LockRect(p_stTexture, 0, &stLockedRect, NULL, 0) < 0)
        return NULL;
    *p_lPitch = stLockedRect.Pitch;
    return stLockedRect.pBits;
}

void __cdecl FUN_004853e0(IDirect3DTexture8 *p_stTexture, void **pp_vBuffer)
{
    p_stTexture->lpVtbl->UnlockRect(p_stTexture, 0);
    *pp_vBuffer = NULL;
}

void __cdecl FUN_00485400(IDirect3DTexture8 *p_stTexture, struct GLD_stPixelFormat *p_stPixelFormat)
{
    struct _D3DSURFACE_DESC stDesc;

    p_stTexture->lpVtbl->GetLevelDesc(p_stTexture, 0, &stDesc);
    if (stDesc.Format == D3DFMT_X8R8G8B8)
    {
        p_stPixelFormat->bAlpha = TRUE;
        p_stPixelFormat->lPixelNbBits = 32;
        p_stPixelFormat->ulPixelMask = 0xFFFFFFFF;
        p_stPixelFormat->lPixelNbBytes = 4;
        p_stPixelFormat->lRedNbBits = 8;
        p_stPixelFormat->lRedShift = 16;
        p_stPixelFormat->ulRedMask = 0x00FF0000;
        p_stPixelFormat->lGreenNbBits = 8;
        p_stPixelFormat->lGreenShift = 8;
        p_stPixelFormat->ulGreenMask = 0x0000FF00;
        p_stPixelFormat->lBlueNbBits = 8;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x000000FF;
        p_stPixelFormat->lAlphaNbBits = 8;
        p_stPixelFormat->lAlphaShift = 24;
        p_stPixelFormat->ulAlphaMask = 0xFF000000;
    }
    else if (stDesc.Format == D3DFMT_R5G6B5)
    {
        p_stPixelFormat->bAlpha = FALSE;
        p_stPixelFormat->lPixelNbBits = 16;
        p_stPixelFormat->ulPixelMask = 0xFFFF;
        p_stPixelFormat->lPixelNbBytes = 2;
        p_stPixelFormat->lRedNbBits = 5;
        p_stPixelFormat->lRedShift = 11;
        p_stPixelFormat->ulRedMask = 0xF800;
        p_stPixelFormat->lGreenNbBits = 6;
        p_stPixelFormat->lGreenShift = 5;
        p_stPixelFormat->ulGreenMask = 0xF7E0;
        p_stPixelFormat->lBlueNbBits = 5;
        p_stPixelFormat->lBlueShift = 0;
        p_stPixelFormat->ulBlueMask = 0x1F;
        p_stPixelFormat->lAlphaNbBits = 0;
        p_stPixelFormat->lAlphaShift = 0;
        p_stPixelFormat->ulAlphaMask = 0;
    }
}

void __cdecl FUN_004854f0(struct IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulUnknown)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GLI_vDraw2DSpriteWithUVWithOptimization(&stViewAttrib, (float)ulLeft, (float)ulRight, (float)ulTop, (float)ulBottom, ulWidth * (1.0f / 512.0f), 0.0f, ulHeight * (1.0f / 512.0f), 0.0f, GLI_g_hBlitMaterial);
}

void __cdecl FUN_004855c0(void)
{
    IDirect3DTexture8 *p_stTexture = NULL;
    struct _D3DSURFACE_DESC    stDesc;
    char               szError[512];
    HRESULT            hr;

    if (GLI_g_p_stRenderTexture == NULL || GLI_g_p_stRenderTexture->p_stSpecParam == NULL)
    {
        GLI_g_p_stBackBuffer->lpVtbl->GetDesc(GLI_g_p_stBackBuffer, &stDesc);
        hr = D3DXCreateTexture(GLI_g_p_stD3DDevice, 512, 512, 1, D3DUSAGE_RENDERTARGET, stDesc.Format, D3DPOOL_DEFAULT, &p_stTexture);
        if (hr < 0)
        {
            hr = D3DXCreateTexture(GLI_g_p_stD3DDevice, 512, 512, 1, 0, stDesc.Format, D3DPOOL_DEFAULT, &p_stTexture);
            if (hr < 0)
            {
                D3DXGetErrorStringA(hr, szError, sizeof(szError));
                printf("%s\n", szError);
                return;
            }
        }
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateDepthStencilSurface(GLI_g_p_stD3DDevice, 512, 512, D3DFMT_D16, 0, &GLI_g_p_stRenderDepthStencil);
        if (hr < 0)
        {
            FUN_00470b30(hr);
            return;
        }
        if (GLI_g_p_stRenderTexture == NULL)
        {
            GLI_g_p_stRenderTexture = FUN_00471210(512, 512);
            TEX_vSetTextureCyclingMode(GLI_g_p_stRenderTexture, 0);
            TEX_vSetTextureQualityLevel(GLI_g_p_stRenderTexture, TEX_C_QHIGH);
            TEX_vSetTextureTilingMode(GLI_g_p_stRenderTexture, FALSE, FALSE);
            strcpy(GLI_g_p_stRenderTexture->szFileName, "RenderingTexture");
            GLI_g_p_stRenderTexture->lNumberOfLod = 1;
        }
        GLI_g_p_stRenderTexture->p_stSpecParam = p_stTexture;
        GLI_g_p_stRenderTexture->ucIsLoaded = 1;
        p_stTexture->lpVtbl->GetSurfaceLevel(p_stTexture, 0, &GLI_g_p_stRenderSurface);
    }
    GLI_g_p_stD3DDevice->lpVtbl->GetDepthStencilSurface(GLI_g_p_stD3DDevice, &GLI_g_p_stDepthStencil);
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderTarget(GLI_g_p_stD3DDevice, GLI_g_p_stRenderSurface, GLI_g_p_stRenderDepthStencil);
    FUN_0046fec0(0, 0, 0, 0);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

void __cdecl FUN_004857b0(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderTarget(GLI_g_p_stD3DDevice, GLI_g_p_stBackBuffer, GLI_g_p_stDepthStencil);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

struct GLI_tdstTexture_ *__cdecl FUN_004857f0(void)
{
    return GLI_g_p_stRenderTexture;
}

void __cdecl FUN_00485800(void)
{
    if (GLI_g_p_stRenderDepthStencil != NULL)
    {
        GLI_g_p_stRenderDepthStencil->lpVtbl->Release(GLI_g_p_stRenderDepthStencil);
        GLI_g_p_stRenderDepthStencil = NULL;
    }
    if (GLI_g_p_stRenderSurface != NULL)
    {
        GLI_g_p_stRenderSurface->lpVtbl->Release(GLI_g_p_stRenderSurface);
        GLI_g_p_stRenderSurface = NULL;
    }
    if (GLI_g_p_stRenderTexture != NULL)
    {
        IDirect3DTexture8 *p_stTexture = (IDirect3DTexture8 *)GLI_g_p_stRenderTexture->p_stSpecParam;

        if (p_stTexture != NULL)
        {
            p_stTexture->lpVtbl->Release(p_stTexture);
        }
        fn_h_TmpStateFree(GLI_g_p_stRenderTexture);
        GLI_g_p_stRenderTexture = NULL;
    }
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

BOOL FUN_004914b0(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return FUN_00470690(ulWidth, ulHeight, p_ucBuffer);
}

BOOL FUN_004914d0(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return FUN_00470820(ulWidth, ulHeight, p_ucBuffer);
}

BOOL __cdecl FUN_00496b60(D3DFORMAT eFormat)
{
    return GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, GLI_g_eAdapterFormat, 0, D3DRTYPE_TEXTURE, eFormat) == 0;
}

long FUN_00496b90(char cPixelSize, char cNumberOfLod, long lHeight, long lWidth)
{
    long lSize = 0;
    char i;

    for (i = 0; i < cNumberOfLod; i++)
    {
        lSize += cPixelSize * lHeight * lWidth;
        if (lHeight > 1)
            lHeight /= 2;
        if (lHeight > 1)
            lWidth /= 2;
    }
    return lSize;
}
