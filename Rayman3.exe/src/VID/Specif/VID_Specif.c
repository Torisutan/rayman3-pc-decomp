#include "VID.h"

#include "SND.h"
#include "GLD.h"
#include "GAM.h"
#include "RM3.h"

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
#define BINKCOPYALL		0x80000000L
#define min(a,b)            (((a) < (b)) ? (a) : (b))
long gs_lVideoVolume;
void FUN_00485390(struct IDirect3DTexture8 **pp_stTexture);
struct BINK_* gs_hBink;
struct IDirect3DTexture8 *gs_p_stTexture;
unsigned char FUN_00485320(struct IDirect3DTexture8 **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight, unsigned char ucBPP);
BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev,enum Synchro eSynchro);
struct BINK_
{
	unsigned long Width;
	unsigned long Height;
	unsigned long Frames;
	unsigned long FrameNum;
};

void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality);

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

void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume)
{
    gs_lVideoVolume = ulVideoSoundVolume * 206;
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
