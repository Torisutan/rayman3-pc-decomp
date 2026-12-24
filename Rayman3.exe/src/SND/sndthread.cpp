#include <windows.h>
#include <mmsystem.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"

struct tdstLock
{
    int           m_iNb;
    unsigned long m_ulThread;
    HANDLE        m_hMutex;
};

struct tdstTimer
{
    void        *m_pvParam;
    tdpfn_vTimer m_pfnTimer;
    MMRESULT     m_uiId;
};

tdstLock *FUN_00414200(void)
{
    tdstLock *p_stLock = (tdstLock *)usnd_malloc(sizeof(tdstLock));

    if (!p_stLock)
        return p_stLock;
    p_stLock->m_hMutex = CreateMutexA(0, 0, 0);
    p_stLock->m_iNb = 0;
    p_stLock->m_ulThread = 0;
    return p_stLock;
}

void FUN_00414240(tdstLock *p_stLock)
{
    if (p_stLock)
    {
        CloseHandle(p_stLock->m_hMutex);
        usnd_free(p_stLock);
    }
}

void FUN_00414390(tdstLock *p_stLock)
{
    ReleaseMutex(p_stLock->m_hMutex);
    p_stLock->m_ulThread = 0;
    p_stLock->m_iNb--;
}
