#include "SND/sndsampledata.hpp"

using namespace usnd;

extern "C" void *FUN_0040e030(void *pvPtr, unsigned int uiSize);

typedef int (*tdfn_iDecode)(int iValue, sUnknownAdpcm6 *p_stState);

static int gs_a8_iLog4[8] =
{
    -100000000, 8, 269, 425, 545, 645, 745, 850
};
static int gs_a8_iStep4[8] =
{
    -1536, 2314, 5243, 8192, 14336, 25354, 45445, 143626
};
static int gs_a32_iLog6[32] =
{
    -100000000, -369, -245, -133, -33, 56, 135, 207, 275, 338, 395,
    448, 499, 548, 593, 635, 676, 717, 755, 791, 825, 858,
    889, 919, 948, 975, 1003, 1029, 1054, 1078, 1103, 1132
};
static int gs_a32_iStep6[32] =
{
    1800, 1800, 1800, 2048, 3072, 4096, 5000, 5056, 5184, 5240, 6144,
    6880, 9624, 12880, 14952, 18040, 20480, 22920, 25600, 28040, 32560, 35840,
    40960, 45832, 51200, 56320, 63488, 67704, 75776, 89088, 102400, 0
};

static int gs_a33_iPower[33] =
{
    1024, 1031, 1053, 1076, 1099, 1123, 1148, 1172, 1198, 1224, 1251,
    1278, 1306, 1334, 1363, 1393, 1423, 1454, 1485, 1518, 1551, 1584,
    1619, 1654, 1690, 1726, 1764, 1802, 1841, 1881, 1922, 1964, 2007
};

static int fn_iSign(int iValue)
{
    return iValue < 0 ? -1 : 1;
}

static int fn_iClamp(int iValue, int iMin, int iMax)
{
    return iValue < iMin ? iMin : iValue > iMax ? iMax : iValue;
}

static int fn_iDifference(int iLog, bool bNegative)
{
    int iPower;

    if (iLog < 256)
        return 0;
    iPower = gs_a33_iPower[(iLog & 0xFF) >> 3];
    return ((bNegative ? -iPower : iPower) << (iLog >> 8)) >> 10;
}

static int fn_iNextStep(int iStep, int iAdd)
{
    return fn_iClamp((iAdd + (short)iStep * 246) >> 8, 271, 2560);
}

