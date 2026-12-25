#include <stdio.h>
#include "VID.h"

#include "SND.h"
#include "GLD.h"
#include "GAM.h"
#include "RM3.h"

#include "IPT.h"
#include "GLI/PixFmt.h"
#include "VID/Specif/bink.h"

#define BINKSURFACE32		3
#define BINKSURFACE565		10

#define GAM_PC_M_bReleaseDrawSemaphore(hSemaphore) ReleaseSemaphore((hSemaphore), 1, 0)
#define GAM_PC_M_ulWaitDrawSemaphore(hSemaphore)   WaitForSingleObject((hSemaphore), 0xFFFFFFFF)

#define min(a,b)            (((a) < (b)) ? (a) : (b))

struct IDirect3DTexture8;

unsigned char FUN_00485320(struct IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP);
void FUN_00485390(struct IDirect3DTexture8 **pp_stTexture);
void *FUN_004853a0(struct IDirect3DTexture8 *p_stTexture, long *p_lPitch);
void FUN_004853e0(struct IDirect3DTexture8 *p_stTexture, void **pp_vBuffer);
void FUN_00485400(struct IDirect3DTexture8 *p_stTexture, struct GLD_stPixelFormat *p_stPixelFormat);
void FUN_004854f0(struct IDirect3DTexture8 *p_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom, unsigned long ulUnknown);
void FUN_0047c000(void);
BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);
unsigned char fn_bIsEngineInPause(void);

HBINK gs_hBink;
BINKREALTIME gs_stRealtime;
unsigned long gs_ulLastRealtimeCheck;
unsigned long gs_ulLastService;
unsigned long gs_ulCurrentTime;
unsigned long gs_ulNbRealtimeChecks;
unsigned long gs_ulMeanFramesTime;
unsigned long gs_ulNbFlips;
unsigned long gs_ulFlipTime;
unsigned long gs_ulMeanFlipTime;
unsigned long gs_ulNbSlowChecks;
unsigned long gs_ulNbFastChecks;
struct IPT_tdstEntryElement_ *gs_hStopVideo;
struct IDirect3DTexture8 *gs_p_stTexture;
void *gs_p_vBuffer;
long gs_lVideoVolume;
unsigned long gs_ulVideoWidth;
unsigned long gs_ulVideoHeight;
RECT gs_stRect;
unsigned char gs_bStopVideo;
struct tdstVideoQuality_
{
	unsigned char ucBPP;
	unsigned char ucDisplayBPP;
	unsigned char ucWantedQuality;
	unsigned char ucRealQuality;
	unsigned char bAutoAdjustQuality;
	long lSurfaceType;
	unsigned long ulCopyFlags;
	unsigned long ulNbFramesToDo;
	unsigned long ulNbFramesLate;
};
struct tdstVideoQuality_ g_stVideoQuality;
char DAT_007a2c60[256];
long DAT_005d2670 = 0;
HANDLE gs_hDrawSemaphore = NULL;
FILE *DAT_005d2678 = NULL;
unsigned long gs_ulKeySequence = 0;

void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality);
void FUN_00442900(void);
void FUN_00442b60(void);

void FUN_00441e40(void)
{
    BinkSetSoundSystem((BINKSNDSYSOPEN)BinkOpenDirectSound, 0);
    BinkSetSoundOnOff(NULL, 0);
    BinkSetIOSize(0x80000000);
}

void FUN_00441e70(void)
{
    char szFileName[MAX_PATH];

    GetWindowsDirectoryA(szFileName, MAX_PATH);
    strcat(szFileName, "/UbiSoft/Ubi.ini");
    g_stVideoQuality.ucWantedQuality = GetPrivateProfileIntA("Rayman Arena", "Video_WantedQuality", 0, szFileName);
    g_stVideoQuality.ucRealQuality = GetPrivateProfileIntA("Rayman Arena", "Video_RealQuality", 0, szFileName);
    g_stVideoQuality.ucBPP = GetPrivateProfileIntA("Rayman Arena", "Video_BPP", 32, szFileName);
    g_stVideoQuality.bAutoAdjustQuality = GetPrivateProfileIntA("Rayman Arena", "Video_AutoAdjustQuality", 1, szFileName);
}

void FUN_00441f30(void)
{
    char szFileName[MAX_PATH];
    char szValue[256];

    GetWindowsDirectoryA(szFileName, MAX_PATH);
    strcat(szFileName, "/UbiSoft/Ubi.ini");
    sprintf(szValue, "%d", g_stVideoQuality.ucWantedQuality);
    WritePrivateProfileStringA("Rayman Arena", "Video_WantedQuality", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.ucRealQuality);
    WritePrivateProfileStringA("Rayman Arena", "Video_RealQuality", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.ucBPP);
    WritePrivateProfileStringA("Rayman Arena", "Video_BPP", szValue, szFileName);
    sprintf(szValue, "%d", g_stVideoQuality.bAutoAdjustQuality);
    WritePrivateProfileStringA("Rayman Arena", "Video_AutoAdjustQuality", szValue, szFileName);
}

