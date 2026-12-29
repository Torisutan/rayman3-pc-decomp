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

int usnd::CUnknownAdpcm1::FUN_00426470(sUnknownAdpcm3 *p_stDest, unsigned int *p_uiNbDone, int iUnknown)
{
    unsigned int uiNb = p_stDest->m_uiNb;
    unsigned int uiNbRead = 0;
    int a6_iFirst[6] = { 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000 };
    int iResult = -1;
    int iLast = -1;
    int i;

    if (m_iState == 2)
    {
        *p_uiNbDone = 0;
        return 2;
    }
    if (m_iState == 1)
    {
        *p_uiNbDone = 0;
        return 1;
    }

    if (!m_bHeaderRead)
    {
        sUnknownAdpcm7 st_Header;

        st_Header.m_pvData = &m_stHeader;
        st_Header.m_uiSize = sizeof(m_stHeader);
        iResult = FUN_00426410(&st_Header, &uiNbRead, this);
        iLast = iResult;
        if (iResult != 0 && iResult != 5)
        {
            *p_uiNbDone = 0;
            return iResult;
        }
        if (m_stHeader.m_uiUnknown0 != 8)
        {
            m_iState = 2;
            *p_uiNbDone = 0;
            return 2;
        }
        m_p_stParams->m_uiNbBlockValues = m_stHeader.m_uiNbBlockValues;
        if (!FUN_00426280())
        {
            m_iState = 2;
            *p_uiNbDone = 0;
            return 2;
        }
        m_p_stParams->m_uiNbChannels = m_stHeader.m_uiNbChannels;
        m_p_stParams->m_uiNbBits = m_stHeader.m_uiNbBits;
        m_p_stParams->m_uiType = m_stHeader.m_uiType;
        m_p_stParams->m_uiUnknown0 = m_stHeader.m_uiUnknown0;
        m_p_stParams->m_uiUnknown10 = m_stHeader.m_uiUnknown1C;
        m_p_stParams->m_uiNbStateBlocks = m_stHeader.m_uiNbStateBlocks;
        m_uiStateBlock = m_p_stParams->m_uiNbStateBlocks;
        if (m_p_stParams->m_uiNbChannels != 1 && m_p_stParams->m_uiNbChannels != 2 && m_p_stParams->m_uiNbChannels != 4 && m_p_stParams->m_uiNbChannels != 6)
        {
            *p_uiNbDone = 0;
            return -1;
        }
        if (m_p_stParams->m_uiNbChannels > 2 && (m_p_stParams->m_uiType != 1 || m_p_stParams->m_uiUnknown10 != 0))
        {
            *p_uiNbDone = 0;
            return -1;
        }
        m_bStateRead = false;
    }

    if (m_bPosSet)
    {
        unsigned int uiPos;
        int iBlock = m_iNbSkip * m_p_stParams->m_uiNbChannels / m_p_stParams->m_uiNbBlockValues;

        if (iBlock % 2)
            iBlock--;
        uiPos = (m_p_stParams->m_uiNbBits * m_p_stParams->m_uiNbBlockValues / 8 + 1) * iBlock + iBlock / m_p_stParams->m_uiNbStateBlocks * m_p_stParams->m_uiNbChannels * sizeof(sUnknownAdpcm6) + sizeof(m_stHeader);
        m_uiBlock = iBlock;
        if (iBlock >= m_stHeader.m_uiNbBlocks)
            m_uiBlock = m_stHeader.m_uiNbBlocks - 2;
        if (iBlock - iBlock / m_p_stParams->m_uiNbStateBlocks * m_p_stParams->m_uiNbStateBlocks)
            uiPos -= m_p_stParams->m_uiNbBits * m_p_stParams->m_uiNbBlockValues / 8 + 1;
        m_iNbSkip -= m_p_stParams->m_uiNbBlockValues * iBlock / m_p_stParams->m_uiNbChannels;
        FUN_00426400(uiPos);
        m_uiNbSamples = 0;
        m_bPosSet = false;
    }

    if (uiNb > m_uiNbSamples)
    {
        if (m_uiNbSamples)
        {
            usnd_memcpy(p_stDest->m_pvData, m_pvSamples, m_uiNbSamples * m_uiNbSampleBytes);
            if (m_iUnknownC0 == 4)
            {
                *p_uiNbDone = m_uiNbSamples;
                m_iState = 2;
            }
            m_uiPos += m_uiNbSamples;
            uiNb -= m_uiNbSamples;
            m_uiNbSamples = 0;
        }
        while (uiNb && m_iState != 2)
        {
            if (m_uiStateBlock == m_p_stParams->m_uiNbStateBlocks)
            {
                m_stBlock.m_uiSize = m_p_stParams->m_uiNbChannels * sizeof(sUnknownAdpcm6);
                iResult = FUN_00426410(&m_stBlock, &uiNbRead, this);
                if (iLast == 5 && iResult != 4)
                    iResult = 5;
                iLast = iResult;
                if (iResult != 0 && iResult != 5)
                {
                    usnd_memcpy(m_p_ucPart + m_uiNbPartBytes, m_stBlock.m_pvData, uiNbRead);
                    m_uiNbPartBytes += uiNbRead;
                    *p_uiNbDone = 0;
                    return iResult;
                }
                if (m_uiNbPartBytes)
                {
                    usnd_memcpy(m_p_ucPart + m_uiNbPartBytes, m_stBlock.m_pvData, m_stBlock.m_uiSize);
                    m_uiNbPartBytes += m_stBlock.m_uiSize;
                    usnd_memcpy(m_stBlock.m_pvData, m_p_ucPart, m_uiNbPartBytes);
                    m_stBlock.m_uiSize = m_uiNbPartBytes;
                    m_uiNbPartBytes = 0;
                }
                if (!m_bStateRead)
                {
                    switch (m_p_stParams->m_uiType)
                    {
                    case 1:
                        usnd_memcpy(m_p_stStates, m_stBlock.m_pvData, m_p_stParams->m_uiNbChannels * sizeof(sUnknownAdpcm6));
                        break;
                    case 3:
                        usnd_memcpy(m_p_stStates, m_stBlock.m_pvData, m_p_stParams->m_uiNbChannels * sizeof(sUnknownAdpcm6));
                        break;
                    }
                    for (i = 0; i < (int)m_p_stParams->m_uiNbChannels; i++)
                        a6_iFirst[i] = m_p_stStates[i].m_iUnknown8;
                }
                m_bStateRead = true;
                m_uiStateBlock = 0;
            }
            m_uiStateBlock++;
            m_uiBlock++;
            if (m_uiBlock < m_stHeader.m_uiNbBlocks)
            {
                m_stBlock.m_uiSize = m_p_stParams->m_uiNbBlockValues * m_p_stParams->m_uiNbBits / 8 + 1;
                iResult = FUN_00426410(&m_stBlock, &uiNbRead, this);
                if (iLast == 5 && iResult != 4)
                    iResult = 5;
                iLast = iResult;
                if (iResult != 0 && iResult != 5)
                {
                    m_uiBlock--;
                    m_uiStateBlock--;
                    *p_uiNbDone = 0;
                    return iResult;
                }
                m_uiNbSamples = m_p_stParams->m_uiNbBlockValues / m_p_stParams->m_uiNbChannels;
                m_p_stParams->m_uiNbValues = m_p_stParams->m_uiNbBlockValues;
            }
            else if (m_uiBlock == m_stHeader.m_uiNbBlocks)
            {
                m_stBlock.m_uiSize = m_stHeader.m_uiNbLastValues * m_p_stParams->m_uiNbBits / 8 + 1;
                iResult = FUN_00426410(&m_stBlock, &uiNbRead, this);
                if (iLast == 5 && iResult != 4)
                    iResult = 5;
                iLast = iResult;
                if (iResult == 6)
                {
                    m_uiBlock--;
                    m_uiStateBlock--;
                    *p_uiNbDone = 0;
                    return 6;
                }
                if (iResult == 2)
                {
                    *p_uiNbDone = p_stDest->m_uiNb - uiNb;
                    m_iState = 2;
                    return 2;
                }
                m_uiNbSamples = m_stHeader.m_uiNbLastValues / m_p_stParams->m_uiNbChannels;
                m_p_stParams->m_uiNbValues = m_stHeader.m_uiNbLastValues;
            }
            else
            {
                m_iState = 2;
                *p_uiNbDone = 0;
                return -1;
            }
            if (!FUN_0042c550(uiNbRead))
            {
                m_iState = 2;
                *p_uiNbDone = 0;
                return -1;
            }
            if (a6_iFirst[0] != 1000000000)
            {
                for (i = 0; i < (int)m_p_stParams->m_uiNbChannels; i++)
                    ((short *)m_pvSamples)[i] = (short)a6_iFirst[i];
            }

            int iNbReady = m_uiNbSamples - m_iNbSkip;

            if (iNbReady < 0)
            {
                m_iNbSkip -= m_uiNbSamples;
                m_uiNbSamples = 0;
            }
            else
            {
                if ((unsigned int)iNbReady < uiNb)
                {
                    usnd_memcpy((char *)p_stDest->m_pvData + (p_stDest->m_uiNb - uiNb) * m_uiNbSampleBytes, (short *)m_pvSamples + m_iNbSkip, iNbReady * m_uiNbSampleBytes);
                    m_uiPos += m_uiNbSamples - m_iNbSkip;
                    uiNb -= m_uiNbSamples - m_iNbSkip;
                    m_iNbSkip = 0;
                    m_uiNbSamples = 0;
                }
                else
                {
                    usnd_memcpy((char *)p_stDest->m_pvData + (p_stDest->m_uiNb - uiNb) * m_uiNbSampleBytes, (short *)m_pvSamples + m_iNbSkip, uiNb * m_uiNbSampleBytes);
                    m_uiPos += m_iNbSkip + uiNb;
                    FUN_0040e000(m_pvSamples, (char *)m_pvSamples + (m_iNbSkip + uiNb) * m_uiNbSampleBytes, (m_uiNbSamples - m_iNbSkip - uiNb) * m_uiNbSampleBytes);
                    m_uiNbSamples -= m_iNbSkip + uiNb;
                    uiNb = 0;
                    m_iNbSkip = 0;
                }
                if (iResult == 4)
                {
                    if (m_uiNbSamples > 0)
                    {
                        m_uiBlock--;
                        iResult = 0;
                        m_iUnknownC0 = 4;
                        m_uiStateBlock = 0;
                    }
                    else
                        m_iState = 2;
                }
            }
        }
    }
    else
    {
        usnd_memcpy((char *)p_stDest->m_pvData + (p_stDest->m_uiNb - uiNb) * m_uiNbSampleBytes, m_pvSamples, uiNb * m_uiNbSampleBytes);
        m_uiPos += uiNb;
        *p_uiNbDone = p_stDest->m_uiNb;
        usnd_memcpy(m_pvSamples, (char *)m_pvSamples + uiNb * m_uiNbSampleBytes, (m_uiNbSamples - uiNb) * m_uiNbSampleBytes);
        m_uiNbSamples -= uiNb;
        uiNb = 0;
        if (m_uiNbSamples == 0 && m_iUnknownC0 == 4)
            iResult = 4;
        else
            iResult = 0;
    }

    *p_uiNbDone = p_stDest->m_uiNb - uiNb;
    if (m_iState == 2 || *p_uiNbDone == 0)
    {
        m_iState = 2;
        return 4;
    }
    if (iResult == 4)
        m_iState = 2;
    return iResult;
}
