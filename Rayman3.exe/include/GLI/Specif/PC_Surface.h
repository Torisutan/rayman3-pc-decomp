#ifndef __GLI_SPECIF_PC_SURFACE_H__
#define __GLI_SPECIF_PC_SURFACE_H__

#include "GLD/GLD_Pub.h"
#include "GLI/Specif/d3d8.h"

struct GLD_stPixelFormat;
struct IDirect3DTexture8;

extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;

unsigned char FUN_00484f00(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted);
unsigned char *FUN_00484fd0(IDirect3DSurface8 *p_stSurface);
void FUN_00485000(IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer);
void FUN_00485020(IDirect3DSurface8 *p_stSurface, struct GLD_stPixelFormat *p_stPixelFormat);
void FUN_00485180(void);
void FUN_004852f0(void);
unsigned char FUN_00485320(IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP);
void FUN_00485390(IDirect3DTexture8 **pp_stTexture);
void *FUN_004853a0(IDirect3DTexture8 *p_stTexture, long *p_lPitch);
void FUN_004853e0(IDirect3DTexture8 *p_stTexture, void **pp_vBuffer);
void FUN_00485400(IDirect3DTexture8 *p_stTexture, struct GLD_stPixelFormat *p_stPixelFormat);
void FUN_004854f0(struct IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulUnknown);
void FUN_00485800(void);
void FUN_00491400(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
BOOL FUN_004914b0(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
BOOL FUN_004914d0(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
long FUN_00496b90(char cPixelSize, char cNumberOfLod, long lHeight, long lWidth);

#endif
