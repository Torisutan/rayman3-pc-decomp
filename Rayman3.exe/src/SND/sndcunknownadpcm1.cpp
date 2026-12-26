#include "SND/sndsampledata.hpp"

using namespace usnd;

extern "C" void *FUN_0040e000(void *pv_Dest, const void *pv_Src, unsigned int uiSize);
extern "C" void *FUN_0040e030(void *pvPtr, unsigned int uiSize);

usnd::CUnknownAdpcm1::CUnknownAdpcm1(CUnknownAdpcm0 *po_Reader)
{
    m_poReader = po_Reader;
    m_bUnknown3C = false;
    m_uiNbSampleBytes = 0;
    m_bHeaderRead = false;
    m_bStateRead = false;
    m_pvUnknown5C = NULL;
    m_pvUnknown64 = NULL;
    m_p_ucPart = NULL;
    m_stBlock.m_pvData = NULL;
    m_pvSamples = NULL;
    m_uiBlock = 0;
    m_uiUnknown68 = 0;
    m_uiUnknown60 = 0;
    m_stBlock.m_uiSize = 0;
    m_uiNbPartBytes = 0;
    m_uiPos = 0;
    m_bPosSet = false;
    m_iNbSkip = 0;
    m_uiStateBlock = 0;
    m_iUnknownC0 = 0;
    m_p_stParams = (sUnknownAdpcm5 *)usnd_malloc(sizeof(sUnknownAdpcm5));
    m_p_stStates = NULL;
}

usnd::CUnknownAdpcm1::~CUnknownAdpcm1()
{
    if (m_stBlock.m_pvData)
        usnd_free(m_stBlock.m_pvData);
    if (m_pvSamples)
        usnd_free(m_pvSamples);
    if (m_pvUnknown5C)
        usnd_free(m_pvUnknown5C);
    if (m_pvUnknown64)
        usnd_free(m_pvUnknown64);
    if (m_p_ucPart)
        usnd_free(m_p_ucPart);
    if (m_p_stParams)
        usnd_free(m_p_stParams);
    if (m_p_stStates)
        usnd_free(m_p_stStates);
}

bool usnd::CUnknownAdpcm1::FUN_004261e0(sUnknownAdpcm2 *p_stFormat)
{
    bool bReturn = true;

    if (p_stFormat->m_uwNbBits == 16)
        m_uiNbSampleBytes = p_stFormat->m_uwNbChannels * 2;
    else
        bReturn = false;
    m_p_stStates = (sUnknownAdpcm6 *)usnd_malloc(p_stFormat->m_uwNbChannels * sizeof(sUnknownAdpcm6));
    m_stFormat.m_uiFrequency = p_stFormat->m_uiFrequency;
    m_stFormat.m_uwNbChannels = p_stFormat->m_uwNbChannels;
    m_stFormat.m_uwNbBits = p_stFormat->m_uwNbBits;
    return bReturn;
}

void usnd::CUnknownAdpcm1::FUN_00426240(void)
{
    m_iState = 0;
    m_bUnknown3C = false;
    m_uiNbSampleBytes = 0;
    m_bHeaderRead = false;
    m_bStateRead = false;
    m_uiBlock = 0;
    m_uiNbPartBytes = 0;
    m_uiPos = 0;
    m_bPosSet = false;
    m_iNbSkip = 0;
    m_uiStateBlock = 0;
    m_iUnknownC0 = 0;
}

bool usnd::CUnknownAdpcm1::FUN_00426280(void)
{
    m_p_stParams->m_uiNbBits = 4;
    m_p_stParams->m_uiNbChannels = 1;
    m_p_stParams->m_uiUnknown0 = 1;
    m_bHeaderRead = true;

    unsigned int uiSize = m_p_stParams->m_uiNbBlockValues * 8 / m_p_stParams->m_uiNbBits;

    if (m_stBlock.m_uiSize != uiSize)
    {
        m_stBlock.m_uiSize = uiSize;
        if (m_stBlock.m_pvData == NULL)
            m_stBlock.m_pvData = usnd_malloc(uiSize);
        else
            m_stBlock.m_pvData = FUN_0040e030(m_stBlock.m_pvData, uiSize);
        if (m_stBlock.m_pvData == NULL)
            return false;
        m_uiNbSamples = 0;
        if (m_pvSamples == NULL)
            m_pvSamples = usnd_malloc(m_stBlock.m_uiSize * 8 / m_p_stParams->m_uiNbBits * m_uiNbSampleBytes + 8);
        else
            m_pvSamples = FUN_0040e030(m_pvSamples, m_stBlock.m_uiSize * 8 / m_p_stParams->m_uiNbBits * m_uiNbSampleBytes + 8);
        if (m_pvSamples == NULL)
            return false;
    }
    for (int i = 0; i < m_stFormat.m_uwNbChannels; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            m_p_stStates[i].m_a4_wUnknown20[j] = 0;
            m_p_stStates[i].m_a5_wUnknown28[j] = 0;
            m_p_stStates[i].m_a4_wUnknown18[j] = 0;
        }
        m_p_stStates[i].m_iUnknown4 = 5;
        m_p_stStates[i].m_wUnknown10 = 0;
        m_p_stStates[i].m_wUnknown12 = 0;
        m_p_stStates[i].m_iUnknown8 = 0;
        m_p_stStates[i].m_iUnknownC = 0;
    }
    return true;
}

void usnd::CUnknownAdpcm1::FUN_004263a0(unsigned int uiPos)
{
    FUN_00426400(0);
    m_bPosSet = true;
    m_iNbSkip = uiPos;
    m_bHeaderRead = false;
    m_uiNbSamples = 0;
    m_uiPos = uiPos;
    m_iUnknownC0 = 0;
}

unsigned int usnd::CUnknownAdpcm1::FUN_004263e0(void)
{
    if (m_iState == 2 || m_uiPos > m_stHeader.m_uiUnknown4 * m_uiNbSampleBytes)
        return 0xFFFE0000;
    return m_uiPos;
}

unsigned int usnd::CUnknownAdpcm1::FUN_00426400(unsigned int uiPos)
{
    return m_poReader->FUN_004260c0(uiPos);
}

int usnd::CUnknownAdpcm1::FUN_00426410(sUnknownAdpcm7 *p_stDest, unsigned int *p_uiNbRead, void *pv_Unknown)
{
    unsigned int uiNbRead = m_poReader->FUN_00426040(p_stDest->m_pvData, p_stDest->m_uiSize);

    *p_uiNbRead = uiNbRead;
    if (uiNbRead != p_stDest->m_uiSize)
        return 4;

    int iRest = m_poReader->FUN_004260a0() - m_poReader->FUN_004260b0();

    if (iRest <= 5000)
        return iRest != 0 ? 5 : 4;
    return 0;
}
