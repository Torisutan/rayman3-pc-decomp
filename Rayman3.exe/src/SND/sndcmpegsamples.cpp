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
