#ifndef SND_SNDCJINGLE_HPP
#define SND_SNDCJINGLE_HPP

#include "SND/smap.hpp"

struct JingleElt
{
    JingleElt(int s32_ObjectId, int s32_TypeId, int s32_HandleId)
        : m_pNext(0), m_pPrev(0), m_ObjectId(s32_ObjectId), m_TypeId(s32_TypeId), m_HandleId(s32_HandleId) {}
    void *operator new(size_t uiSize);
    void operator delete(void *pv)
    {
        ((JingleElt *)pv)->m_pNext = ms_pFree;
        ms_pFree = (JingleElt *)pv;
    }
    JingleElt *m_pNext;
    JingleElt *m_pPrev;
    int m_ObjectId;
    int m_TypeId;
    int m_HandleId;
    static JingleElt *ms_pFree;
};

struct JingleList
{
    JingleList(int iVolumeLine, int uOldVol)
        : m_pNext(0), m_pPrev(0), m_pFirst(0)
    {
        m_iVolumeLine = iVolumeLine;
        m_uOldVol = uOldVol;
    }
    ~JingleList()
    {
        while (m_pFirst)
        {
            JingleElt *pElt = m_pFirst;

            m_pFirst = pElt->m_pNext;
            delete pElt;
        }
    }
    void *operator new(size_t uiSize);
    void operator delete(void *pv)
    {
        ((JingleList *)pv)->m_pNext = ms_pFree;
        ms_pFree = (JingleList *)pv;
    }
    int m_iVolumeLine;
    int m_uOldVol;
    JingleList *m_pNext;
    JingleList *m_pPrev;
    JingleElt *m_pFirst;
    static JingleList *ms_pFree;
};

struct Jingle
{
    static float ms_fVolReduction;
    static JingleList *ms_pFirst;
    static void fs_vAddJingle(int s32_ObjectId, int s32_TypeId, int s32_HandleId, int iVolumeLine);
    static JingleList *FUN_00414c40(int iVolumeLine);
    static void fs_vSynchronise(void);
    static int fs_uGetVolume(int uVol, int iVolumeLine);
    static int fs_uGetOldVolume(int uVol, int iVolumeLine);
};

#endif
