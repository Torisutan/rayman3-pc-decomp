#include <stdio.h>
#include <stddef.h>
#include "GAM.h"

#include "ERM.h"
#include "FIL/Specif/PC_Pict.h"
#include "GLI/PixFmt.h"
#include "cdapfn.h"

#include "GLD.h"
#include "GLI.h"

BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);
void __cdecl VIG_fn_vDisplayVignette(unsigned char bFade);

char *FUN_004fb290(char *p_szString, char *p_szSearched);

void __cdecl VIG_fn_vLoadBMPVignette(char *p_szName);

CDAPFN_DECLARE_GLOBAL(VIG_fn_vAddBarToVignette);
CDAPFN_DECLARE_GLOBAL(VIG_fn_vLoadBMPVignette);

extern unsigned char DAT_005c4b0c;

void __cdecl VIG_fn_vFreeVignette(void);

extern char g_szCDRomPath[];

#define GAM_PC_M_bReleaseDrawSemaphore(hSemaphore) ReleaseSemaphore((hSemaphore), 1, 0)
#define GAM_PC_M_ulWaitDrawSemaphore(hSemaphore)   WaitForSingleObject((hSemaphore), 0xFFFFFFFF)

struct FIL_tdstConcatFile_
{
    FILE *p_stFile;

    unsigned long ulNumberOfPath;
    unsigned long ulNumberOfFile;
    unsigned char bUseXorCode;
    unsigned char bUseCheckSum;

    unsigned char ucPathXorCode;
    unsigned char ucPathCheckSum;
    char **d_szPathList;

    struct FIL_tdstConcatFileElement_ *d_stConcatFileElement;
};
static struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile;
struct FIL_tdstConcatFile_* FIL_fn_vOpenConcatFile(char *p_szFilename);
void FIL_fn_vCloseConcatFile(struct FIL_tdstConcatFile_* *hConcatFile);

