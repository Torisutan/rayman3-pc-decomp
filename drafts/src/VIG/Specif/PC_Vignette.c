#include <stdio.h>
#include <stddef.h>
#include "GAM.h"

#include "ERM.h"
#include "FIL/Specif/PC_Pict.h"
#include "GLI/PixFmt.h"
#include "cdapfn.h"

#include "GLD.h"
#include "GLI.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Surface.h"
#include "VIG/Specif/PC_Vignette.h"

BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);

char *FUN_004fb290(char *p_szString, char *p_szSearched);

void __cdecl VIG_fn_vLoadBMPVignette(char *p_szName);

CDAPFN_DECLARE_GLOBAL(VIG_fn_vAddBarToVignette);
void __cdecl VIG_fn_vAddBarToVignette(void);
CDAPFN_DEFINE_RECORDS(VIG_fn_vAddBarToVignette);
CDAPFN_DECLARE_GLOBAL(VIG_fn_vLoadBMPVignette);
void __cdecl VIG_fn_vLoadBMPVignette(char *p_szName);
CDAPFN_DEFINE_RECORDS(VIG_fn_vLoadBMPVignette);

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

char *FUN_004fb290(char *p_szString, char *p_szSearched);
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

unsigned char DAT_005c4b0c = 0xFF;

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

