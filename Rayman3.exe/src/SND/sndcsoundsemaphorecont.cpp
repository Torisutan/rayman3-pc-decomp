#include "SND/sndclink.hpp"

CSoundSemaphoreCont &CSoundSemaphoreCont::mfn_roGetInstance(void)
{
    static CSoundSemaphoreCont oSingleton;

    return oSingleton;
}

CSoundSemaphoreCont::CSoundSemaphoreCont()
{
}

CSoundSemaphoreCont::~CSoundSemaphoreCont()
{
    iterator it;

    for (it = begin(); it != end(); it++)
        delete (*it).second;
}

void CSoundSemaphoreCont::mfn_vDelete(void)
{
    int i;

    for (i = 0; begin() != end() && i < 30000; i++)
    {
        delete (*begin()).second;
        erase(begin());
    }
}

CSoundSemaphore *CSoundSemaphoreCont::mfn_poAddSoundSemaphore(int s32_ChannelId, int s32_ChannelSize)
{
    CSoundSemaphore *po_Answer = NULL;

    if (s32_ChannelId != -3 && s32_ChannelId != -2 && s32_ChannelId != -1)
    {
        po_Answer = mfn_poFindSoundSemaphore(s32_ChannelId);
        if (po_Answer)
        {
            if (po_Answer->mu32ChannelSize != s32_ChannelSize)
                po_Answer->mu32ChannelSize = s32_ChannelSize;
        }
        else
        {
            po_Answer = new CSoundSemaphore(s32_ChannelId, s32_ChannelSize);
            if (po_Answer)
            {
                usnd::spair<const int, CSoundSemaphore *> oPair(s32_ChannelId, po_Answer);

                insert(oPair);
            }
        }
    }
    return po_Answer;
}

unsigned char CSoundSemaphoreCont::mfn_bSynchroSoundSemaphore(void)
{
    iterator it_Cont;

    for (it_Cont = begin(); it_Cont != end(); it_Cont++)
        (*it_Cont).second->f_vSynchro();
    return 1;
}

unsigned char CSoundSemaphoreCont::mfn_bRemoveSoundSemaphore(int s32_ChannelId)
{
    unsigned char b_Answer = 0;
    iterator it;

    it = find(s32_ChannelId);
    if (it != end())
    {
        delete (*it).second;
        erase(it);
        b_Answer = 1;
    }
    return b_Answer;
}
