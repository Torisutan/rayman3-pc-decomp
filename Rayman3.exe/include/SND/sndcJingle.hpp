#ifndef SND_SNDCJINGLE_HPP
#define SND_SNDCJINGLE_HPP

struct JingleElt
{
    JingleElt *m_pNext;
    JingleElt *m_pPrev;
    int m_ObjectId;
    int m_TypeId;
    int m_HandleId;
    static JingleElt *ms_pFree;
};

struct Jingle
{
    static float ms_fVolReduction;
    static Jingle *ms_pFirst;
    static int fs_uGetOldVolume(int uVol, int iVolumeLine);
    static int fs_uGetVolume(int uVol, int iVolumeLine);
    static Jingle *FUN_00414c40(int iVolumeLine);
    int m_iVolumeLine;
    int m_uOldVol;
    Jingle *m_pNext;
    Jingle *m_pPrev;
    JingleElt *m_pFirst;
};

#endif
