#include "SND/sndflow.hpp"

using namespace usnd;

usnd::CMemSrcFlow::CMemSrcFlow(const void *pv_Data, unsigned int uiSize) : m_uiPos(0), m_uiSize(uiSize), m_pcData((const char *)pv_Data)
{
}

unsigned int usnd::CMemSrcFlow::fv_uiGetPos(void)
{
    return m_uiPos;
}

unsigned int usnd::CMemSrcFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    int iPos;

    switch (e_Mode)
    {
    case E_Begin:
        if (iOffset >= 0 && iOffset <= (int)m_uiSize)
            m_uiPos = iOffset;
        break;
    case E_Current:
        iPos = m_uiPos + iOffset;
        if (iPos <= (int)m_uiSize && iPos >= 0)
            m_uiPos = iPos;
        break;
    case E_End:
        if (iOffset <= 0 && iOffset + (int)m_uiSize >= 0)
            m_uiPos = iOffset + m_uiSize;
        break;
    }
    return m_uiPos;
}

unsigned int usnd::CMemSrcFlow::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    unsigned int uiTotal = uiSize * uiCount;

    if (uiTotal == 0)
        return 0;
    if (m_uiPos + uiTotal > m_uiSize)
    {
        uiTotal = m_uiSize - m_uiPos;
        uiTotal -= uiTotal % uiSize;
    }
    FUN_0040df70(pv_Data, m_pcData + m_uiPos, uiTotal);
    m_uiPos += uiTotal;
    return uiTotal / uiSize;
}

bool usnd::CMemSrcFlow::fv_bIsEnd(void)
{
    return m_uiPos >= m_uiSize;
}
