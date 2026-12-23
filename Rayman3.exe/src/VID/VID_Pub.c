#include "VID.h"
#include "GAM.h"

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
