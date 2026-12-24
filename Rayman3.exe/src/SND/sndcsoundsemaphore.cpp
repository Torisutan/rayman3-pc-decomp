#include "SND/sndclink.hpp"

CSoundSemaphore::CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize)
    : mu32ChannelId(u32_ChannelId), mu32ChannelSize(u32_ChannelSize)
{
}

void CSoundSemaphore::f_vSynchro(void)
{
    static int sauiHandlesToDelete[50];
    unsigned int uiNbHandlesToDelete;
    unsigned int uiTemp;
    iterator it;

    uiNbHandlesToDelete = 0;
    for (it = begin(); it != end(); it++)
    {
        CSoundSemaphoreInfo *ro_Info = (*it).second;

        switch (SND_fn_s32GetSoundHandleState(ro_Info->ms32ObjectId, ro_Info->ms32TypeId, ro_Info->ms32HandleId))
        {
        case 0:
        case 1:
            break;
        default:
            sauiHandlesToDelete[uiNbHandlesToDelete++] = ro_Info->ms32HandleId;
            break;
        }
        if (uiNbHandlesToDelete == 50)
            break;
    }
    for (uiTemp = 0; uiTemp < uiNbHandlesToDelete; uiTemp++)
        FUN_00414980(sauiHandlesToDelete[uiTemp]);
    if (uiNbHandlesToDelete == 50)
        f_vSynchro();
}