void __cdecl VIG_fn_vSetPointToMemoryBuffer(long lX, long lY, float *a_xColor)
{
    float a_xResult[4];

    if (lX >= 0 && lX < VIG_g_stActualVignette.lBufferDimC && lY >= 0 && lY < VIG_g_stActualVignette.lBufferDim8)
    {
        if (VIG_g_stActualVignette.ucBitsPerPixel == 32)
        {
            unsigned char *p_ucPixel = &VIG_g_stActualVignette.p_ucBuffer[(lY * VIG_g_stActualVignette.lBufferDimC + lX) * 4];

            a_xResult[0] = (float)(p_ucPixel[0] / 255.0) * a_xColor[3] + a_xColor[0] * (1.0f - a_xColor[3]);
            a_xResult[1] = (float)(p_ucPixel[1] / 255.0) * a_xColor[3] + a_xColor[1] * (1.0f - a_xColor[3]);
            a_xResult[2] = (float)(p_ucPixel[2] / 255.0) * a_xColor[3] + a_xColor[2] * (1.0f - a_xColor[3]);
            VIG_g_stActualVignette.p_ucBuffer[(lY * VIG_g_stActualVignette.lBufferDimC + lX) * 4] = (unsigned char)(a_xResult[0] * 255.0f);
            VIG_g_stActualVignette.p_ucBuffer[(lY * VIG_g_stActualVignette.lBufferDimC + lX) * 4 + 1] = (unsigned char)(a_xResult[1] * 255.0f);
            VIG_g_stActualVignette.p_ucBuffer[(lY * VIG_g_stActualVignette.lBufferDimC + lX) * 4 + 2] = (unsigned char)(a_xResult[2] * 255.0f);
        }
        else if (VIG_g_stActualVignette.ucBitsPerPixel == 16)
        {
            struct GLD_stPixelFormat stPixelFormat;
            unsigned short *p_uwPixel;
            unsigned short uwPixel;
            unsigned short uwRed;
            unsigned short uwGreen;
            unsigned short uwBlue;
            unsigned short uwColor;
            long lRedLoss;
            long lGreenLoss;
            long lBlueLoss;

            FUN_00485020(VIG_g_stActualVignette.p_stSurface, &stPixelFormat);
            lRedLoss = 8 - stPixelFormat.lRedNbBits;
            lBlueLoss = 8 - stPixelFormat.lBlueNbBits;
            lGreenLoss = 8 - stPixelFormat.lGreenNbBits;
            p_uwPixel = &((unsigned short *)VIG_g_stActualVignette.p_ucBuffer)[lY * VIG_g_stActualVignette.lBufferDimC + lX];
            uwPixel = *p_uwPixel;
{a_xResult[0] = (unsigned short)((unsigned short)(uwPixel & stPixelFormat.ulRedMask) >> stPixelFormat.lRedShift << lRedLoss);
a_xResult[0] = a_xResult[0] * a_xColor[3] + a_xColor[0] * (1.0 - a_xColor[3]) * 255.0;
a_xResult[1] = (unsigned short)((unsigned short)(uwPixel & stPixelFormat.ulGreenMask) >> stPixelFormat.lGreenShift << lGreenLoss);
a_xResult[1] = a_xResult[1] * a_xColor[3] + a_xColor[1] * (1.0 - a_xColor[3]) * 255.0;
a_xResult[2] = (unsigned short)((unsigned short)(uwPixel & stPixelFormat.ulBlueMask) >> stPixelFormat.lBlueShift << lBlueLoss);
a_xResult[2] = a_xResult[2] * a_xColor[3] + a_xColor[2] * (1.0 - a_xColor[3]) * 255.0;
            uwColor = (unsigned char)a_xResult[0] >> lRedLoss;
            uwPixel = uwColor << stPixelFormat.lRedShift;
            uwColor = (unsigned char)a_xResult[1] >> lGreenLoss;
            uwPixel |= uwColor << stPixelFormat.lGreenShift;
            uwColor = (unsigned char)a_xResult[2] >> lBlueLoss;
            uwPixel |= uwColor << stPixelFormat.lBlueShift;
            *p_uwPixel = uwPixel;
}        }
    }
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

void __cdecl VIG_fn_vRefreshBarToVignette(unsigned long old_progress, unsigned long new_progress)
{
    unsigned long ulWidth, ulHeight;
    unsigned long ulX, ulY;
    unsigned long ulYUp, ulYDown, ulXLeft, ulXRight;
    float         a_xColor[4];

    if (old_progress < new_progress)
    {
        VIG_g_stActualVignette.p_ucBuffer = FUN_00484fd0(VIG_g_stActualVignette.p_stSurface);
        ulWidth  = VIG_g_stActualVignette.ulBarXEnd - VIG_g_stActualVignette.ulBarXStart;
        ulHeight = VIG_g_stActualVignette.ulBarYEnd - VIG_g_stActualVignette.ulBarYStart;
        for (ulY = VIG_g_stActualVignette.ulBarYStart + 2; ulY <= VIG_g_stActualVignette.ulBarYEnd - 2U; ulY++)
        {
            ulYUp   = ulY - VIG_g_stActualVignette.ulBarYStart;
            ulYDown = VIG_g_stActualVignette.ulBarYEnd - ulY;
            for (ulX = VIG_g_stActualVignette.ulBarXStart + old_progress + 2; ulX <= VIG_g_stActualVignette.ulBarXStart + new_progress + 1; ulX++)
            {
                ulXLeft  = ulX - VIG_g_stActualVignette.ulBarXStart;
                ulXRight = VIG_g_stActualVignette.ulBarXEnd - ulX;
                a_xColor[0] = VIG_g_stActualVignette.a_xCornerBlend[0][0] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][0] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][0] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][0] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight);
                a_xColor[1] = VIG_g_stActualVignette.a_xCornerBlend[0][1] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][1] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][1] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][1] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight);
                a_xColor[2] = VIG_g_stActualVignette.a_xCornerBlend[0][2] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][2] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][2] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][2] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight);
                a_xColor[3] = VIG_g_stActualVignette.a_xCornerBlend[0][3] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][3] * (float)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][3] * (float)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][3] * (float)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (float)(ulWidth * ulHeight);
                if (ulX <= VIG_g_stActualVignette.ulBarXEnd - 2U)
                    VIG_fn_vSetPointToMemoryBuffer(ulX, ulY, a_xColor);
            }
        }
        FUN_00485000(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    }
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
