#include "SND/sndsampledata.hpp"

using namespace usnd;

static unsigned int DAT_005b9f68 = 1152;
static float        DAT_005b9f6c = 16.0f;

static inline unsigned int fs_uiRead(CSrcFlow *po_Flow, void *pv_Data, unsigned short uwNbBlockBytes, unsigned int uiNbBlocks)
{
    return po_Flow->fv_uiRead(pv_Data, uwNbBlockBytes, uiNbBlocks);
}

usnd::CUnknownSmp7::CUnknownSmp7(const sUnknownWav0 &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos, unsigned int uiSkip)
    : m_uiNbSamples(uiNbSamples), m_uiSkip(uiSkip), m_uiPos(0), m_poFlow(po_Flow), m_oFormat(ro_Format), m_poDecoder(NULL)
{
    fv_uiSetPos(uiPos);
}

usnd::CUnknownSmp7::~CUnknownSmp7()
{
    if (m_poDecoder)
        delete m_poDecoder;
    if (m_poFlow)
        delete m_poFlow;
}

void usnd::CUnknownSmp7::fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (m_poDecoder)
        m_poDecoder->fv_vGetData(ro_Data, uiUnknown, pi_End);
    else
    {
        ro_Data.m_uiNbSamples = 0;
        if (pi_End)
            *pi_End = 1;
    }
}

unsigned int usnd::CUnknownSmp7::fv_uiSetPos(unsigned int uiPos)
{
    CSrcFlow *po_Flow = m_poFlow;

    if (po_Flow)
    {
        unsigned int uiNbFrames = (uiPos + m_uiSkip) / DAT_005b9f68;
        unsigned int uiOffset = (unsigned int)(uiNbFrames / (m_oFormat.m_uwNbBlockBytes * m_oFormat.m_uiFrequency / DAT_005b9f6c));
        unsigned int uiSkip = m_uiSkip - uiNbFrames * DAT_005b9f68 + uiPos;
        unsigned int uiResult = po_Flow->fv_uiSetPos(uiOffset, CFlow::E_Begin);

        if (m_poDecoder)
            delete m_poDecoder;
        m_poDecoder = new CUnknownMpeg4(m_poFlow, m_oFormat, m_uiNbSamples - uiPos, uiSkip);
        if (uiResult != 0xFFFFFFFF)
        {
            m_uiPos = uiPos;
            return uiPos;
        }
    }
    m_uiPos = m_uiNbSamples;
    return m_uiPos;
}

usnd::CUnknownSmp6::CUnknownSmp6(const sUnknownWav0 &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiSize, int iUnknown)
    : m_poDecoder(NULL), m_uiNbSamples(uiNbSamples), m_uiPos(0), m_oFormat(ro_Format), m_poReader(NULL), m_poFlow(po_Flow)
{
    m_poReader = new CUnknownAdpcm0(m_poFlow, iUnknown);
    m_poDecoder = new CUnknownAdpcm1(m_poReader);
    m_poDecoder->FUN_00426240();

    sUnknownAdpcm2 st_Format;

    st_Format.m_uiFrequency = m_oFormat.m_uiFrequency;
    st_Format.m_uwNbChannels = (unsigned short)m_oFormat.m_uiNbChannels;
    st_Format.m_uwNbBits = m_oFormat.m_ucNbBits;
    if (!m_poDecoder->FUN_004261e0(&st_Format))
    {
        delete m_poDecoder;
        m_poDecoder = NULL;
        delete m_poReader;
        m_poReader = NULL;
    }
}

usnd::CUnknownSmp6::~CUnknownSmp6()
{
    if (m_poDecoder)
    {
        delete m_poDecoder;
        delete m_poReader;
    }
    if (m_poFlow)
        delete m_poFlow;
}

