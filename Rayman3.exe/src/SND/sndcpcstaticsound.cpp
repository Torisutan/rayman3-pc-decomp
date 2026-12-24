#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const int usnd::CUnknownWav13::ms_iUnknown1 = 1;
const int usnd::CUnknownWav13::ms_iUnknown2 = 2;
const int usnd::CUnknownWav13::ms_iUnknown4 = 4;
const int usnd::CUnknownWav13::ms_iUnknown8 = 8;
const int usnd::CUnknownWav13::ms_iUnknown10 = 0x10;
const int usnd::CUnknownWav13::ms_iUnknown20 = 0x20;

void usnd::CUnknownWav11::f_vAddBuffer(IDirectSoundBuffer *p_stBuffer, unsigned int uiFlags)
{
    sUnknownWav10 *po_Buffer = new sUnknownWav10(p_stBuffer, uiFlags);

    if (m_poBuffers)
        m_poBuffers->m_poPrev = po_Buffer;
    po_Buffer->m_poNext = m_poBuffers;
    m_poBuffers = po_Buffer;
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
