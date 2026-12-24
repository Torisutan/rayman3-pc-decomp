#include <stdio.h>
#include <stddef.h>
#include "GAM.h"

#include "ERM.h"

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

void          *GLI_PC_g_hOverlaySemaphore = NULL;
unsigned short VIG_g_hGLDDevice = 0;
unsigned short VIG_g_hGLDViewport = 0;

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

void FUN_004fa610(void)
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
