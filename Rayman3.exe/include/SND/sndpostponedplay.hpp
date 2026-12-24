#ifndef SND_SNDPOSTPONEDPLAY_HPP
#define SND_SNDPOSTPONEDPLAY_HPP

#include "SND/sndclink.hpp"

struct PostponedPlay
{
    static PostponedPlay *ms_pFirst;
    static PostponedPlay *ms_pFree;
    static PostponedPlay *ms_pLast;
    static unsigned int ms_uiCount;
    static unsigned int ms_uiMaxPlay;
    static unsigned char fs_bIsPending(CExtraEventActor *pEActor);
    static void fs_vEmpty(void);
    PostponedPlay *m_pNext;
    PostponedPlay *m_pPrev;
    const CEventResData *m_pData;
    int m_s32Handle;
    int m_s32LastCmd;
    void (__stdcall *m_pProc)(int);
    CExtraEventActor *m_pEActor;
    unsigned int m_u32EngineContext;
};

#endif
