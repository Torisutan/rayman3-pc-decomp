#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CUnknownPool<CUnknownWav14> usnd::CUnknownWav14::ms_oPool;

void usnd::CUnknownWav14::FUN_00427260(void)
{
    EnterCriticalSection(&m_stCritSect);

    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->f_uiGetSize();

    if (m_poStream)
    {
        if (!m_bSilent)
            m_iNbBytes += m_poStream->FUN_0041c940(p_ucData);
        else
        {
            usnd_memset(p_ucData, 0, uiSize);
            m_iNbBytes += uiSize;
        }
    }
    else
        usnd_memset(p_ucData, 0, uiSize);
    LeaveCriticalSection(&m_stCritSect);
}

bool usnd::CUnknownWav14::fv_bUnknown8(void)
{
    unsigned int uiSize = m_poSamples->f_uiGetSize();
    DSBPOSITIONNOTIFY a2_stNotify[2];

    a2_stNotify[0].dwOffset = uiSize - 1;
    a2_stNotify[0].hEventNotify = m_hEvent;
    a2_stNotify[1].dwOffset = 2 * uiSize - 1;
    a2_stNotify[1].hEventNotify = m_hEvent;
    m_p_stBuffer = m_poSamples->f_p_stGetBuffer(fv_uiGetFlags());
    if (m_p_stBuffer && !fn_bSetPos(m_p_stBuffer, 0))
        return false;
    if (!m_p_stBuffer)
    {
        WAVEFORMATEX *p_stFormat = &m_poSamples->m_stFormat;

        m_p_stBuffer = FUN_00424e30(p_stFormat, fv_uiGetFlags(), 2 * uiSize);
    }
    if (m_p_stBuffer && fs_bSetNotify(m_p_stBuffer, a2_stNotify, 2) && fv_bUnknownC(true) && fn_bPlay(m_p_stBuffer, true))
        return true;
    return false;
}

bool usnd::CUnknownWav14::fv_bUnknownC(bool bUnknown)
{
    if (!fn_bIsPlaying(m_p_stBuffer) && !bUnknown)
        return false;
    if (!fn_bSetPan(m_p_stBuffer, m_fPan))
        return false;
    if ((!m_poStream || m_bSilent) && m_fUnknown1C >= 0.0f)
    {
        m_fUnknown1C -= 0.2f;
        if (m_fUnknown1C < 0.0f)
            m_fUnknown1C = 0.0f;
    }
    if (CUnknownWav13::fv_bUnknownC(bUnknown))
    {
        bool bOk;

        if (WaitForSingleObject(m_hEvent, 0) != WAIT_OBJECT_0 && !bUnknown)
            return true;
        if (!bUnknown)
        {
            m_iNbBytes -= m_poSamples->f_uiGetSize();
            bOk = FUN_00427580();
        }
        else
            bOk = FUN_004275d0();
        if (bOk)
            return m_iNbBytes > -2 * (int)m_poSamples->f_uiGetSize();
    }
    return false;
}

bool usnd::CUnknownWav14::FUN_00427580(void)
{
    FUN_00427260();
    return FUN_00427640(m_poSamples->f_p_ucGetData(), m_poSamples->f_uiGetSize());
}

bool usnd::CUnknownWav14::FUN_004275d0(void)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->f_uiGetSize();

    usnd_memset(p_ucData, 0, uiSize);
    m_iNbBytes = uiSize;

    bool bOk = FUN_00427640(p_ucData, uiSize);

    if (bOk)
    {
        m_iNbBytes += uiSize;
        bOk = FUN_00427640(p_ucData, uiSize);
    }
    return bOk;
}

bool usnd::CUnknownWav14::FUN_00427640(void *pv_Data, unsigned int uiSize)
{
    m_bSecondHalf = !m_bSecondHalf;
    return FUN_00424f40(m_p_stBuffer, m_bSecondHalf ? uiSize : 0, pv_Data, uiSize);
}