static int FUN_0042bf90(int iValue, sUnknownAdpcm6 *p_stState)
{
    short *p_wReconstructed = p_stState->m_a4_wUnknown20;
    short *p_wDifference = p_stState->m_a5_wUnknown28;
    int    iZeros, iPoles, iDifference, iSample, iNew, iSign, iSign1, iSign2;
    int    iCoef1, iCoef2, iTemp, i;
    bool   bNegative;

    iValue -= 7;
    bNegative = iValue < 0;
    if (bNegative)
        iValue = -iValue;
    iPoles = (p_stState->m_wUnknown10 * p_wReconstructed[0] + p_stState->m_wUnknown12 * p_wReconstructed[1]) >> 10;
    iZeros = 0;
    for (i = 0; i < 4; i++)
        iZeros += p_stState->m_a4_wUnknown18[i] * p_wDifference[i];
    iZeros >>= 10;
    iDifference = fn_iDifference(gs_a8_iLog4[iValue] + p_stState->m_iUnknown4, bNegative);
    iSample = iZeros + iDifference + iPoles;

    iNew = (short)(iZeros + iDifference);
    if (iNew != 0)
    {
        iSign = fn_iSign(iNew);
        iSign1 = iSign * fn_iSign(fn_iClamp(p_wDifference[0] + fn_iClamp(p_stState->m_iUnknown8, -32768, 32767), -32768, 32767));
        iSign2 = iSign * fn_iSign(fn_iClamp(p_wDifference[1] + fn_iClamp(p_stState->m_iUnknownC, -32768, 32767), -32768, 32767));
        iCoef1 = (short)((3072 * iSign1 + 255 * p_stState->m_wUnknown10) >> 8);
        iTemp = fn_iClamp((short)(iCoef1 * 4), -2048, 2048);
        iCoef2 = (254 * p_stState->m_wUnknown12 + 2 * (1024 * iSign2 - iTemp * iSign1)) >> 8;
    }
    else
    {
        iCoef1 = (255 * p_stState->m_wUnknown10) >> 8;
        iCoef2 = (254 * p_stState->m_wUnknown12) >> 8;
    }
    if (iCoef1 > 960 - iCoef2)
        iCoef1 = 960 - iCoef2;
    iCoef2 = fn_iClamp(iCoef2, -768, 768);
    iCoef1 = fn_iClamp(iCoef1, -(960 - iCoef2), 960 - iCoef2);
    p_stState->m_wUnknown10 = (short)iCoef1;
    p_stState->m_wUnknown12 = (short)iCoef2;

    for (i = 0; i < 4; i++)
    {
        iTemp = (short)(255 * p_stState->m_a4_wUnknown18[i]) + 2048 * fn_iSign((short)iDifference) * fn_iSign(p_wDifference[i]);
        p_stState->m_a4_wUnknown18[i] = (short)(fn_iClamp(iTemp, -32768, 32767) >> 8);
    }
    for (i = 4; i > 0; i--)
        p_wDifference[i] = p_wDifference[i - 1];
    p_wDifference[0] = (short)iDifference;
    p_wReconstructed[1] = p_wReconstructed[0];
    p_wReconstructed[0] = (short)iSample;
    p_stState->m_iUnknownC = p_stState->m_iUnknown8;
    p_stState->m_iUnknown8 = iZeros;
    p_stState->m_iUnknown4 = fn_iNextStep(p_stState->m_iUnknown4, gs_a8_iStep4[iValue]);
    return iSample;
}

static int FUN_0042c380(int iValue, sUnknownAdpcm6 *p_stState)
{
    int *p_iSample = (int *)p_stState->m_a4_wUnknown20;
    int *p_iDifference = (int *)p_stState->m_a5_wUnknown28;
    int  iDifference;
    bool bNegative;

    iValue -= 31;
    bNegative = iValue < 0;
    if (bNegative)
        iValue = -iValue;
    iDifference = fn_iDifference(gs_a32_iLog6[iValue] + p_stState->m_iUnknown4, bNegative);
    *p_iSample += *p_iDifference + iDifference;
    *p_iDifference = iDifference;
    p_stState->m_iUnknown4 = fn_iNextStep(p_stState->m_iUnknown4, gs_a32_iStep6[iValue]);
    return *p_iSample;
}

static void fn_vUnpack(const unsigned int *p_uiSource, unsigned int *d_uiValues, unsigned int uiNbBits, unsigned int uiNbValues)
{
    unsigned int uiCurrent = 0, uiNext;
    unsigned int uiNbLeft = 0, uiValue, uiNbMissing, i;

    for (i = 0; i < uiNbValues; i++)
    {
        if (uiNbLeft < uiNbBits)
        {
            uiNbMissing = uiNbBits - uiNbLeft;
            uiValue = uiCurrent << uiNbMissing;
            uiNext = *p_uiSource++;
            uiNbLeft = 32 - uiNbMissing;
            uiValue |= uiNext >> uiNbLeft;
            uiCurrent = uiNext;
        }
        else
        {
            uiNbLeft -= uiNbBits;
            uiValue = uiCurrent >> uiNbLeft;
        }
        d_uiValues[i] = uiValue & ((1 << uiNbBits) - 1);
    }
}

