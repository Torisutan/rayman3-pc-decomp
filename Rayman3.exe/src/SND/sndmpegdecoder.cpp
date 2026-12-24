#include "SND/sndsampledata.hpp"

using namespace usnd;

void usnd::FUN_00433320(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    for (unsigned int i = 0; i < uiNb; i++)
    {
        if (p_fSource[i] > 1.0f)
            p_wDest[i] = 32767;
        else if (p_fSource[i] < -1.0f)
            p_wDest[i] = -32767;
        else
            p_wDest[i] = (short)(p_fSource[i] * 32767.0f);
    }
}

void usnd::FUN_00433390(short *p_wDest, const float *p_fSource, unsigned int uiNb)
{
    for (unsigned int i = 0; i < uiNb; i++)
    {
        float fLeft = p_fSource[2 * i] * 16384.0f;
        float fRight = p_fSource[2 * i + 1] * 16384.0f;

        p_wDest[i] = (short)(fLeft + fRight);
    }
}

usnd::CUnknownMpeg2::CUnknownMpeg2(void)
{
    m_bOpen = false;
    m_iUnknown4 = 0;
    m_poFilter1 = NULL;
    m_poFilter2 = NULL;
    m_poBuffer = NULL;
    m_poLayer3 = NULL;
    m_poStream = NULL;
    m_poHeader = NULL;
    m_bEnd = false;
    m_poArgs = &m_oArgs;
}

usnd::CUnknownMpeg2::~CUnknownMpeg2()
{
}

bool usnd::CUnknownMpeg2::FUN_00433450(CUnknownMpeg0 *po_Reader, unsigned int uiUnknown)
{
    m_bOpen = true;
    m_bEnd = false;
    m_poStream = new Ibitstream(po_Reader, uiUnknown);
    m_poHeader = new Header;
    if (!m_poHeader->read_header(m_poStream, &m_poCrc))
        return false;
    m_poCrc = NULL;
    m_iChannels = both;
    m_bEnd = false;
    m_uiLayer = m_poHeader->layer();
    m_iMode = m_poHeader->mode();
    if (m_iMode == single_channel)
        m_iChannels = left;
    m_poFilter1 = new SynthesisFilter(0, 32768.0f);
    if (m_iMode != single_channel && m_iChannels == both)
        m_poFilter2 = new SynthesisFilter(1, 32768.0f);
    m_poArgs->MPEGheader = m_poHeader;
    m_poArgs->which_c = m_iChannels;
    m_poBuffer = create_obuffer(m_poArgs);
    if (!m_poBuffer)
    {
        delete m_poFilter1;
        delete m_poFilter2;
        return false;
    }
    if (m_uiLayer == 3)
        m_poLayer3 = new LayerIII_Decoder(m_poStream, m_poHeader, m_poFilter1, m_poFilter2, m_poBuffer, m_iChannels);
    return true;
}