void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c280(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c960(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055ccc0(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055d140(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055af10(struct FIL_tdstGF_ *p_stGF);

unsigned char FUN_00484f00(struct IDirect3DSurface8 **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted);
unsigned char *FUN_00484fd0(struct IDirect3DSurface8 *p_stSurface);
void FUN_00485000(struct IDirect3DSurface8 *p_stSurface, unsigned char **pp_ucBuffer);
void FUN_00485020(struct IDirect3DSurface8 *p_stSurface, struct GLD_stPixelFormat *p_stPixelFormat);
void FUN_00491400(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);

char *FUN_004fb290(char *p_szString, char *p_szSearched);
void __cdecl VIG_fn_vDisplayVignette(unsigned char bFade);
struct GLI_PC_stProgressUi
{
    char                szName[0x208];
    unsigned char       ucBitsPerPixel;
    struct IDirect3DSurface8 *p_stSurface;
    unsigned char      *p_ucBuffer;
    long                lBufferDimC;
    long                lBufferDim8;
    unsigned char       ucProgressBarEnabled;
    unsigned long       ulProgressBarDivisor;
    unsigned long       ulProgressBarAccum;
    unsigned long       ulProgressBarLastPos;
    unsigned long       ulProgressBarCurPos;
    unsigned long       ulBarXStart;
    unsigned long       ulBarYStart;
    unsigned long       ulBarXEnd;
    unsigned long       ulBarYEnd;
    float               a_xBorderBlend[4];
    float               a_xBackgroundBlend[4];
    float               a_xCornerBlend[4][4];
};
struct GLI_PC_stProgressUi VIG_g_stActualVignette;
static char VIG_gs_szVignettesPath[MAX_PATH];

void          *GLI_PC_g_hOverlaySemaphore = NULL;
unsigned short VIG_g_hGLDDevice = 0;
unsigned short VIG_g_hGLDViewport = 0;

void CDAPFN0506_X_VIG_fn_vLoadBMPVignette(void)
{
    CDAPFN_ENDMARK_X(VIG_fn_vLoadBMPVignette);
}

void VIG_fn_vFirstInit(void)
{
    if (DAT_005c4b0c == 0xFF)
        DAT_005c4b0c = Erm_fn_ucInitErrMsg();
}

void __cdecl VIG_fn_vInitVignette(void)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
}

#pragma optimize("", off)
void VIG_fn_vOpenBigFileVignette(char *p_szArchivePath)
{
    char szPath[256];

    FUN_00447860();
    VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
    if (VIG_g_hConcatVignetteFile == NULL)
    {
        strcpy(szPath, p_szArchivePath);
        sprintf(p_szArchivePath, "%s\\%s", g_szCDRomPath, szPath);
        VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        while (VIG_g_hConcatVignetteFile == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        }
        strcpy(p_szArchivePath, szPath);
    }
    FUN_00447890();
}
#pragma optimize("", on)

void VIG_fn_vCloseBigFileVignette(void)
{
    FIL_fn_vCloseConcatFile(&VIG_g_hConcatVignetteFile);
}

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle)
{
    VIG_g_hGLDDevice   = p_uArg1;
    VIG_g_hGLDViewport = p_uArg2;
    GLI_PC_g_hOverlaySemaphore = h_pGdiHandle;
}

void __cdecl VIG_fn_vRefreshActualVignette(void)
{
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        VIG_fn_vDisplayVignette(0);
}

void __cdecl VIG_fn_vDisplayVignette(unsigned char bFade)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    FUN_00402560();
    FUN_00401180();
    if (FUN_004012e0())
    {
        GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
        GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
        GLI_fn_vBlitSurfaceForBlitInBackBuffer(VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, stViewAttrib.dwClipLeftInPix, stViewAttrib.dwClipTopInPix, stViewAttrib.dwClipRightInPix, stViewAttrib.dwClipBottomInPix, 0);
        GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
        if (bFade)
            GLI_fn_vDoCompleteFadeIn(4);
        else
        {
            GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
            GLD_bFlipDeviceWithSynchro(VIG_g_hGLDDevice, C_NoSynchro);
            GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
        }
    }
}

void __cdecl VIG_fn_vDisplayBarToVignette(void)
{
    if (VIG_g_stActualVignette.ucProgressBarEnabled && VIG_g_stActualVignette.ulProgressBarCurPos > VIG_g_stActualVignette.ulProgressBarLastPos)
        VIG_fn_vDisplayVignette(0);
}

void __cdecl GLI_RefreshUiSurfaceUnsynchronized(void)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;

    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GLI_fn_vBlitSurfaceForBlitInBackBuffer(VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, stViewAttrib.dwClipLeftInPix, stViewAttrib.dwClipTopInPix, stViewAttrib.dwClipRightInPix, stViewAttrib.dwClipBottomInPix, 0);
}

void CDAPFN0506_X_VIG_fn_vAddBarToVignette(void)
{
    CDAPFN_ENDMARK_X(VIG_fn_vAddBarToVignette);
}

