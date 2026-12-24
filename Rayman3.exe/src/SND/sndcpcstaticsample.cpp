#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknownWav4::CUnknownWav4(unsigned int uiNbSamples, const sUnknownWav0 &ro_Format, bool bLoop)
    : m_uiUnknown4(0xFFFFFFFF), m_poSource(NULL), m_poSamples(NULL), m_poSounds(NULL)
{
    m_poSamples = new CUnknownWav11(uiNbSamples, ro_Format, bLoop);
}

bool usnd::CUnknownWav4::FUN_00428afc(void *pv_Handle)
{
    CUnknownWav3 *poSound = m_poSounds;

    while (poSound && poSound != pv_Handle)
        poSound = poSound->m_poNext;
    return poSound != NULL ? true : false;
}

void usnd::CUnknownWav4::fv_vUnknown0(CUnknownSmp0 *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown4 = uiUnknown;
}

bool usnd::CUnknownWav4::fv_bUnknown48(void)
{
    void *pvData = m_poSamples->f_p_ucGetData();

    if (!pvData)
        return false;

    sUnknownSmp0 stData(pvData, m_poSamples->f_oGetFormat(), m_poSamples->f_uiGetNbSamples());
    int iEnd = 0;

    m_poSource->fv_vGetData(stData, m_uiUnknown4, &iEnd);
    if (stData.f_uiGet())
        return true;
    return false;
}

void *usnd::CUnknownWav4::fv_pvUnknown8(void)
{
    CUnknownWav3 *poSound = new CUnknownWav3(m_poSamples);

    poSound->m_poNext = m_poSounds;
    if (poSound->m_poNext)
        m_poSounds->m_poPrev = poSound;
    m_poSounds = poSound;
    return poSound;
}

void usnd::CUnknownWav4::fv_vUnknownC(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;
    CUnknownWav3 *poPrev = poSound->m_poPrev;
    CUnknownWav3 *poNext = poSound->m_poNext;

    if (!poPrev)
        m_poSounds = poNext;
    else
        poPrev->m_poNext = poNext;
    if (poNext)
        poNext->m_poPrev = poPrev;
    poSound->f_vStop();
    poSound->m_bUnknown10 = true;
}

bool usnd::CUnknownWav4::fv_bUnknown14(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    return poSound->f_bStart();
}

bool usnd::CUnknownWav4::fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    poSound->m_poProc = new CUnknownWav12(pfn_vProc, pv_User);
    return true;
}

void usnd::CUnknownWav4::fv_vUnknown18(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    poSound->f_vStop();
}

void usnd::CUnknownWav4::fv_vUnknown1C(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    if (poSound->f_bChangeState(CUnknownWav3::ms_iUnknown2, CUnknownWav3::ms_iUnknown4))
        return;
    poSound->f_bChangeState(CUnknownWav3::ms_iUnknown1, CUnknownWav3::ms_iUnknown8);
}

void usnd::CUnknownWav4::fv_vUnknown20(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    if (poSound->f_bChangeState(CUnknownWav3::ms_iUnknown8, CUnknownWav3::ms_iUnknown1))
        return;
    poSound->f_bChangeState(CUnknownWav3::ms_iUnknown4, CUnknownWav3::ms_iUnknown2);
}

bool usnd::CUnknownWav4::fv_bUnknown24(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    return (poSound->m_lState & (CUnknownWav3::ms_iUnknown20 | CUnknownWav3::ms_iUnknown10)) == 0 ? true : false;
}

void usnd::CUnknownWav4::fv_vUnknown28(float f_Volume, void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    if (f_Volume < 0.0f)
        poSound->m_fVolume = 0.0f;
    else if (f_Volume > 1.0f)
        poSound->m_fVolume = 1.0f;
    else
        poSound->m_fVolume = f_Volume;
}

float usnd::CUnknownWav4::fv_fUnknown2C(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    return poSound->f_fGetVolume();
}

void usnd::CUnknownWav4::fv_vUnknown30(float f_Pitch, void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    poSound->m_fPitch = f_Pitch;
}

float usnd::CUnknownWav4::fv_fUnknown34(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    return poSound->f_fGetPitch();
}

void usnd::CUnknownWav4::fv_vUnknown38(float f_Pan, void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    poSound->m_fPan = f_Pan;
}

float usnd::CUnknownWav4::fv_fUnknown3C(void *pv_Handle)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)pv_Handle;

    return poSound->f_fGetPan();
}

void usnd::CUnknownWav4::FUN_00429458(bool bLoop)
{
    m_poSamples->f_vSetLoop(bLoop);
}