unsigned int usnd::CUnknownMpeg2::FUN_004335d0(void *pv_Data, unsigned int uiNbChannels)
{
    Subband *ap_oSubBands[32];
    bool bReadReady = false;
    bool bWriteReady = false;
    unsigned int uiNbSubBands;
    unsigned int i;
    unsigned int uiSize;
    unsigned int uiNbSamples;
    float *p_fSamples;

    if (m_bEnd)
        return 0;
    if (m_poHeader->layer() != m_uiLayer)
    {
        if (m_poHeader->layer() == 3)
            m_poLayer3 = new LayerIII_Decoder(m_poStream, m_poHeader, m_poFilter1, m_poFilter2, m_poBuffer, m_iChannels);
        else if (m_uiLayer == 3)
        {
            delete m_poLayer3;
            m_poLayer3 = NULL;
        }
        m_uiLayer = m_poHeader->layer();
    }
    if (m_uiLayer != 3)
    {
        uiNbSubBands = m_poHeader->number_of_subbands();
        m_iMode = m_poHeader->mode();
        if (m_uiLayer == 1)
        {
            if (m_iMode == single_channel)
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new SubbandLayer1(i);
            }
            else if (m_iMode == joint_stereo)
            {
                for (i = 0; i < m_poHeader->intensity_stereo_bound(); i++)
                    ap_oSubBands[i] = new SubbandLayer1Stereo(i);
                for (; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new SubbandLayer1IntensityStereo(i);
            }
            else
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new SubbandLayer1Stereo(i);
            }
        }
        else
        {
            if (m_iMode == single_channel)
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new SubbandLayer2(i);
            }
            else if (m_iMode == joint_stereo)
            {
                for (i = 0; i < m_poHeader->intensity_stereo_bound(); i++)
                    ap_oSubBands[i] = new SubbandLayer2Stereo(i);
                for (; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new SubbandLayer2IntensityStereo(i);
            }
            else
            {
                for (i = 0; i < uiNbSubBands; i++)
                    ap_oSubBands[i] = new SubbandLayer2Stereo(i);
            }
        }
        for (i = 0; i < uiNbSubBands; i++)
            ap_oSubBands[i]->read_allocation(m_poStream, m_poHeader, m_poCrc);
        if (m_uiLayer == 2)
        {
            for (i = 0; i < uiNbSubBands; i++)
                ((SubbandLayer2 *)ap_oSubBands[i])->read_scalefactor_selection(m_poStream, m_poCrc);
        }
        if (!m_poCrc || m_poHeader->checksum_ok())
        {
            for (i = 0; i < uiNbSubBands; i++)
                ap_oSubBands[i]->read_scalefactor(m_poStream, m_poHeader);
            do
            {
                for (i = 0; i < uiNbSubBands; i++)
                    bReadReady = ap_oSubBands[i]->read_sampledata(m_poStream);
                do
                {
                    for (i = 0; i < uiNbSubBands; i++)
                        bWriteReady = ap_oSubBands[i]->put_next_sample(m_iChannels, m_poFilter1, m_poFilter2);
                    m_poFilter1->calculate_pcm_samples(m_poBuffer);
                    if (m_iChannels == both && m_iMode != single_channel)
                        m_poFilter2->calculate_pcm_samples(m_poBuffer);
                } while (!bWriteReady);
            } while (!bReadReady);
            m_poBuffer->write_buffer(1);
        }
        for (i = 0; i < uiNbSubBands; i++)
            delete ap_oSubBands[i];
    }
    else
        m_poLayer3->decode();
    if (!m_poHeader->read_header(m_poStream, &m_poCrc))
        m_bEnd = true;
    p_fSamples = m_poBuffer->FUN_0043a5b0(&uiSize);
    switch (m_poHeader->mode())
    {
    case stereo:
    case joint_stereo:
    case dual_channel:
        uiNbSamples = uiSize / 8;
        switch (uiNbChannels)
        {
        case 1:
            FUN_00433390((short *)pv_Data, p_fSamples, uiNbSamples);
            break;
        case 2:
            FUN_00433320((short *)pv_Data, p_fSamples, uiNbSamples * 2);
            break;
        }
        break;
    case single_channel:
        uiNbSamples = uiSize / 4;
        switch (uiNbChannels)
        {
        case 1:
            FUN_00433320((short *)pv_Data, p_fSamples, uiNbSamples);
            break;
        case 2:
            FUN_00433390((short *)pv_Data, p_fSamples, uiNbSamples);
            break;
        }
        break;
    }
    return uiNbSamples;
}

void usnd::CUnknownMpeg2::FUN_00433a40(void)
{
    delete m_poBuffer;
    delete m_poFilter1;
    delete m_poFilter2;
    delete m_poLayer3;
    if (m_bOpen)
    {
        delete m_poStream;
        m_poStream = NULL;
        delete m_poHeader;
        m_poHeader = NULL;
    }
}
