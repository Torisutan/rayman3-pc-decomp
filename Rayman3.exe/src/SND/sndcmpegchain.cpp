#include <stdio.h>
#include "SND/sndsampledata.hpp"

using namespace usnd;

const int usnd::sUnknownWav0::ms_iUnknown1 = 1;
const int usnd::sUnknownWav0::ms_iUnknown2 = 2;
const int usnd::sUnknownWav0::ms_iUnknown6 = 0x55;

usnd::CUnknownMpeg4::CUnknownMpeg4(CSrcFlow *po_Flow, const sUnknownWav0 &ro_Format, unsigned int uiNbSamples, unsigned int uiSkip)
    : m_uiNbSamples(uiNbSamples), m_uiSkip(uiSkip), m_uiStart(po_Flow->fv_uiGetPos()), m_oBuffer(ro_Format, 1152, 2), m_oSkip(uiSkip), m_oBlocks(1152), m_oMpeg(po_Flow, ro_Format, uiNbSamples + uiSkip), m_poFlow(po_Flow)
{
    char a256_cText[256];

    sprintf(a256_cText, "Offset = %i, Size = %i\n", uiSkip, uiNbSamples);
    m_oBlocks.f_vConnect(&m_oSkip);
    m_oSkip.f_vConnect(&m_oBuffer);
    m_oBuffer.f_vConnect(&m_oMpeg);
}

void usnd::CUnknownSmp13::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2)
{
    m_poSource = po_Source;
    m_uiUnknown8 = uiUnknown;
}

void usnd::CUnknownSmp13::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNbSamples = ro_Data.m_uiNbSamples;
    unsigned char *p_ucData = (unsigned char *)ro_Data.m_pvData;

    while (uiNbSamples > m_uiNbSamples)
    {
        CWaveBlock st_Data;

        st_Data.m_pvData = p_ucData;
        st_Data.m_uiNbSamples = m_uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vPull(st_Data, m_uiUnknown8, pi_End);
        if (st_Data.m_uiNbSamples != m_uiNbSamples)
        {
            ro_Data.m_uiNbSamples += st_Data.m_uiNbSamples - uiNbSamples;
            return;
        }
        uiNbSamples -= m_uiNbSamples;
        p_ucData += m_uiNbSamples * ro_Data.m_p_stFormat->m_uwNbBlockBytes;
    }

    CWaveBlock st_Data;

    st_Data.m_pvData = p_ucData;
    st_Data.m_uiNbSamples = uiNbSamples;
    st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
    m_poSource->fv_vPull(st_Data, m_uiUnknown8, pi_End);
    if (st_Data.m_uiNbSamples != uiNbSamples)
        ro_Data.m_uiNbSamples += st_Data.m_uiNbSamples - uiNbSamples;
}

void usnd::CUnknownSmp14::fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2)
{
    m_poSource = po_Source;
    m_uiUnknown8 = uiUnknown;
}

unsigned int usnd::CUnknownMpeg4::fv_uiSetPos(unsigned int uiPos)
{
    unsigned int uiNewPos = m_poFlow->fv_uiSetPos(m_uiStart + uiPos, CFlow::E_Begin) - m_uiStart;

    m_oBuffer.f_vUnknownReset();
    m_oSkip.f_vUnknownReset(m_uiSkip);
    m_oMpeg.FUN_0042bc80(m_poFlow, m_uiNbSamples + m_uiSkip);
    return uiNewPos;
}

usnd::CUnknownMpeg4::~CUnknownMpeg4()
{
}

static inline void fs_vGetData(CPulledBox *po_Source, CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    po_Source->fv_vPull(ro_Data, uiUnknown, pi_End);
}

void usnd::CUnknownMpeg4::fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    fs_vGetData(&m_oBlocks, ro_Data, uiUnknown, pi_End);
}