void __cdecl VIG_fn_vAddBarToVignette(void)
{
    unsigned long ulX, ulY;

    if (VIG_g_stActualVignette.ulProgressBarDivisor == 0)
        VIG_g_stActualVignette.ulProgressBarDivisor = 100;
    VIG_g_stActualVignette.p_ucBuffer = FUN_00484fd0(VIG_g_stActualVignette.p_stSurface);
    for (ulY = VIG_g_stActualVignette.ulBarYStart; ulY <= VIG_g_stActualVignette.ulBarYEnd; ulY++)
        for (ulX = VIG_g_stActualVignette.ulBarXStart; ulX <= VIG_g_stActualVignette.ulBarXEnd; ulX++)
            VIG_fn_vSetPointToMemoryBuffer(ulX, ulY, VIG_g_stActualVignette.a_xBackgroundBlend);
    for (ulX = VIG_g_stActualVignette.ulBarXStart + 1; ulX <= VIG_g_stActualVignette.ulBarXEnd - 1; ulX++)
    {
        VIG_fn_vSetPointToMemoryBuffer(ulX, VIG_g_stActualVignette.ulBarYStart, VIG_g_stActualVignette.a_xBorderBlend);
        VIG_fn_vSetPointToMemoryBuffer(ulX, VIG_g_stActualVignette.ulBarYEnd, VIG_g_stActualVignette.a_xBorderBlend);
    }
    for (ulY = VIG_g_stActualVignette.ulBarYStart; ulY <= VIG_g_stActualVignette.ulBarYEnd; ulY++)
    {
        VIG_fn_vSetPointToMemoryBuffer(VIG_g_stActualVignette.ulBarXStart, ulY, VIG_g_stActualVignette.a_xBorderBlend);
        VIG_fn_vSetPointToMemoryBuffer(VIG_g_stActualVignette.ulBarXEnd, ulY, VIG_g_stActualVignette.a_xBorderBlend);
    }
    FUN_00485000(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    VIG_fn_vRefreshBarToVignette(0, VIG_g_stActualVignette.ulProgressBarCurPos);
    CDAPFN_ENDMARK(VIG_fn_vAddBarToVignette);
}

void __cdecl VIG_fn_vAddToProgressBar(long lIncrement)
{
    unsigned long ulSpan;

    ulSpan = VIG_g_stActualVignette.ulBarXEnd - VIG_g_stActualVignette.ulBarXStart - 3;
    if (VIG_g_stActualVignette.ucProgressBarEnabled)
    {
        VIG_g_stActualVignette.ulProgressBarAccum += lIncrement;
        VIG_g_stActualVignette.ulProgressBarCurPos = ulSpan * VIG_g_stActualVignette.ulProgressBarAccum / VIG_g_stActualVignette.ulProgressBarDivisor;
        if (VIG_g_stActualVignette.ulProgressBarCurPos > VIG_g_stActualVignette.ulProgressBarLastPos)
        {
            if (VIG_g_stActualVignette.ulProgressBarCurPos - VIG_g_stActualVignette.ulProgressBarLastPos > ulSpan / 10 / 5)
                FUN_00402560();
            FUN_00401180();
            if (FUN_004012e0())
            {
                VIG_fn_vRefreshBarToVignette(VIG_g_stActualVignette.ulProgressBarLastPos, VIG_g_stActualVignette.ulProgressBarCurPos);
                VIG_fn_vDisplayBarToVignette();
                VIG_g_stActualVignette.ulProgressBarLastPos = VIG_g_stActualVignette.ulProgressBarCurPos;
            }
        }
    }
}

void __cdecl VIG_fn_vLoadBMPVignette(char *p_szName)
{
    char                szFile[260];
    struct GLD_stPixelFormat stSrcFormat;
    struct GLD_stPixelFormat stDstFormat;
    struct FIL_tdstGF_          stGF;
    unsigned char       ucBitsPerPixel;

    if (FUN_004fb290(p_szName, "Random"))
    {
        int iMin, iMax, iVignette;

        sscanf(p_szName, "Random<%[^,],%d,%d>", szFile, &iMin, &iMax);
        iVignette = iMax;
        if (iMax != iMin)
        {
            srand(time(NULL));
            iVignette = iMin + rand() % (iMax - iMin);
        }
        sprintf(szFile, "%s%02d.gf", szFile, iVignette);
    }
    else
        strcpy(szFile, p_szName);
    strcpy(VIG_gs_szVignettesPath, fn_szGetVignettesDataPath());
    strcpy(strrchr(szFile, '.'), ".gf");
    FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(VIG_g_hConcatVignetteFile, VIG_gs_szVignettesPath, szFile, &stGF);
    if (stGF.p_ucBitMap == NULL)
    {
        strcpy(strrchr(szFile, '.'), ".tga");
        FUN_0055c280(VIG_gs_szVignettesPath, szFile, &stGF);
        if (stGF.p_ucBitMap == NULL)
        {
            strcpy(strrchr(szFile, '.'), ".jpg");
            FUN_0055d140(VIG_gs_szVignettesPath, szFile, &stGF);
            if (stGF.p_ucBitMap == NULL)
            {
                strcpy(strrchr(szFile, '.'), ".png");
                FUN_0055ccc0(VIG_gs_szVignettesPath, szFile, &stGF);
                if (stGF.p_ucBitMap == NULL)
                {
                    strcpy(strrchr(szFile, '.'), ".bmp");
                    FUN_0055c960(VIG_gs_szVignettesPath, szFile, &stGF);
                    if (stGF.p_ucBitMap == NULL)
                    {
                        Erm_fn_ClearLastError(0);
                        Erm_fn_v_UpdateLastError(10, DAT_005c4b0c, 0, 4, -1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
                        return;
                    }
                }
            }
        }
    }
    VIG_g_stActualVignette.lBufferDimC = stGF.ulWidth;
    VIG_g_stActualVignette.lBufferDim8 = stGF.ulHeight;
    ucBitsPerPixel = (unsigned char)(stGF.ucBytesPerPixel << 3);
    strcpy(VIG_g_stActualVignette.szName, szFile);
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        GLI_fn_vFreeSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface);
    VIG_g_stActualVignette.ucBitsPerPixel = FUN_00484f00(&VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, ucBitsPerPixel);
    VIG_g_stActualVignette.p_ucBuffer = FUN_00484fd0(VIG_g_stActualVignette.p_stSurface);
    if (VIG_g_stActualVignette.ucBitsPerPixel == ucBitsPerPixel)
        memcpy(VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, (unsigned long)(VIG_g_stActualVignette.ucBitsPerPixel * VIG_g_stActualVignette.lBufferDim8 * VIG_g_stActualVignette.lBufferDimC) >> 3);
    else if (VIG_g_stActualVignette.ucBitsPerPixel == 32 && ucBitsPerPixel == 24)
        FUN_00491400(VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8);
    else if (VIG_g_stActualVignette.ucBitsPerPixel == 16 && ucBitsPerPixel == 24)
    {
        GLD_vBitmapConvert24bTo16bPixelFormat((unsigned short *)VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8);
        GLD_vSetDefinedPixelFormat(&stSrcFormat, 12);
        FUN_00485020(VIG_g_stActualVignette.p_stSurface, &stDstFormat);
        GLD_vBitmapConvert16bPixelFormat(&stDstFormat, &stSrcFormat, (unsigned short *)VIG_g_stActualVignette.p_ucBuffer, VIG_g_stActualVignette.lBufferDimC * VIG_g_stActualVignette.lBufferDim8 * 2);
    }
    else
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(10, DAT_005c4b0c, 0, 5, -1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }
    FUN_00485000(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    FUN_0055af10(&stGF);
    CDAPFN_ENDMARK(VIG_fn_vLoadBMPVignette);
}

char *FUN_004fb290(char *p_szString, char *p_szSearched)
{
    char *p_szFound = p_szString;
    char *p_szPattern = p_szSearched;
    char *p_szCurrent = p_szFound;

    while (*p_szCurrent && *p_szPattern)
    {
        if (tolower(*p_szCurrent) == tolower(*p_szPattern))
        {
            if (!p_szFound)
                p_szFound = p_szCurrent;
            p_szPattern++;
        }
        else
        {
            p_szPattern = p_szSearched;
            p_szFound = NULL;
        }
        p_szCurrent++;
    }
    if (*p_szPattern == 0)
        return p_szFound;
    return NULL;
}

void __cdecl VIG_fn_vLoadVignetteInStructure(char *p_szName)
{
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadBMPVignette(p_szName);
}

void __cdecl VIG_fn_vFreeVignette(void)
{
    VIG_g_stActualVignette.ucProgressBarEnabled = 0;
    VIG_g_stActualVignette.szName[0] = 0;
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        GLI_fn_vFreeSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface);
}
