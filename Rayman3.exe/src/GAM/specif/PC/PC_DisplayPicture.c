#include "GLI.h"
#include "GAM.h"
#include "MTH.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/PixFmt.h"
#include "FIL/Specif/PC_Pict.h"
#include "HMU.h"
#include "TMP.h"

void FUN_0049e1b0(int NumeroVp, int Num, MTH_tdxReal *V1, MTH_tdxReal *V2, long p_vSurface, unsigned long ulWidth, unsigned long ulHeight);
void FUN_0055d140(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055ccc0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c960(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c280(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055bd70(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055af10(struct FIL_tdstGF_ *p_stGF);
unsigned char FUN_00484f00(IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted);
unsigned char *FUN_00484fd0(IDirect3DSurface8 *p_stSurface);
void FUN_00485000(IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer);
void FUN_00485020(IDirect3DSurface8 *p_stSurface, struct GLD_stPixelFormat *p_stPixelFormat);
void GLI_fn_vFreeSurfaceForBlit(IDirect3DSurface8 **pp_stSurface);
void FUN_00491400(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
void GLD_vBitmapConvert24bTo16bPixelFormat(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
void GLD_vSetDefinedPixelFormat(struct GLD_stPixelFormat *p_stPixelFormat, short xFormatNumber);
void GLD_vBitmapConvert16bPixelFormat(struct GLD_stPixelFormat *p_stDst, struct GLD_stPixelFormat *p_stSrc, unsigned char *p_ucBitMap, long lSize);

unsigned char GAM_fn_bLoadBitmapForAGO(int lNum, char *p_szPicture, unsigned char ucType, int lViewport, struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stSize)
{
    char *p_szPath;
    char *p_szFileName;
    char szFileName[260];
    struct FIL_tdstGF_ stGF;
    struct GLD_stPixelFormat stSurfaceFormat;
    struct GLD_stPixelFormat stFormat;
    IDirect3DSurface8 *p_stSurface;
    unsigned char *p_ucBitMap = NULL;
    unsigned char *p_ucBuffer;
    unsigned char ucBitsPerPixel;
    unsigned char ucSurfaceBitsPerPixel;
    unsigned long ulWidth;
    unsigned long i;

    if (ucType == 2)
    {
        FUN_0049e1b0(0, lNum, &p_stPosition->xX, &p_stSize->xX, 0, 0, 0);
        return 1;
    }
    if (ucType == 1)
    {
        p_szPath = p_szPicture;
        p_szFileName = NULL;
    }
    else
    {
        strcpy(szFileName, p_szPicture);
        p_szPath = NULL;
        p_szFileName = szFileName;
    }

    FUN_0055d140(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0055ccc0(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0055c960(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0055c280(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FUN_0055bd70(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        return 0;

    ucBitsPerPixel = stGF.ucBytesPerPixel * 8;
    ulWidth = stGF.ulWidth + (stGF.ulWidth & 1);
    if (ulWidth != stGF.ulWidth)
    {
        p_ucBitMap = TMP_M_p_Malloc(stGF.ucBytesPerPixel * stGF.ulHeight * ulWidth);
        for (i = 0; i < stGF.ulHeight; i++)
        {
            memcpy(p_ucBitMap + stGF.ucBytesPerPixel * i * ulWidth, stGF.p_ucBitMap + stGF.ucBytesPerPixel * i * stGF.ulWidth, ucBitsPerPixel * stGF.ulWidth / 8);
            memset(p_ucBitMap + (i * ulWidth + stGF.ulWidth) * stGF.ucBytesPerPixel, 0, (ulWidth - stGF.ulWidth) * stGF.ucBytesPerPixel);
        }
    }
    else
        p_ucBitMap = stGF.p_ucBitMap;

    ucSurfaceBitsPerPixel = FUN_00484f00(&p_stSurface, ulWidth, stGF.ulHeight, ucBitsPerPixel);
    p_ucBuffer = FUN_00484fd0(p_stSurface);
    if (ucSurfaceBitsPerPixel == ucBitsPerPixel)
        memcpy(p_ucBuffer, p_ucBitMap, ucSurfaceBitsPerPixel * stGF.ulHeight * ulWidth / 8);
    else if (ucSurfaceBitsPerPixel == 32 && ucBitsPerPixel == 24)
        FUN_00491400(p_ucBuffer, p_ucBitMap, ulWidth, stGF.ulHeight);
    else if (ucSurfaceBitsPerPixel == 16 && ucBitsPerPixel == 24)
    {
        GLD_vBitmapConvert24bTo16bPixelFormat(p_ucBuffer, p_ucBitMap, ulWidth, stGF.ulHeight);
        GLD_vSetDefinedPixelFormat(&stFormat, 12);
        FUN_00485020(p_stSurface, &stSurfaceFormat);
        GLD_vBitmapConvert16bPixelFormat(&stSurfaceFormat, &stFormat, p_ucBuffer, stGF.ulHeight * ulWidth * 2);
    }
    else
    {
        if (p_ucBitMap != stGF.p_ucBitMap && p_ucBitMap != NULL)
            TMP_M_Free(p_ucBitMap);
        FUN_0055af10(&stGF);
        GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
        return 0;
    }

    FUN_00485000(p_stSurface, &p_ucBuffer);
    FUN_0049e1b0(lViewport, lNum, &p_stPosition->xX, &p_stSize->xX, (long)p_stSurface, ulWidth, stGF.ulHeight);
    FUN_0055af10(&stGF);
    return 1;
}
