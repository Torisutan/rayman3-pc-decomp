#include "SND/sndflow.hpp"

using namespace usnd;

usnd::CConfinedSrcFlow::CConfinedSrcFlow(CSrcFlow &ro_Flow, unsigned int uiSize) : m_roFlow(ro_Flow), m_uiSize(uiSize), m_uiPos(0), m_uiBegin(0)
{
    m_uiBegin = m_roFlow.fv_uiGetPos();
}

unsigned int usnd::CConfinedSrcFlow::fv_uiGetPos(void)
{
    return m_uiPos;
}

unsigned int usnd::CConfinedSrcFlow::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    unsigned int uiTotal = uiSize * uiCount;
    unsigned int uiPos;

    if (uiTotal == 0)
        return 0;
    uiPos = m_roFlow.fv_uiGetPos() - m_uiPos;
    if (uiPos != m_uiBegin)
        m_roFlow.fv_uiSetPos(m_uiBegin + m_uiPos, E_Begin);
    if (m_uiPos + uiTotal > m_uiSize)
    {
        uiTotal = m_uiSize - m_uiPos;
        uiTotal -= uiTotal % uiSize;
    }
    uiCount = m_roFlow.fv_uiRead(pv_Data, uiSize, uiTotal / uiSize);
    m_uiPos += uiCount * uiSize;
    return uiCount;
}

unsigned int usnd::CConfinedSrcFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    switch (e_Mode)
    {
    case E_Begin:
        if (iOffset >= (int)m_uiSize || iOffset < 0)
            return m_uiPos;
        iOffset += m_uiBegin;
        break;
    case E_Current:
        if (m_uiPos + iOffset >= m_uiSize)
            return m_uiPos;
        break;
    case E_End:
        if (iOffset > 0)
            return m_uiPos;
        iOffset += m_uiSize + m_uiBegin;
        e_Mode = E_Begin;
        break;
    }
    m_uiPos = m_roFlow.fv_uiSetPos(iOffset, e_Mode) - m_uiBegin;
    return m_uiPos;
}

bool usnd::CConfinedSrcFlow::fv_bIsEnd(void)
{
    return m_uiPos >= m_uiSize;
}
