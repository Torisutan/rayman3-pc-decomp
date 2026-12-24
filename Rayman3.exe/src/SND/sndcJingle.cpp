#include "SND/sndcJingle.hpp"

float Jingle::ms_fVolReduction = 0.5f;

Jingle *Jingle::ms_pFirst;

Jingle *Jingle::FUN_00414c40(int iVolumeLine)
{
    Jingle *pList;

    for (pList = ms_pFirst; pList && pList->m_iVolumeLine != iVolumeLine; pList = pList->m_pNext)
        ;
    return pList;
}

int Jingle::fs_uGetVolume(int uVol, int iVolumeLine)
{
    Jingle *pList = FUN_00414c40(iVolumeLine);

    if (pList)
    {
        pList->m_uOldVol = uVol;
        uVol = (unsigned char)(unsigned int)(uVol * ms_fVolReduction);
    }
    return uVol;
}

int Jingle::fs_uGetOldVolume(int uVol, int iVolumeLine)
{
    Jingle *pList = FUN_00414c40(iVolumeLine);

    if (pList)
        return pList->m_uOldVol;
    return uVol;
}
