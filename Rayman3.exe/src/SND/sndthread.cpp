#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"

extern "C" unsigned char fn_bIsLoadInProgress(void);
extern "C" unsigned char fn_bIsTransitionInProgress(void);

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

tdstTimer *DAT_005d09fc;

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

static usnd::_Lockit *gs_poLockit;

void *FUN_00414260(void)
{
    if (!gs_poLockit)
        gs_poLockit = (usnd::_Lockit *)usnd_malloc(sizeof(usnd::_Lockit));
    gs_poLockit = new (gs_poLockit) usnd::_Lockit;
    return gs_poLockit;
}

void FUN_004142a0(void)
{
    if (gs_poLockit)
        gs_poLockit->~_Lockit();
}

unsigned int usnd_uiRand(unsigned int uiMax)
{
    __int64 i64Result;

    if (fn_bIsLoadInProgress() == 1 && fn_bIsTransitionInProgress() == 1)
        i64Result = uiMax >> 1;
    else
        i64Result = (__int64)rand() * uiMax / 0x7FFF;
    return (unsigned int)i64Result;
}

extern "C" void usnd_vEnterCritSect(unsigned int uiCritSect)
{
    tdstLock *p_stLock = (tdstLock *)uiCritSect;

    while (true)
    {
        if (WaitForSingleObject(p_stLock->m_hMutex, 100) != WAIT_TIMEOUT)
            break;
        OutputDebugStringA("Timeout while entering CWin32Mutex, possible deadlock !!!!!!!!!!!\n");
    }
    p_stLock->m_ulThread = GetCurrentThreadId();
    p_stLock->m_iNb++;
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

unsigned int usnd_uiGetTime(void)
{
    return timeGetTime();
}

int usnd_uiInitTimers(void)
{
    return 1;
}

int usnd_uiDesinitTimers(void)
{
    while (DAT_005d09fc)
        usnd_vKillTimer(DAT_005d09fc);
    return 1;
}

void usnd_vUpdateTimers(void)
{
    tdstTimer *p_stTimer = DAT_005d09fc;

    if (p_stTimer)
    {
        unsigned int uiTime = timeGetTime();

        while (p_stTimer)
        {
            tdstTimer *p_stCurrent = p_stTimer;

            p_stTimer = p_stTimer->m_p_stNext;
            if (uiTime >= p_stCurrent->m_uiNextTime)
            {
                p_stCurrent->m_uiNextTime += p_stCurrent->m_uiDelay;
                p_stCurrent->m_pfnTimer(p_stCurrent, p_stCurrent->m_pvParam);
            }
        }
    }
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

void usnd_vKillTimer(tdstTimer *p_stTimer)
{
    for (tdstTimer *p_stCurrent = DAT_005d09fc; p_stCurrent; p_stCurrent = p_stCurrent->m_p_stNext)
    {
        if (p_stTimer == p_stCurrent)
        {
            if (p_stCurrent == DAT_005d09fc)
                DAT_005d09fc = p_stCurrent->m_p_stNext;
            if (p_stCurrent->m_p_stNext)
                p_stCurrent->m_p_stNext->m_p_stPrev = p_stCurrent->m_p_stPrev;
            if (p_stCurrent->m_p_stPrev)
                p_stCurrent->m_p_stPrev->m_p_stNext = p_stCurrent->m_p_stNext;
            p_stCurrent->m_p_stPrev = 0;
            p_stCurrent->m_p_stNext = 0;
            usnd_free(p_stCurrent);
            return;
        }
    }
}
