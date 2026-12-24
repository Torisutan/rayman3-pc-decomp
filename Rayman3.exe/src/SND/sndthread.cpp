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

extern "C" unsigned int usnd_uiCreateCritSect(void)
{
    tdstLock *p_stLock = (tdstLock *)usnd_malloc(sizeof(tdstLock));

    if (!p_stLock)
        return (unsigned int)p_stLock;
    p_stLock->m_hMutex = CreateMutexA(0, 0, 0);
    p_stLock->m_iNb = 0;
    p_stLock->m_ulThread = 0;
    return (unsigned int)p_stLock;
}

extern "C" void usnd_vDeleteCritSect(unsigned int uiCritSect)
{
    tdstLock *p_stLock = (tdstLock *)uiCritSect;

    if (p_stLock)
    {
        CloseHandle(p_stLock->m_hMutex);
        usnd_free(p_stLock);
    }
}

extern "C" unsigned int usnd_uiTryToEnterCritSect(unsigned int uiCritSect)
{
    tdstLock *p_stLock = (tdstLock *)uiCritSect;

    if (WaitForSingleObject(p_stLock->m_hMutex, 0) == WAIT_TIMEOUT)
        return 0;
    p_stLock->m_ulThread = GetCurrentThreadId();
    p_stLock->m_iNb++;
    return 1;
}

extern "C" void usnd_vLeaveCritSect(unsigned int uiCritSect)
{
    tdstLock *p_stLock = (tdstLock *)uiCritSect;

    ReleaseMutex(p_stLock->m_hMutex);
    p_stLock->m_ulThread = 0;
    p_stLock->m_iNb--;
}
