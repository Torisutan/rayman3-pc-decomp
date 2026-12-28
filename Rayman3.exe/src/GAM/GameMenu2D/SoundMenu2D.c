#include "GAM.h"
#include "AI.h"
#include "SND.h"
#include "PLD.h"

unsigned int g_aSoundEventID[11] =
{
    6553615, 6553614, 6553616, 6553613, 6553617, 5570560, 5570560, 5570560, 0xFFFFFFFF, 0xFFFFFFFF, 6553610
};
unsigned int g_uiInitialised = 0;
struct _SND_tdstBlockEvent* g_aSoundEvent[11] = { 0 };

void fn_vInitSoundInGameMenu2D(unsigned int uiPause)
{
    int i;

    if (g_uiInitialised != 1)
    {
        for (i = 0; i < 11; i++)
            g_aSoundEvent[i] = SND_fn_pstGetBlockEventFromId(g_aSoundEventID[i]);
        g_uiInitialised = 1;
    }

    if (uiPause == 1)
        SND_fn_vPauseSound();

    fn_vPlaySoundInGameMenu2D(3);
    fn_vPlaySoundInGameMenu2D(8);
}

void fn_vDeinitSoundInGameMenu2D(unsigned int uiResume)
{
    fn_vPlaySoundInGameMenu2D(1);
    fn_vPlaySoundInGameMenu2D(9);

    if (uiResume == 1)
        SND_fn_vResumeSound();
}

void fn_vPlaySoundInGameMenu2D(unsigned int uiGameMenuSoundID)
{
    int uiTypeId;
    union _SND_tduRefEvt u_RefEvt;

    if (uiGameMenuSoundID < 11 && g_aSoundEvent[uiGameMenuSoundID])
    {
        switch (uiGameMenuSoundID)
        {
        case 5:
            uiTypeId = g_lSoundObjectTypeVoice;
            break;
        case 6:
            uiTypeId = g_lSoundObjectTypeMusic;
            break;
        case 7:
            uiTypeId = g_lSoundObjectTypeAnim;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        default:
            uiTypeId = g_lSoundObjectTypeMenu;
            break;
        }

        u_RefEvt.pstPtr = (struct _SND_tdstBlockEvent*)g_aSoundEvent[uiGameMenuSoundID];
        SND_fn_s32SendRequestSound(-1, -1, uiTypeId, u_RefEvt, 0, 0);
    }
}

void fn_vUpdateVolumeLineGameMenu2D(unsigned int uiLine, unsigned int uiValue, unsigned int uiMax)
{
    unsigned int uiSoundID;
    int uiLineId;
    unsigned int uiVolume;

    switch (uiLine)
    {
        case 2:
            uiLineId = g_lSoundVolumeLineVoices;
            uiSoundID = 5;
            break;
        case 0:
            uiLineId = g_lSoundVolumeLineMusic;
            uiSoundID = 6;
            break;
        case 1:
        default:
            uiLineId = g_lSoundVolumeLineSound;
            uiSoundID = 7;
            break;
    }

    uiVolume = (uiValue == uiMax) ? 127 : ((uiValue * 127) / uiMax);
    SND_fn_vSetVolumeLineSound(uiLineId, uiVolume);
    if (uiLine == 1)
    {
        SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineAmbiance, uiVolume);
        SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMenu, uiVolume);
    }

    fn_vPlaySoundInGameMenu2D(uiSoundID);
}

void fn_vSetStereoGameMenu2D(unsigned int uiSet)
{
    if (uiSet == 1) {
        uiSet = 1;
    } else {
        uiSet = 0;
    }
    SND_fn_vSetStereoSound(uiSet);
}
