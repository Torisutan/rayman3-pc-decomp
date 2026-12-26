#include "SND/sndclink.hpp"

CSoundSemaphore::CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize)
    : mu32ChannelId(u32_ChannelId), mu32ChannelSize(u32_ChannelSize)
{
}

CSoundSemaphore::~CSoundSemaphore()
{
    iterator it;

    for (it = begin(); it != end(); it++)
        delete (*it).second;
    clear();
}

unsigned char CSoundSemaphore::mfn_bAddSoundRequest(int s32_ObjectId, int s32_TypeId, int s32_HandleId)
{
    unsigned char b_Answer = 0;

    if (size() != mu32ChannelSize && find(s32_HandleId) == end())
    {
        CSoundSemaphoreInfo *po_Info = new CSoundSemaphoreInfo(s32_ObjectId, s32_TypeId, s32_HandleId);

        if (po_Info)
        {
            usnd::spair<const int, CSoundSemaphoreInfo *> o_Pair(s32_HandleId, po_Info);

            insert(o_Pair);
            b_Answer = 1;
        }
    }
    return b_Answer;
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

unsigned char CSoundSemaphore::FUN_00414980(int s32_HandleId)
{
    unsigned char b_Answer = 0;
    iterator it;

    it = find(s32_HandleId);
    if (it != end())
    {
        usnd_free((*it).second);
        erase(it);
        b_Answer = 1;
    }
    return b_Answer;
}
