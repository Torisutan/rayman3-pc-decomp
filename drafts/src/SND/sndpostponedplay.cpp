#include "SND/sndpostponedplay.hpp"

extern "C" unsigned char g_bUseMarkersForNextRequest;

PostponedPlay *PostponedPlay::ms_pFirst;
PostponedPlay *PostponedPlay::ms_pFree;
PostponedPlay *PostponedPlay::ms_pLast;
unsigned int PostponedPlay::ms_uiCount;
unsigned int PostponedPlay::ms_uiMaxPlay = 4;

unsigned char PostponedPlay::fs_bPlay(const CEventResData &ro_EventResData, int s32_Handle, void (__stdcall *pfn_Proc)(int), CExtraEventActor *pEActor)
{
    unsigned char bRet = 1;

    if (ms_uiCount < ms_uiMaxPlay)
        bRet = pEActor->mfn_bPlay(ro_EventResData, s32_Handle, pfn_Proc);
    else
        FUN_0040d990(ro_EventResData, s32_Handle, pfn_Proc, pEActor);
    ms_uiCount++;
    return bRet;
}

void PostponedPlay::FUN_0040d990(const CEventResData &ro_EventResData, int s32_Handle, void (__stdcall *pfn_Proc)(int), CExtraEventActor *pEActor)
{
    PostponedPlay *e = new PostponedPlay(ro_EventResData, s32_Handle, pfn_Proc, pEActor, ms_pFirst, 0);

    e->m_u32EngineContext = g_bUseMarkersForNextRequest;
    if (ms_pFirst)
        ms_pFirst->m_pPrev = e;
    ms_pFirst = e;
    if (!ms_pLast)
        ms_pLast = e;
}

void PostponedPlay::fs_vSynchro(void)
{
    while (ms_uiCount < ms_uiMaxPlay && ms_pLast)
    {
        PostponedPlay *p = fs_pPopLast();
        unsigned char bBak = g_bUseMarkersForNextRequest;

        g_bUseMarkersForNextRequest = (unsigned char)p->m_u32EngineContext;
        p->m_pEActor->mfn_bPlay(*p->m_pData, p->m_s32Handle, p->m_pProc);
        g_bUseMarkersForNextRequest = bBak;
        if (p->m_s32LastCmd != -1)
            p->m_pEActor->mfn_bExecute(p->m_s32LastCmd, p->m_pData->m_oTargetRes->m_oId);
        ms_uiCount++;
    }
    ms_uiCount = 0;
}

unsigned char PostponedPlay::fs_bIsSoundPlaying(CResData *po_ResData, CExtraEventActor *pEActor)
{
    PostponedPlay *e;

    for (e = ms_pFirst; e; e = e->m_pNext)
    {
        if (e->m_pEActor == pEActor && (CResData *)e->m_pData == po_ResData)
            return 1;
    }
    return 0;
}

unsigned char PostponedPlay::fs_bIsSoundPlaying(int s32_Handle, CExtraEventActor *pEActor)
{
    PostponedPlay *e;

    for (e = ms_pFirst; e; e = e->m_pNext)
    {
        if (e->m_pEActor == pEActor && e->m_s32Handle == s32_Handle)
            return 1;
    }
    return 0;
}

unsigned char PostponedPlay::fs_bExecute(int s32_CmdId, const CUUID &roId, CExtraEventActor *pEActor)
{
    unsigned char bRet = 0;
    PostponedPlay *e;

    for (e = ms_pFirst; e; e = e->m_pNext)
    {
        if (e->m_pEActor == pEActor && e->m_pData->m_oTargetRes->m_oId == roId && e->m_s32LastCmd != 1)
        {
            e->m_s32LastCmd = s32_CmdId;
            bRet = 1;
        }
    }
    return bRet;
}

void PostponedPlay::fs_vEmpty(void)
{
    while (ms_pFirst)
    {
        PostponedPlay *e = ms_pFirst;

        ms_pFirst = e->m_pNext;
        e->m_pNext = ms_pFree;
        ms_pFree = e;
    }
    ms_pLast = 0;
}

unsigned char PostponedPlay::fs_bIsPending(CExtraEventActor *pEActor)
{
    PostponedPlay *e;

    for (e = ms_pFirst; e && e->m_pEActor != pEActor; e = e->m_pNext)
        ;
    return e ? 1 : 0;
}
