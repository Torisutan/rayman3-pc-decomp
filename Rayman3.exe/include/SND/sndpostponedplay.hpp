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
    static unsigned char fs_bPlay(const CEventResData &ro_EventResData, int s32_Handle, void (__stdcall *pfn_Proc)(int), CExtraEventActor *pEActor);
    static void FUN_0040d990(const CEventResData &ro_EventResData, int s32_Handle, void (__stdcall *pfn_Proc)(int), CExtraEventActor *pEActor);
    static void fs_vSynchro(void);
    static unsigned char fs_bIsSoundPlaying(CResData *po_ResData, CExtraEventActor *pEActor);
    static unsigned char fs_bIsSoundPlaying(int s32_Handle, CExtraEventActor *pEActor);
    static unsigned char fs_bExecute(int s32_CmdId, const CUUID &roId, CExtraEventActor *pEActor);
    static void fs_vEmpty(void);
    static unsigned char fs_bIsPending(CExtraEventActor *pEActor);
    static PostponedPlay *fs_pGetNext(PostponedPlay *p) { return p ? p->m_pNext : ms_pFirst; }
    static void fs_vRemove(PostponedPlay *p)
    {
        if (p->m_pPrev)
            p->m_pPrev->m_pNext = p->m_pNext;
        else
            ms_pFirst = ms_pFirst->m_pNext;
        if (p->m_pNext)
            p->m_pNext->m_pPrev = p->m_pPrev;
        else
            ms_pLast = p->m_pPrev;
        p->m_pPrev = 0;
        delete p;
    }
    static PostponedPlay *fs_pPopLast(void)
    {
        PostponedPlay *p = 0;

        if (ms_pLast)
        {
            p = ms_pLast;
            ms_pLast = p->m_pPrev;
            if (ms_pLast)
                ms_pLast->m_pNext = 0;
            else
                ms_pFirst = 0;
            delete p;
        }
        return p;
    }
    void *operator new(size_t uiSize)
    {
        if (ms_pFree)
        {
            PostponedPlay *p = ms_pFree;

            ms_pFree = p->m_pNext;
            return p;
        }
        return usnd_malloc(uiSize);
    }
    void operator delete(void *pv)
    {
        ((PostponedPlay *)pv)->m_pNext = ms_pFree;
        ms_pFree = (PostponedPlay *)pv;
    }
    PostponedPlay(const CEventResData &ro_EventResData, int s32_Handle, void (__stdcall *pfn_Proc)(int), CExtraEventActor *pEActor, PostponedPlay *pNext, PostponedPlay *pPrev)
    {
        m_pNext = pNext;
        m_pData = &ro_EventResData;
        m_pPrev = pPrev;
        m_pEActor = pEActor;
        m_s32Handle = s32_Handle;
        m_s32LastCmd = -1;
        m_pProc = pfn_Proc;
    }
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
