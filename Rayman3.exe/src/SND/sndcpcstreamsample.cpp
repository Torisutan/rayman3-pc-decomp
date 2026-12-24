#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknownWav15::CUnknownWav15(const sUnknownWav0 &ro_Format, unsigned int uiMilliSeconds)
    : m_oFormat(ro_Format), m_uiUnknown14(0xFFFFFFFF), m_uiNbSamples(ro_Format.m_uiFrequency * uiMilliSeconds / 1000), m_poSound(NULL), m_poSamples(NULL)
{
}

usnd::CUnknownWav15::~CUnknownWav15()
{
    if (m_poSound)
        fv_vUnknownC(m_poSound);
}

unsigned int usnd::CUnknownWav15::FUN_0041c940(void *pv_Data)
{
    int iEnd = 0;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    sUnknownSmp0 st_Data(p_ucData, m_oFormat, m_uiNbSamples);

    m_poSource->fv_vGetData(st_Data, m_uiUnknown14, &iEnd);

    unsigned int uiBlock = m_oFormat.m_uwNbBlockBytes;
    unsigned int uiNbSamples = st_Data.m_uiNbSamples;

    if (uiNbSamples != m_uiNbSamples)
    {
        usnd_memset(p_ucData + uiNbSamples * uiBlock, 0, (m_uiNbSamples - uiNbSamples) * uiBlock);
        if (iEnd != 1)
            uiNbSamples = m_uiNbSamples;
    }
    if (iEnd == 1 && !uiNbSamples)
        return 0;
    return m_uiNbSamples * uiBlock;
}

void usnd::CUnknownWav15::fv_vUnknown0(CUnknownSmp0 *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown14 = uiUnknown;
}

void *usnd::CUnknownWav15::fv_pvUnknown8(void)
{
    m_poSamples = new CUnknownWav11(m_uiNbSamples, m_oFormat, true);
    m_poSound = new CUnknownWav14(m_poSamples);
    return m_poSound;
}

void usnd::CUnknownWav15::fv_vUnknownC(void *pv_Handle)
{
    fv_vUnknown18(pv_Handle);
    m_poSound->m_bUnknown10 = true;
    m_poSamples->f_vRemoveUser();
    m_poSound = NULL;
}

bool usnd::CUnknownWav15::fv_bUnknown14(void *pv_Handle)
{
    return m_poSound->f_bStart(this);
}

bool usnd::CUnknownWav15::fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    CUnknownWav14 *po_Sound = m_poSound;

    po_Sound->m_poProc = new CUnknownWav12(pfn_vProc, pv_User);
    return true;
}

void usnd::CUnknownWav15::fv_vUnknown18(void *pv_Handle)
{
    CUnknownWav14 *po_Sound = m_poSound;

    po_Sound->f_vSetStream(NULL);
    po_Sound->f_vStop();
}

void usnd::CUnknownWav15::fv_vUnknown1C(void *pv_Handle)
{
    m_poSound->m_bSilent = true;
}

void usnd::CUnknownWav15::fv_vUnknown20(void *pv_Handle)
{
    m_poSound->m_bSilent = false;
}

bool usnd::CUnknownWav15::fv_bUnknown24(void *pv_Handle)
{
    return m_poSound->m_poStream && (m_poSound->m_lState & (CUnknownWav14::ms_iUnknown20 | CUnknownWav14::ms_iUnknown10)) == 0;
}

void usnd::CUnknownWav15::fv_vUnknown28(float f_Volume, void *pv_Handle)
{
    CUnknownWav14 *po_Sound = m_poSound;

    if (f_Volume < 0.0f)
        po_Sound->m_fVolume = 0.0f;
    else if (f_Volume > 1.0f)
        po_Sound->m_fVolume = 1.0f;
    else
        po_Sound->m_fVolume = f_Volume;
}

float usnd::CUnknownWav15::fv_fUnknown2C(void *pv_Handle)
{
    return m_poSound->m_fVolume;
}

void usnd::CUnknownWav15::fv_vUnknown30(float f_Pitch, void *pv_Handle)
{
    m_poSound->m_fPitch = f_Pitch;
}

float usnd::CUnknownWav15::fv_fUnknown34(void *pv_Handle)
{
    return m_poSound->m_fPitch;
}

void usnd::CUnknownWav15::fv_vUnknown38(float f_Pan, void *pv_Handle)
{
    m_poSound->m_fPan = f_Pan;
}

float usnd::CUnknownWav15::fv_fUnknown3C(void *pv_Handle)
{
    return m_poSound->m_fPan;
}
