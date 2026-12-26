#include "SND/sndcJingle.hpp"

extern "C" long __stdcall SND_fn_s32GetSoundHandleState(long s32_ObjectId, long s32_TypeId, long s32_HandleId);
extern "C" void SND_fn_vSetVolumeLineSound(long s32_LineId, long s32_VolValue);
extern "C" long SND_fn_s32GetVolumeLineSound(long s32_LineId);

float Jingle::ms_fVolReduction = 0.5f;
JingleList *Jingle::ms_pFirst;
JingleList *JingleList::ms_pFree;
JingleElt *JingleElt::ms_pFree;

void Jingle::fs_vAddJingle(int s32_ObjectId, int s32_TypeId, int s32_HandleId, int iVolumeLine)
{
    JingleList *pList = FUN_00414c40(iVolumeLine);
    JingleElt *pElt;

    if (!pList)
    {
        int uVol = SND_fn_s32GetVolumeLineSound(iVolumeLine);

        pList = new JingleList(iVolumeLine, uVol);
        if (!pList)
            return;
        pList->m_pNext = ms_pFirst;
        pList->m_pPrev = 0;
        if (ms_pFirst)
            ms_pFirst->m_pPrev = pList;
        ms_pFirst = pList;
        SND_fn_vSetVolumeLineSound(iVolumeLine, uVol);
    }
    pElt = new JingleElt(s32_ObjectId, s32_TypeId, s32_HandleId);
    if (pElt)
    {
        pElt->m_pNext = pList->m_pFirst;
        pElt->m_pPrev = 0;
        if (pList->m_pFirst)
            pList->m_pFirst->m_pPrev = pElt;
        pList->m_pFirst = pElt;
    }
}

JingleList *Jingle::FUN_00414c40(int iVolumeLine)
{
    JingleList *pList;

    for (pList = ms_pFirst; pList && pList->m_iVolumeLine != iVolumeLine; pList = pList->m_pNext)
        ;
    return pList;
}

void Jingle::fs_vSynchronise(void)
{
    JingleList *pList = ms_pFirst;

    while (pList)
    {
        JingleElt *pElt = pList->m_pFirst;

        switch (SND_fn_s32GetSoundHandleState(pElt->m_ObjectId, pElt->m_TypeId, pElt->m_HandleId))
        {
        case 0:
        case 1:
            break;
        default:
            if (pElt->m_pNext)
                pElt->m_pNext->m_pPrev = pElt->m_pPrev;
            if (pElt->m_pPrev)
                pElt->m_pPrev->m_pNext = pElt->m_pNext;
            else
                pList->m_pFirst = pElt->m_pNext;
            delete pElt;
            break;
        }
        if (pList->m_pFirst == 0)
        {
            int line = pList->m_iVolumeLine;
            int vol = pList->m_uOldVol;

            if (pList->m_pNext)
                pList->m_pNext->m_pPrev = pList->m_pPrev;
            if (pList->m_pPrev)
                pList->m_pPrev->m_pNext = pList->m_pNext;
            else
                ms_pFirst = pList->m_pNext;
            delete pList;
            pList = pList->m_pNext;
            SND_fn_vSetVolumeLineSound(line, vol);
        }
        else
            pList = pList->m_pNext;
    }
}

int Jingle::fs_uGetVolume(int uVol, int iVolumeLine)
{
    JingleList *pList = FUN_00414c40(iVolumeLine);

    if (pList)
    {
        pList->m_uOldVol = uVol;
        uVol = (unsigned char)(unsigned int)(uVol * ms_fVolReduction);
    }
    return uVol;
}

int Jingle::fs_uGetOldVolume(int uVol, int iVolumeLine)
{
    JingleList *pList = FUN_00414c40(iVolumeLine);

    if (pList)
        return pList->m_uOldVol;
    return uVol;
}

void *JingleList::operator new(size_t uiSize)
{
    if (ms_pFree)
    {
        JingleList *pList = ms_pFree;

        ms_pFree = pList->m_pNext;
        return pList;
    }
    return usnd_malloc(uiSize);
}

void *JingleElt::operator new(size_t uiSize)
{
    if (ms_pFree)
    {
        JingleElt *pElt = ms_pFree;

        ms_pFree = pElt->m_pNext;
        return pElt;
    }
    return usnd_malloc(uiSize);
}
