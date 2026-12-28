#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknownWav4::CUnknownWav4(unsigned int uiNbSamples, const sUnknownWav0 &ro_Format, bool bLoop)
    : m_uiUnknown4(0xFFFFFFFF), m_poSource(NULL), m_poSamples(NULL), m_poSounds(NULL)
{
    m_poSamples = new CUnknownWav11(uiNbSamples, ro_Format, bLoop);
}

usnd::CUnknownWav4::~CUnknownWav4()
{
    f_vUnknownStopAll();
    m_poSamples->f_vRemoveUser();
}

bool usnd::CUnknownWav4::FUN_00428afc(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = m_poSounds;

    while (poSound && poSound != (CUnknownWav3 *)uiChannel)
        poSound = poSound->m_poNext;
    return poSound != NULL ? true : false;
}

void usnd::CUnknownWav4::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2)
{
    m_poSource = po_Source;
    m_uiUnknown4 = uiUnknown;
}

bool usnd::CUnknownWav4::fv_bUnknown48(void)
{
    void *pvData = m_poSamples->f_p_ucGetData();

    if (!pvData)
        return false;

    CWaveBlock stData(pvData, m_poSamples->f_oGetFormat(), m_poSamples->f_uiGetNbSamples());
    int iEnd = 0;

    m_poSource->fv_vPull(stData, m_uiUnknown4, &iEnd);
    if (stData.f_uiGet())
        return true;
    return false;
}

unsigned int usnd::CUnknownWav4::fv_uiOpenChannel(void)
{
    CUnknownWav3 *poSound = new CUnknownWav3(m_poSamples);

    poSound->m_poNext = m_poSounds;
    if (poSound->m_poNext)
        m_poSounds->m_poPrev = poSound;
    m_poSounds = poSound;
    return (unsigned int)poSound;
}

void usnd::CUnknownWav4::fv_vCloseChannel(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;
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

bool usnd::CUnknownWav4::fv_bPlay(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    return poSound->f_bStart();
}

bool usnd::CUnknownWav4::fv_bSetEopCB(unsigned int uiChannel, void (*pfn_vProc)(void *), void *pv_User)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    poSound->m_poProc = new CUnknownWav12(pfn_vProc, pv_User);
    return true;
}

void usnd::CUnknownWav4::fv_vStop(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    poSound->f_vStop();
}

void usnd::CUnknownWav4::fv_vPause(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    if (poSound->f_bChangeState(CUnknownWav3::ms_iUnknown2, CUnknownWav3::ms_iUnknown4))
        return;
    poSound->f_bChangeState(CUnknownWav3::ms_iUnknown1, CUnknownWav3::ms_iUnknown8);
}

void usnd::CUnknownWav4::fv_vResume(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    if (poSound->f_bChangeState(CUnknownWav3::ms_iUnknown8, CUnknownWav3::ms_iUnknown1))
        return;
    poSound->f_bChangeState(CUnknownWav3::ms_iUnknown4, CUnknownWav3::ms_iUnknown2);
}

bool usnd::CUnknownWav4::fv_bIsPlaying(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    return (poSound->m_lState & (CUnknownWav3::ms_iUnknown20 | CUnknownWav3::ms_iUnknown10)) == 0 ? true : false;
}

void usnd::CUnknownWav4::fv_vSetVol(float f_Volume, unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    if (f_Volume < 0.0f)
        poSound->m_fVolume = 0.0f;
    else if (f_Volume > 1.0f)
        poSound->m_fVolume = 1.0f;
    else
        poSound->m_fVolume = f_Volume;
}

float usnd::CUnknownWav4::fv_fGetVol(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    return poSound->f_fGetVolume();
}

void usnd::CUnknownWav4::fv_vSetPitch(float f_Pitch, unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    poSound->m_fPitch = f_Pitch;
}

float usnd::CUnknownWav4::fv_fGetPitch(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    return poSound->f_fGetPitch();
}

void usnd::CUnknownWav4::fv_vSetPan(float f_Pan, unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    poSound->m_fPan = f_Pan;
}

float usnd::CUnknownWav4::fv_fGetPan(unsigned int uiChannel)
{
    CUnknownWav3 *poSound = (CUnknownWav3 *)uiChannel;

    return poSound->f_fGetPan();
}

void usnd::CUnknownWav4::FUN_00429458(bool bLoop)
{
    m_poSamples->f_vSetLoop(bLoop);
}
