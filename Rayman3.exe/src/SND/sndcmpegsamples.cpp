#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknownMpeg1::CUnknownMpeg1(CSrcFlow *po_Flow)
{
    m_poFlow = po_Flow;
}

unsigned int usnd::CUnknownMpeg1::fv_uiRead(void *pv_Data, unsigned int uiSize)
{
    return m_poFlow->fv_uiRead(pv_Data, 1, uiSize) ? uiSize : 0;
}

usnd::CUnknownMpeg3::CUnknownMpeg3(CSrcFlow *po_Flow, const sUnknownWav0 &ro_Format, unsigned int uiNbSamples)
    : m_poDecoder(NULL), m_poReader(NULL), m_uiNbSamples(uiNbSamples), m_uiPos(0)
{
    m_poDecoder = new CUnknownMpeg2;
    m_poReader = new CUnknownMpeg1(po_Flow);
    if (!m_poDecoder->FUN_00433450(m_poReader, uiNbSamples))
    {
        delete m_poDecoder;
        m_poDecoder = NULL;
    }
}

usnd::CUnknownMpeg3::~CUnknownMpeg3()
{
    delete m_poReader;
    if (m_poDecoder)
    {
        m_poDecoder->FUN_00433a40();
        delete m_poDecoder;
    }
}

void usnd::CUnknownMpeg3::fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (m_poDecoder)
    {
        if (m_uiPos == m_uiNbSamples)
            return;
        usnd_memset(ro_Data.m_pvData, 0, ro_Data.m_p_stFormat->m_uwNbBlockBytes * ro_Data.m_uiNbSamples);

        unsigned int uiNb = m_poDecoder->FUN_004335d0(ro_Data.f_pvGetData(), ro_Data.f_roGetFormat().m_uiNbChannels);

        if (!uiNb)
        {
            ro_Data.m_uiNbSamples = 0;
            if (pi_End)
                *pi_End = 1;
            m_uiPos = m_uiNbSamples;
            return;
        }
        if (uiNb == 576)
        {
            void *pv_Data = ro_Data.f_pvGetSample(576);

            uiNb = m_poDecoder->FUN_004335d0(pv_Data, ro_Data.m_p_stFormat->m_uiNbChannels) + 576;
        }
        m_uiPos += uiNb;
        if (m_uiPos > m_uiNbSamples)
        {
            ro_Data.m_uiNbSamples = m_uiNbSamples - m_uiPos + 1152;
            m_uiPos = m_uiNbSamples;
        }
        else
        {
            if (pi_End)
                *pi_End = 0;
            return;
        }
    }
    else
        ro_Data.m_uiNbSamples = 0;
    if (pi_End)
        *pi_End = 1;
}

void usnd::CUnknownMpeg3::FUN_0042bc80(CSrcFlow *po_Flow, unsigned int uiNbSamples)
{
    if (m_poDecoder)
    {
        m_uiPos = 0;
        m_uiNbSamples = uiNbSamples;
        m_poDecoder->FUN_00433a40();
        delete m_poReader;
        m_poReader = new CUnknownMpeg1(po_Flow);
        if (!m_poDecoder->FUN_00433450(m_poReader, m_uiNbSamples))
        {
            delete m_poDecoder;
            m_poDecoder = NULL;
        }
    }
}
