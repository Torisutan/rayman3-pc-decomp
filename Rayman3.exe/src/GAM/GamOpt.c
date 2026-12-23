#include "GAM.h"
#include "SND.h"

#define M_ClampVolume(s32_Value) ((0 > (127 < (s32_Value) ? 127 : (s32_Value))) ? 0 : (127 < (s32_Value) ? 127 : (s32_Value)))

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
