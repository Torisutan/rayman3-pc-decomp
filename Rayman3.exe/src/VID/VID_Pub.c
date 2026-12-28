#include "VID.h"
#include "GAM.h"

#include "ERM.h"

void FUN_00441e40(void);
void FUN_00442070(void);

unsigned char g_ucVIDModuleId = C_ucModuleNotInitialized;
int DAT_005d2680 = 0;
struct VID_tdstGeneral_ VID_g_stGeneralVideos;


void FUN_00442cc0(void)
{
    Erm_M_InitErrMsg(VID);
    FUN_00442070();
    FUN_00441e40();
}

void VID_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality)
{
    VIDSPE_fn_vSetVideoQuality(ucBPP, ucVideoQuality);
}

void VID_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume)
{
    VIDSPE_fn_vSetVideoSoundVolume(ulVideoSoundVolume);
}

void VID_fn_vNextVideoToPlay(char* p_szVideoName, unsigned char bCanBeInterrupt, unsigned char bLoop)
{
    unsigned int i;

    VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt = bCanBeInterrupt;
    VID_g_stGeneralVideos.stNextVideoToPlay.bLoop = bLoop;
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    for (i = 0; i < VID_g_stGeneralVideos.ulTrueNumberOfVideos; i++)
    {
        if (strcasecmp((char*)VID_g_stGeneralVideos.p_stVideos[i].p_szVideoName, p_szVideoName) == 0)
            VID_g_stGeneralVideos.stNextVideoToPlay.ucVideoNumber = (unsigned char)i;
    }
}

void VID_fn_vPlayVideoAfterLevel(void)
{
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 1;
}

void VID_fn_vPlayVideoIfAskedAfterLevel(void)
{
    if (VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel != 0)
    {
        DAT_005d2680 = 1;
        VIDSPE_fn_vPlayVideoNow(0, 1, -1);
        DAT_005d2680 = 0;
        VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    }
}

void VID_fn_vPlayVideoNow(void)
{
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    VIDSPE_fn_vPlayVideoNow(0, 1, -1);
}

void FUN_00442de0(char *p_szFileName, unsigned char bCanBeInterrupt, unsigned char bLoop, unsigned char bStopSound, long lVolume)
{
    VID_g_stGeneralVideos.stNextVideoToPlay.bCanBeInterrupt = bCanBeInterrupt;
    VID_g_stGeneralVideos.stNextVideoToPlay.bLoop = bLoop;
    VID_g_stGeneralVideos.stNextVideoToPlay.bPlayAfterLevel = 0;
    VIDSPE_fn_vPlayVideoNow(p_szFileName, bStopSound, lVolume);
}