bool usnd::CUnknownAdpcm1::FUN_0042c550(unsigned int uiSize)
{
    tdfn_iDecode  pfn_iDecode = m_p_stParams->m_uiType == 1 ? FUN_0042bf90 : FUN_0042c380;
    unsigned int  uiNbValues = m_p_stParams->m_uiNbValues;
    unsigned int  uiNbChannels = m_p_stParams->m_uiNbChannels;
    unsigned int  uiNbGrouped, i, j;
    unsigned int *d_uiValues;
    short        *d_wSamples = (short *)m_pvSamples;
    short        *d_wParts;

    if (m_uiUnknown68 < uiNbValues * 4)
    {
        m_pvUnknown64 = m_uiUnknown68 ? FUN_0040e030(m_pvUnknown64, uiNbValues * 4) : usnd_malloc(uiNbValues * 4);
        m_uiUnknown68 = uiNbValues * 4;
        if (!m_pvUnknown64)
            return false;
    }
    if (m_uiUnknown60 < uiNbValues * 4)
    {
        m_pvUnknown5C = m_uiUnknown60 ? FUN_0040e030(m_pvUnknown5C, uiNbValues * 4) : usnd_malloc(uiNbValues * 4);
        m_uiUnknown60 = uiNbValues * 4;
        if (!m_pvUnknown5C)
            return false;
    }
    d_uiValues = (unsigned int *)m_pvUnknown64;
    d_wParts = (short *)m_pvUnknown5C;

    switch (uiNbChannels)
    {
    case 1:
    case 4:
    case 6:
        fn_vUnpack((unsigned int *)m_stBlock.m_pvData, d_uiValues, m_p_stParams->m_uiType == 1 ? 4 : 6, uiNbValues);
        uiNbGrouped = uiNbValues & ~1;
        if (m_p_stParams->m_uiType == 1)
        {
            for (i = 0; i < uiNbGrouped; i += uiNbChannels)
                for (j = 0; j < uiNbChannels; j++)
                    *d_wSamples++ = (short)pfn_iDecode(d_uiValues[i + j], &m_p_stStates[j]);
        }
        else
        {

            for (i = 0; i < uiNbGrouped; i++)
                d_wSamples[i] = (short)pfn_iDecode(d_uiValues[i], &m_p_stStates[0]);
        }

        if (uiNbGrouped != uiNbValues)
            d_wSamples[uiNbGrouped] = (short)pfn_iDecode(d_uiValues[uiNbGrouped], &m_p_stStates[0]);
        break;

    case 2:
        fn_vUnpack((unsigned int *)m_stBlock.m_pvData, d_uiValues, m_p_stParams->m_uiType == 1 ? 4 : 6, uiNbValues);

        uiNbGrouped = uiNbValues & ~7;
        for (i = 0; i < uiNbGrouped; i += 8)
        {
            for (j = 0; j < 4; j++)
                d_wParts[i + j] = (short)pfn_iDecode(d_uiValues[i + j * 2], &m_p_stStates[0]);
            for (j = 0; j < 4; j++)
                d_wParts[i + 4 + j] = (short)pfn_iDecode(d_uiValues[i + j * 2 + 1], &m_p_stStates[1]);
        }
        for (i = uiNbGrouped; i < uiNbValues; i++)
            d_wParts[i] = (short)pfn_iDecode(d_uiValues[i], &m_p_stStates[0]);

        if (m_p_stParams->m_uiUnknown10 == 1)
        {

            for (i = 0; i < uiNbValues; i += 8, d_wParts += 8)
            {
                for (j = 0; j < 4; j++)
                {
                    *d_wSamples++ = (short)fn_iClamp(d_wParts[j] + d_wParts[j + 4], -32768, 32767);
                    *d_wSamples++ = (short)fn_iClamp(d_wParts[j] - d_wParts[j + 4], -32768, 32767);
                }
            }
        }
        else
        {

            for (i = 0; i + 4 <= uiNbValues; i += 4, d_wParts += 8)
            {
                for (j = 0; j < 4; j++)
                {
                    *d_wSamples++ = d_wParts[j];
                    *d_wSamples++ = d_wParts[j + 4];
                }
            }
            if (i != uiNbValues)
            {
                for (j = 0; j < 2; j++)
                {
                    *d_wSamples++ = d_wParts[j];
                    *d_wSamples++ = d_wParts[j + 4];
                }
            }
        }
        break;
    }
    return true;
}
