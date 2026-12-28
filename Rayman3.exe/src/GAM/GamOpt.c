#include "GAM.h"
#include "SND.h"

struct tdstGameOptions_ g_stGameOptions;

#define M_ClampVolume(s32_Value) ((0 > (127 < (s32_Value) ? 127 : (s32_Value))) ? 0 : (127 < (s32_Value) ? 127 : (s32_Value)))

void fn_vValidateAllOption(void)
{
    fn_vChangeDetailsValue(g_stGameOptions.ulDetails);
    GAM_fn_vSetVolumeSound(g_stGameOptions.s32VolumeSound);
    GAM_fn_vSetVolumeMusic(g_stGameOptions.s32VolumeMusic);
    GAM_fn_vSetVolumeAmbiance(g_stGameOptions.s32VolumeAmbiance);
    GAM_fn_vSetVolumeMenu(g_stGameOptions.s32VolumeMenu);
}

void fn_vChangeDetailsValue(unsigned int _ulValue)
{
    g_stGameOptions.ulDetails = _ulValue;
}

void GAM_fn_vSetVolumeMusic(long s32_Value)
{
    g_stGameOptions.s32VolumeMusic = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMusic, g_stGameOptions.s32VolumeMusic);
}

void GAM_fn_vSetVolumeSound(long s32_Value)
{
    g_stGameOptions.s32VolumeSound = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineSound, g_stGameOptions.s32VolumeSound);
    VID_fn_vSetVideoSoundVolume(g_stGameOptions.s32VolumeSound);
}

void GAM_fn_vSetVolumeVoice(long s32_Value)
{
    g_stGameOptions.s32VolumeVoice = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineVoices, g_stGameOptions.s32VolumeVoice);
}

void GAM_fn_vSetVolumeAmbiance(long s32_Value)
{
    g_stGameOptions.s32VolumeAmbiance = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineAmbiance, g_stGameOptions.s32VolumeAmbiance);
}

void GAM_fn_vSetVolumeMenu(long s32_Value)
{
    g_stGameOptions.s32VolumeMenu = M_ClampVolume(s32_Value);
    SND_fn_vSetVolumeLineSound(g_lSoundVolumeLineMenu, g_stGameOptions.s32VolumeMenu);
}

void fn_vInitDefaultValuesForSoundVolumes(void)
{
    GAM_fn_vSetVolumeMusic(90);
    GAM_fn_vSetVolumeSound(90);
    GAM_fn_vSetVolumeVoice(127);
    GAM_fn_vSetVolumeAmbiance(90);
    GAM_fn_vSetVolumeMenu(90);
}
