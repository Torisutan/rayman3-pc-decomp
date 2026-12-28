#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const int usnd::CUnknownWav13::ms_iUnknown1 = 1;
const int usnd::CUnknownWav13::ms_iUnknown2 = 2;
const int usnd::CUnknownWav13::ms_iUnknown4 = 4;
const int usnd::CUnknownWav13::ms_iUnknown8 = 8;
const int usnd::CUnknownWav13::ms_iUnknown10 = 0x10;
const int usnd::CUnknownWav13::ms_iUnknown20 = 0x20;

CRITICAL_SECTION usnd::CUnknownWav13::ms_stCritSect;
unsigned int usnd::CUnknownWav13::DAT_005d2230 = 0;
CUnknownWav13 *usnd::CUnknownWav13::ms_poFirst = NULL;
CUnknownWav13 *usnd::CUnknownWav13::ms_poToDelete = NULL;
CUnknownWav12 *usnd::CUnknownWav13::ms_poProcsToDelete = NULL;
CUnknownWav12 *usnd::CUnknownWav13::ms_poOldProcs = NULL;

static HANDLE        gs_hThread;
static HANDLE        gs_hThreadEnd;
static volatile bool gs_bStopThread = false;

void FUN_00425250(void *pv_Param);

void FUN_00425250(void *pv_Param)
{
    CUnknownWav13 *po_Stopped = NULL;
    CUnknownWav13 *po_ToStart = NULL;
    CUnknownWav13 *po_ToPause = NULL;
    CUnknownWav13 *po_ToUpdate = NULL;
    CUnknownWav13 *po_ToStop = NULL;

    while (true)
    {
        if (gs_bStopThread)
            break;
        EnterCriticalSection(&CUnknownWav13::ms_stCritSect);
        while (po_Stopped)
        {
            po_Stopped->f_vSetState(CUnknownWav13::ms_iUnknown20);
            po_Stopped->f_vReleaseProc();
            po_Stopped = po_Stopped->m_poNextWork;
        }

        CUnknownWav13 *po_Prev = NULL;

        for (CUnknownWav13 *po_Sound = CUnknownWav13::ms_poFirst; po_Sound; )
        {
            CUnknownWav13 *po_Next = po_Sound->m_poNextSound;
            if (InterlockedCompareExchange((void **)&po_Sound->m_lState, (void *)0x20, (void *)0x20) == (void *)0x20)
            {
                if (po_Sound->m_bUnknown10)
                {
                    if (!po_Prev)
                        CUnknownWav13::ms_poFirst = po_Next;
                    else
                        po_Prev->m_poNextSound = po_Next;
                    po_Sound->m_poNextSound = CUnknownWav13::ms_poToDelete;
                    CUnknownWav13::ms_poToDelete = po_Sound;
                }
                else
                    po_Prev = po_Sound;
            }
            else
            {
                po_Prev = po_Sound;
                if (InterlockedCompareExchange((void **)&po_Sound->m_lState, (void *)2, (void *)2) == (void *)2)
                {
                    po_Sound->m_poNextWork = po_ToUpdate;
                    po_ToUpdate = po_Sound;
                }
                else if (InterlockedCompareExchange((void **)&po_Sound->m_lState, (void *)2, (void *)1) == (void *)1)
                {
                    po_Sound->m_poNextWork = po_ToStart;
                    po_ToStart = po_Sound;
                }
                else if (InterlockedCompareExchange((void **)&po_Sound->m_lState, (void *)0x10, (void *)0x10) == (void *)0x10)
                {
                    po_Sound->f_vReleaseProc();
                    po_Sound->m_poNextWork = po_ToStop;
                    po_ToStop = po_Sound;
                }
                else if (InterlockedCompareExchange((void **)&po_Sound->m_lState, (void *)4, (void *)4) == (void *)4)
                {
                    po_Sound->m_poNextWork = po_ToPause;
                    po_ToPause = po_Sound;
                }
                else
                    InterlockedCompareExchange((void **)&po_Sound->m_lState, (void *)8, (void *)8);
            }
            po_Sound = po_Next;
        }
        CUnknownWav13::ms_poProcsToDelete = CUnknownWav13::ms_poOldProcs;
        CUnknownWav13::ms_poOldProcs = NULL;
        LeaveCriticalSection(&CUnknownWav13::ms_stCritSect);
        while (po_Stopped)
        {
            po_Stopped->f_vReleaseBuffer();
            po_Stopped->m_uiPos = 0;
            po_Stopped = po_Stopped->m_poNextWork;
        }
        while (po_ToStop)
        {
            po_ToStop->f_vFadeOut();
            CUnknownWav13 *po_Next = po_ToStop->m_poNextWork;
            if (!po_ToStop->fv_bUnknownC(false) || po_ToStop->m_fUnknown1C == 0.0f)
            {
                po_ToStop->f_vSetState(CUnknownWav13::ms_iUnknown20);
                po_ToStop->f_vReleaseBuffer();
                po_ToStop->m_uiPos = 0;
                po_ToStop->m_poNextWork = po_Stopped;
                po_Stopped = po_ToStop;
            }
            po_ToStop = po_Next;
        }
        while (po_ToPause)
        {
            po_ToPause->f_vFadeOut();
            CUnknownWav13 *po_Next = po_ToPause->m_poNextWork;
            if (!po_ToPause->fv_bUnknownC(false))
            {
                po_ToPause->f_vSetState(CUnknownWav13::ms_iUnknown20);
                po_ToPause->f_vReleaseBuffer();
                po_ToPause->m_uiPos = 0;
                po_ToPause->m_poNextWork = po_Stopped;
                po_Stopped = po_ToPause;
            }
            else if (po_ToPause->m_fUnknown1C == 0.0f)
            {
                po_ToPause->f_vSetState(CUnknownWav13::ms_iUnknown8);
                po_ToPause->f_vReleaseBuffer();
            }
            po_ToPause = po_Next;
        }
        while (po_ToStart)
        {
            po_ToStart->f_vFadeIn();
            CUnknownWav13 *po_Next = po_ToStart->m_poNextWork;
            if (!po_ToStart->fv_bUnknown8())
            {
                po_ToStart->f_vSetState(CUnknownWav13::ms_iUnknown20);
                if (po_ToStart->m_p_stBuffer)
                    po_ToStart->f_vReleaseBuffer();
                po_ToStart->m_poNextWork = po_Stopped;
                po_Stopped = po_ToStart;
            }
            po_ToStart = po_Next;
        }
        while (po_ToUpdate)
        {
            po_ToUpdate->f_vFadeIn();
            CUnknownWav13 *po_Next = po_ToUpdate->m_poNextWork;
            if (!po_ToUpdate->fv_bUnknownC(false))
            {
                po_ToUpdate->f_vSetState(CUnknownWav13::ms_iUnknown20);
                po_ToUpdate->f_vReleaseBuffer();
                po_ToUpdate->m_poNextWork = po_Stopped;
                po_Stopped = po_ToUpdate;
            }
            po_ToUpdate = po_Next;
        }
        Sleep(20);
    }
    SetEvent(gs_hThreadEnd);
}

