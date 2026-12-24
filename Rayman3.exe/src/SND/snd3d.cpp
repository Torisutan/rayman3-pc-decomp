#include "SND/sndclink.hpp"

extern "C" long __stdcall SND_fn_s32SendRequestSound(long s32_ObjectId, long s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc);

extern "C" void SND_fn_vKillAllObjectTypeSound(long s32_TypeId);

long FUN_0040b940(long bSet, long lHandle)
{
    static long s32_SoundHandle = -2;

    if (bSet)
        s32_SoundHandle = lHandle;
    return s32_SoundHandle;
}

extern "C" long SND_fn_hGetCurrentSoundHandle(void)
{
    return FUN_0040b940(0, 0);
}