void FUN_00442070(void)
{
    FUN_00441e70();
    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, g_stVideoQuality.ucWantedQuality);
}

void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality)
{
    ucVideoQuality = max(g_stVideoQuality.ucWantedQuality, min(4, ucVideoQuality));
    g_stVideoQuality.ucRealQuality = ucVideoQuality;
    g_stVideoQuality.ulNbFramesToDo = ucVideoQuality + 1;
    g_stVideoQuality.ucBPP = ucBPP;
    g_stVideoQuality.ulCopyFlags = (g_stVideoQuality.ulNbFramesToDo - 1) ? BINKCOPYALL : 0;
}

void FUN_004420f0(struct GLD_stPixelFormat *p_stPixelFormat)
{
    g_stVideoQuality.lSurfaceType = p_stPixelFormat->lPixelNbBits == 16 ? BINKSURFACE565 : BINKSURFACE32;
}

void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume)
{
    gs_lVideoVolume = ulVideoSoundVolume * 206;
}

BOOL FUN_00442130(char *p_szFileName)
{
    if (strstr(p_szFileName, "ubi.bik")
     || strstr(p_szFileName, "intro.bik")
     || strstr(p_szFileName, "trailer.bik")
     || strstr(p_szFileName, "mount4x.bik")
     || strstr(p_szFileName, "toilet.bik")
     || strstr(p_szFileName, "james.bik")
     || strstr(p_szFileName, "satyr.bik")
     || strstr(p_szFileName, "harry.bik")
     || strstr(p_szFileName, "hammer.bik")
     || strstr(p_szFileName, "crzplier.bik")
     || strstr(p_szFileName, "bulb.bik")
     || strstr(p_szFileName, "brkplier.bik")
     || strstr(p_szFileName, "balloon.bik"))
        return TRUE;
    return FALSE;
}

struct BINK_* FUN_00442240(char *p_szFileName, unsigned long ulFlags)
{
    int i;

    DAT_005d2678 = fopen(p_szFileName, "rb");
    if (DAT_005d2678 != NULL)
    {
        fseek(DAT_005d2678, 0, SEEK_END);
        DAT_005d2670 = ftell(DAT_005d2678);
        fseek(DAT_005d2678, 0, SEEK_SET);
        for (i = 0; i < 10; i++)
            fread(DAT_007a2c60, 1, sizeof(DAT_007a2c60), DAT_005d2678);
        return BinkOpen(p_szFileName, ulFlags);
    }
    return NULL;
}

void FUN_004422c0(struct BINK_* hBink)
{
    int i;

    fseek(DAT_005d2678, 0, SEEK_END);
    DAT_005d2670 = ftell(DAT_005d2678);
    fseek(DAT_005d2678, 0, SEEK_SET);
    fclose(DAT_005d2678);
    for (i = 0; i < 10; i++)
        fread(DAT_007a2c60, 1, sizeof(DAT_007a2c60), DAT_005d2678);
    BinkClose(hBink);
}

void FUN_004427a0(void)
{
    while (!gs_bStopVideo)
    {
        while (!gs_bStopVideo && gs_hBink->FrameNum < gs_hBink->Frames)
        {
            FUN_00402560();
            FUN_00401180();
            if (!fn_bIsEngineInPause())
            {
                if (!BinkWait(gs_hBink))
                    FUN_00442900();
                if (VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt)
                {
                    IPT_fn_vReadInput(0);
                    if ((gs_hStopVideo && IPT_fn_bIsJustValidated(gs_hStopVideo)) || (GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000))
                        gs_bStopVideo = 1;
                }
                if (GetAsyncKeyState('E') && gs_ulKeySequence == 0)
                    gs_ulKeySequence = 1;
                else if (GetAsyncKeyState('S') && gs_ulKeySequence == 1)
                    gs_ulKeySequence = 2;
                else if (GetAsyncKeyState('C') && gs_ulKeySequence == 2)
                    gs_ulKeySequence = 3;
                else if (gs_ulKeySequence == 3)
                {
                    gs_ulKeySequence = 0;
                    gs_bStopVideo = 1;
                }
            }
        }
        if (VID_g_stGeneralVideos.stNextVideoToPlay.bLoop && !gs_bStopVideo)
            BinkGoto(gs_hBink, 0, 1);
        else
            gs_bStopVideo = 1;
    }
}