DWORD WINAPI FUN_00425020(void *pv_Param)
{
    FUN_00425250(pv_Param);
    return 0;
}

void usnd::FUN_00425040(unsigned int uiBufferFlags)
{
    DWORD ulId;

    CUnknownWav13::DAT_005d2230 = uiBufferFlags;
    gs_hThreadEnd = CreateEvent(NULL, FALSE, FALSE, NULL);
    InitializeCriticalSection(&CUnknownWav13::ms_stCritSect);
    gs_hThread = CreateThread(NULL, 4000, FUN_00425020, NULL, CREATE_SUSPENDED, &ulId);
    SetThreadPriority(gs_hThread, THREAD_PRIORITY_ABOVE_NORMAL);
    ResumeThread(gs_hThread);
}

void usnd::FUN_004250a0(void)
{
    int i = 0;

    EnterCriticalSection(&CUnknownWav13::ms_stCritSect);
    while (CUnknownWav13::ms_poFirst && i < 100)
    {
        i++;
        LeaveCriticalSection(&CUnknownWav13::ms_stCritSect);
        fn_vDeleteOldSounds();
        Sleep(100);
        EnterCriticalSection(&CUnknownWav13::ms_stCritSect);
    }
    LeaveCriticalSection(&CUnknownWav13::ms_stCritSect);
    gs_bStopThread = true;
    fn_vDeleteOldSounds();
    WaitForSingleObject(gs_hThreadEnd, INFINITE);
    CloseHandle(gs_hThreadEnd);
    DeleteCriticalSection(&CUnknownWav13::ms_stCritSect);
    CloseHandle(gs_hThread);
}

bool usnd::CUnknownWav13::fv_bUnknown8(void)
{
    WAVEFORMATEX *p_stFormat = &m_poSamples->m_stFormat;
    unsigned int uiSize = m_poSamples->m_uiNbSamples * m_poSamples->m_stFormat.nBlockAlign;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();

    if (!p_ucData)
        return false;
    m_p_stBuffer = m_poSamples->f_p_stGetBuffer(fv_uiGetFlags());
    if (m_p_stBuffer && !fn_bSetPos(m_p_stBuffer, m_uiPos))
        return false;
    if (!m_p_stBuffer)
    {
        m_p_stBuffer = FUN_00424e30(p_stFormat, fv_uiGetFlags(), uiSize);
        if (m_p_stBuffer && !FUN_00424f40(m_p_stBuffer, 0, p_ucData, uiSize))
            return false;
    }
    if (m_p_stBuffer && fv_bUnknownC(true) && fn_bPlay(m_p_stBuffer, m_poSamples->m_bLoop))
        return true;
    return false;
}

bool usnd::CUnknownWav13::fv_bUnknownC(bool bUnknown)
{
    if (fn_bSetFrequency(m_p_stBuffer, m_poSamples->m_stFormat.nSamplesPerSec * m_fPitch) && fn_bSetVolume(m_p_stBuffer, m_fUnknown1C * m_fVolume))
        return true;
    return false;
}
