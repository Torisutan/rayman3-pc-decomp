#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const int usnd::CUnknownWav13::ms_iUnknown1 = 1;
const int usnd::CUnknownWav13::ms_iUnknown2 = 2;
const int usnd::CUnknownWav13::ms_iUnknown4 = 4;
const int usnd::CUnknownWav13::ms_iUnknown8 = 8;
const int usnd::CUnknownWav13::ms_iUnknown10 = 0x10;
const int usnd::CUnknownWav13::ms_iUnknown20 = 0x20;

static HANDLE        gs_hThread;
static HANDLE        gs_hThreadEnd;
static volatile bool gs_bStopThread = false;

void FUN_00425250(void *pv_Param);

void usnd::CUnknownWav11::f_vAddBuffer(IDirectSoundBuffer *p_stBuffer, unsigned int uiFlags)
{
    sUnknownWav10 *po_Buffer = new sUnknownWav10(p_stBuffer, uiFlags);

    if (m_poBuffers)
        m_poBuffers->m_poPrev = po_Buffer;
    po_Buffer->m_poNext = m_poBuffers;
    m_poBuffers = po_Buffer;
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

bool usnd::CUnknownWav3::fv_bUnknownC(bool bUnknown)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bUnknown)
        return false;
    if (fn_bSetPan(m_p_stBuffer, m_fPan) && CUnknownWav13::fv_bUnknownC(bUnknown))
        return true;
    return false;
}
