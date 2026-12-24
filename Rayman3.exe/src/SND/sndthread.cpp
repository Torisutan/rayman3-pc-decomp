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
    tdstTimer   *m_p_stNext;
    tdstTimer   *m_p_stPrev;
    void        *m_pvParam;
    tdpfn_vTimer m_pfnTimer;
    unsigned int m_uiNextTime;
    unsigned int m_uiDelay;
};

static tdstTimer *DAT_005d09fc = 0;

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

unsigned int FUN_004143b0(void)
{
    return timeGetTime();
}

int usnd_uiDesinitTimers(void)
{
    while (DAT_005d09fc)
        usnd_vKillTimer(DAT_005d09fc);
    return 1;
}

tdstTimer *usnd_uiSetTimer(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param)
{
    tdstTimer *p_stTimer = (tdstTimer *)usnd_malloc(sizeof(tdstTimer));

    p_stTimer->m_pvParam = pv_Param;
    p_stTimer->m_pfnTimer = pfn_vTimer;
    p_stTimer->m_uiDelay = uiDelay;
    unsigned int uiTime = timeGetTime();

    p_stTimer->m_uiNextTime = p_stTimer->m_uiDelay + uiTime;
    if (!DAT_005d09fc)
    {
        DAT_005d09fc = p_stTimer;
        p_stTimer->m_p_stNext = 0;
        p_stTimer->m_p_stPrev = 0;
    }
    else
    {
        p_stTimer->m_p_stNext = DAT_005d09fc->m_p_stNext;
        p_stTimer->m_p_stPrev = DAT_005d09fc;
        if (DAT_005d09fc->m_p_stNext)
            DAT_005d09fc->m_p_stNext->m_p_stPrev = p_stTimer;
        DAT_005d09fc->m_p_stNext = p_stTimer;
    }
    return p_stTimer;
}