void usnd::CUnknownSmp6::fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNbDone = 0;

    if (m_poDecoder)
    {
        unsigned int uiRest = m_uiNbSamples - m_uiPos;
        unsigned char *p_ucData = (unsigned char *)ro_Data.m_pvData;
        unsigned int uiNbSamples = ro_Data.m_uiNbSamples;
        bool bEnd = false;

        if (uiNbSamples >= uiRest)
            uiNbSamples = uiRest;
        while (!bEnd && uiNbDone < uiNbSamples)
        {
            sUnknownAdpcm3 st_Dest;
            unsigned int uiNb;

            st_Dest.m_pvData = p_ucData + m_oFormat.m_uwNbBlockBytes * uiNbDone;
            st_Dest.m_uiNb = uiNbDone + 1536 < uiNbSamples ? 1536 : uiNbSamples - uiNbDone;

            int iResult = m_poDecoder->FUN_00426470(&st_Dest, &uiNb, 0);

            m_uiPos += uiNb;
            bEnd = iResult == 4 || m_uiPos == m_uiNbSamples;
            if (pi_End)
                *pi_End = bEnd ? 1 : 0;
            uiNbDone += uiNb;
        }
        ro_Data.m_uiNbSamples = uiNbDone;
    }
    else
    {
        ro_Data.m_uiNbSamples = 0;
        if (pi_End)
            *pi_End = 1;
    }
}

unsigned int usnd::CUnknownSmp6::fv_uiSetPos(unsigned int uiPos)
{
    m_poDecoder->FUN_004263a0(uiPos);
    m_uiPos = m_poDecoder->FUN_004263e0();
    return m_uiPos;
}

usnd::CUnknownSmp5::CUnknownSmp5(const sUnknownWav0 &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos)
    : m_uiNbSamples(uiNbSamples), m_uiPos(0), m_oFormat(ro_Format), m_poFlow(po_Flow)
{
    fv_uiSetPos(uiPos);
}

usnd::CUnknownSmp5::~CUnknownSmp5()
{
    if (m_poFlow)
        delete m_poFlow;
}

void usnd::CUnknownSmp5::fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNb = 0;
    unsigned int uiRest = m_uiNbSamples - m_uiPos;

    if (uiRest)
    {
        uiNb = uiRest < ro_Data.m_uiNbSamples ? uiRest : ro_Data.m_uiNbSamples;
        uiNb = fs_uiRead(m_poFlow, ro_Data.m_pvData, ro_Data.m_p_stFormat->m_uwNbBlockBytes, uiNb);
        m_uiPos = m_poFlow->fv_bIsEnd() ? m_uiNbSamples : m_uiPos + uiNb;
    }
    if (pi_End)
        *pi_End = m_uiPos == m_uiNbSamples ? 1 : 0;
    ro_Data.m_uiNbSamples = uiNb;
}

unsigned int usnd::CUnknownSmp5::fv_uiSetPos(unsigned int uiPos)
{
    if (m_poFlow && m_poFlow->fv_uiSetPos(m_oFormat.m_uwNbBlockBytes * uiPos, CFlow::E_Begin) != 0xFFFFFFFF)
    {
        m_uiPos = uiPos;
        return uiPos;
    }
    m_uiPos = m_uiNbSamples;
    return m_uiPos;
}

usnd::CUnknownAdpcm0::CUnknownAdpcm0(CSrcFlow *po_Flow, unsigned int uiSize) : m_poFlow(po_Flow), m_uiStart(0), m_uiSize(uiSize), m_uiPos(0)
{
    m_uiStart = m_poFlow->fv_uiGetPos();
}

unsigned int usnd::CUnknownAdpcm0::FUN_00426040(void *pv_Data, unsigned int uiSize)
{
    if (m_uiPos >= m_uiSize)
        return 0;

    unsigned int uiPart = m_uiSize - m_uiPos;

    if (uiPart >= uiSize)
        uiPart = uiSize;

    unsigned int uiNbRead = m_poFlow->fv_uiRead(pv_Data, 1, uiPart);

    usnd_memset((unsigned char *)pv_Data + (uiSize - uiNbRead), 0, uiSize - uiNbRead);
    m_uiPos += uiNbRead;
    return uiNbRead;
}

unsigned int usnd::CUnknownAdpcm0::FUN_004260a0(void)
{
    return m_uiSize;
}

unsigned int usnd::CUnknownAdpcm0::FUN_004260b0(void)
{
    return m_uiPos;
}

unsigned int usnd::CUnknownAdpcm0::FUN_004260c0(unsigned int uiPos)
{
    m_poFlow->fv_uiSetPos(m_uiStart + uiPos, CFlow::E_Begin);
    m_uiPos = uiPos;
    return uiPos;
}
