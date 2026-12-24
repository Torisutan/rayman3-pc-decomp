#include "GLI.h"
#include "GLD.h"
#include "GAM.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/DispMode.h"

GLI_tdstDisplayMode      GLI_g_stDisplayMode;
unsigned long            GLI_g_ulFadeCurrentFrameOut;
unsigned long            GLI_g_ulFadeNumberOfFrameOut;
unsigned long            GLI_g_ulFadeCurrentFrameIn;
unsigned long            GLI_g_ulFadeNumberOfFrameIn;

extern struct GLI_tdstMaterial_ *GLI_g_hShadowMaterial;
extern IDirect3D8       *GLI_g_p_stD3D;
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;
extern HWND              GLI_g_hWindow;
extern HANDLE            DAT_007d83a8;

short fn_hGetGLDDevice(long lDevice);
void FUN_00401180(void);
void FUN_00402560(void);
void FUN_00477cb0(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor);
void FUN_00484ed0(IDirect3DSurface8 *p_stDst, RECT *p_stDstRect, IDirect3DSurface8 *p_stSrc, RECT *p_stSrcRect, unsigned long ulFlags, long lParam1, long lParam2);
unsigned char FUN_00484f00(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted);
void GLI_fn_vFreeSurfaceForBlit(IDirect3DSurface8 **pp_stSurface);
void GLI_fn_vBlitSurfaceForBlitInBackBuffer(IDirect3DSurface8 *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam);
void GLD_bFlipDeviceWithSynchro(short _hDevice, unsigned char _ucSynchro);

void FUN_0047bce0(unsigned long ulNumberOfFrame);
void FUN_0047bd00(void);
void FUN_0047c000(void);

long GLI_fn_lIsFullScreenMode(void)
{
    return GLI_g_stDisplayMode.bFullScreen;
}

long GLI_fn_lDisplayModeWidth(void)
{
    return GLI_g_stDisplayMode.lWidth;
}

long GLI_fn_lDisplayModeHeight(void)
{
    return GLI_g_stDisplayMode.lHeight;
}

long GLI_fn_lDisplayModeBPP(void)
{
    return GLI_g_stDisplayMode.lBitsPerPixel;
}

void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame)
{
    struct GLD_stPixelFormat stPixelFormat;
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    struct _D3DDISPLAYMODE stMode;
    RECT stSource;
    RECT stDest;
    IDirect3DSurface8 *p_stSurface;

    if (fn_bIsEngineInPause())
        return;
    FUN_0047bce0(ulNumberOfFrame);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stDest.left = 0;
    stDest.top = 0;
    stDest.right = stViewAttrib.dwWidth;
    stDest.bottom = stViewAttrib.dwHeight;
    GLD_bGetPixelFormatOfDevice(&stPixelFormat, 0, 0);
    WaitForSingleObject(DAT_007d83a8, INFINITE);
    if (!GLI_g_stDisplayMode.bFullScreen)
    {
        GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, 0, &stMode);
        FUN_00484f00(&p_stSurface, stMode.Width, stMode.Height, 32);
        GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface);
        GetWindowRect(GLI_g_hWindow, &stSource);
    }
    else
    {
        stSource = stDest;
        FUN_00484f00(&p_stSurface, stDest.right - stDest.left, stDest.bottom - stDest.top, 32);
        GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface);
    }
    while (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        FUN_00402560();
        FUN_00401180();
        if (fn_bIsEngineInPause())
        {
            GLI_g_ulFadeCurrentFrameOut = GLI_g_ulFadeNumberOfFrameOut;
            break;
        }
        FUN_00484ed0(GLI_g_p_stBackBuffer, &stDest, p_stSurface, &stSource, 0, 0, 0);
        FUN_0047bd00();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
    ReleaseSemaphore(DAT_007d83a8, 1, NULL);
}

void FUN_0047bce0(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameOut = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameOut = 0;
}

void FUN_0047bd00(void)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_g_ulFadeCurrentFrameOut++;
        if (fn_bIsEngineInPause())
            return;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        if (GLI_g_ulFadeCurrentFrameOut == GLI_g_ulFadeNumberOfFrameOut)
        {
            FUN_00477cb0(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, 0xFF000000);
            GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
            FUN_00477cb0(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, 0xFF000000);
        }
        else
            FUN_00477cb0(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, ((GLI_g_ulFadeCurrentFrameOut * 255) / GLI_g_ulFadeNumberOfFrameOut) << 24);
    }
}

void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    struct GLD_stPixelFormat stPixelFormat;
    IDirect3DSurface8 *p_stBackBuffer;
    RECT stRect;
    IDirect3DSurface8 *p_stSurface;

    if (fn_bIsEngineInPause())
        return;
    GLI_fn_vInitInstantFadeIn(ulNumberOfFrame);
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
    WaitForSingleObject(DAT_007d83a8, INFINITE);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stRect.left = 0;
    stRect.top = 0;
    stRect.right = stViewAttrib.dwWidth;
    stRect.bottom = stViewAttrib.dwHeight;
    GLD_bGetPixelFormatOfDevice(&stPixelFormat, 0, 0);
    FUN_00484f00(&p_stSurface, stRect.right - stRect.left, stRect.bottom - stRect.top, (unsigned char)stPixelFormat.lPixelNbBits);
    GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &p_stBackBuffer);
    D3DXLoadSurfaceFromSurface(p_stSurface, NULL, &stRect, p_stBackBuffer, NULL, &stRect, D3DX_FILTER_LINEAR, 0);
    p_stBackBuffer->lpVtbl->Release(p_stBackBuffer);
    while (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        FUN_00402560();
        FUN_00401180();
        if (fn_bIsEngineInPause())
        {
            GLI_g_ulFadeCurrentFrameIn = GLI_g_ulFadeNumberOfFrameIn;
            break;
        }
        GLI_fn_vBlitSurfaceForBlitInBackBuffer(p_stSurface, stRect.right - stRect.left, stRect.bottom - stRect.top, stRect.left, stRect.top, stRect.right, stRect.bottom, 0);
        FUN_0047c000();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
    ReleaseSemaphore(DAT_007d83a8, 1, NULL);
}

void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameIn = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameIn = 0;
}

void FUN_0047c000(void)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    if (fn_bLevelHadTransitionMemory() && fn_bLevelHasTransitionMemory())
    {
        GLI_g_ulFadeCurrentFrameIn++;
        return;
    }
    if (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_g_ulFadeCurrentFrameIn++;
        if (fn_bIsEngineInPause())
            return;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        FUN_00477cb0(0.0f, (float)stViewAttrib.dwWidth, 0.0f, (float)stViewAttrib.dwHeight, GLI_g_hShadowMaterial, ((GLI_g_ulFadeNumberOfFrameIn * 255 - GLI_g_ulFadeCurrentFrameIn * 255) / GLI_g_ulFadeNumberOfFrameIn) << 24);
    }
}