void FUN_00442900(void)
{
    long lPitch;
    unsigned long ulFlags;

    while (BinkDoFrame(gs_hBink))
    {
        BinkNextFrame(gs_hBink);
        while (BinkWait(gs_hBink))
            ;
    }
    ulFlags = g_stVideoQuality.lSurfaceType | g_stVideoQuality.ulCopyFlags | (g_stVideoQuality.ulNbFramesLate == 1 ? 0 : BINKCOPYALL);
    GAM_PC_M_ulWaitDrawSemaphore(gs_hDrawSemaphore);
    gs_p_vBuffer = FUN_004853a0(gs_p_stTexture, &lPitch);
    BinkCopyToBuffer(gs_hBink, gs_p_vBuffer, lPitch, gs_hBink->Height, 0, 0, ulFlags);
    FUN_004853e0(gs_p_stTexture, &gs_p_vBuffer);
    GAM_PC_M_bReleaseDrawSemaphore(gs_hDrawSemaphore);
    FUN_00442b60();
    g_stVideoQuality.ulNbFramesLate = 1;
    BinkNextFrame(gs_hBink);
    gs_ulCurrentTime = GetTickCount();
    if (gs_ulCurrentTime - gs_ulLastService > 2000)
    {
        gs_ulLastService = gs_ulCurrentTime;
        BinkService(gs_hBink);
    }
    if (gs_ulCurrentTime - gs_ulLastRealtimeCheck > 250)
    {
        gs_ulLastRealtimeCheck = gs_ulCurrentTime;
        BinkGetRealtime(gs_hBink, &gs_stRealtime, 0);
        if (gs_stRealtime.FramesTime > 800 && gs_stRealtime.FramesTime < 2000)
        {
            gs_ulNbRealtimeChecks++;
            gs_ulMeanFramesTime = ((gs_ulNbRealtimeChecks - 1) * gs_ulMeanFramesTime + gs_stRealtime.FramesTime) / gs_ulNbRealtimeChecks;
            if (gs_stRealtime.FramesTime > 990)
            {
                BinkService(gs_hBink);
                gs_ulNbFastChecks = 0;
                gs_ulNbSlowChecks++;
                g_stVideoQuality.ulNbFramesLate = g_stVideoQuality.ulNbFramesToDo + 1;
                if (gs_ulNbSlowChecks >= 3 && g_stVideoQuality.bAutoAdjustQuality)
                {
                    VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality + 1));
                    gs_ulNbSlowChecks = 0;
                }
            }
            else if (gs_stRealtime.FramesTime <= 960 && gs_ulMeanFramesTime < 975)
            {
                gs_ulNbSlowChecks = 0;
                gs_ulNbFastChecks++;
                if (gs_ulNbFastChecks >= 10 && g_stVideoQuality.bAutoAdjustQuality)
                {
                    if (g_stVideoQuality.ucRealQuality > 0)
                    {
                        BinkService(gs_hBink);
                        VIDSPE_fn_vSetVideoQuality(g_stVideoQuality.ucBPP, (unsigned char)(g_stVideoQuality.ucRealQuality - 1));
                    }
                    gs_ulNbFastChecks = 0;
                }
            }
            else
            {
                gs_ulNbFastChecks = 0;
                gs_ulNbSlowChecks = 0;
            }
        }
    }
}

void FUN_00442b60(void)
{
    unsigned long ulTime = GetTickCount();

    GAM_PC_M_ulWaitDrawSemaphore(gs_hDrawSemaphore);
    GLD_bClearViewportWithChoice(0, 0, 1);
    FUN_004854f0(gs_p_stTexture, gs_ulVideoWidth, gs_ulVideoHeight, gs_stRect.right, gs_stRect.left, gs_stRect.bottom, gs_stRect.top, 1);
    FUN_0047c000();
    GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
    GAM_PC_M_bReleaseDrawSemaphore(gs_hDrawSemaphore);
    gs_ulNbFlips++;
    gs_ulFlipTime = GetTickCount() - ulTime;
    if (gs_ulFlipTime)
        gs_ulMeanFlipTime = ((gs_ulNbFlips - 1) * gs_ulMeanFlipTime + gs_ulFlipTime) / gs_ulNbFlips;
}

void FUN_00442c20(void)
{
    if (gs_hBink && gs_p_stTexture)
    {
        FUN_00485390(&gs_p_stTexture);
        gs_p_stTexture = NULL;
    }
}

void FUN_00442c50(void)
{
    if (gs_hBink && !gs_p_stTexture)
    {
        g_stVideoQuality.ucBPP = FUN_00485320(&gs_p_stTexture, gs_hBink->Width, gs_hBink->Height, g_stVideoQuality.ucBPP);
        GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
        GLD_bClearViewportWithChoice(0, 0, 3);
        GLD_bFlipDeviceWithSynchro(0, C_NoSynchro);
        GLD_bClearViewportWithChoice(0, 0, 3);
    }
}
