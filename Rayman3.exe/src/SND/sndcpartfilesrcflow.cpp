#include "SND/sndfilecache.hpp"

using namespace usnd;

usnd::CUnknownFile1::CUnknownFile1(const char *czName, unsigned int uiBegin, unsigned int uiSize)
    : m_poFile(FUN_00426d60(czName, "rb")), m_uiBegin(uiBegin), m_uiSize(uiSize), m_uiPos(0)
{
    if (m_poFile)
        m_poFile->f_uiSeek(uiBegin, SEEK_SET);
}

usnd::CUnknownFile1::~CUnknownFile1()
{
    if (m_poFile)
        FUN_00426e20(m_poFile);
}

unsigned int usnd::CUnknownFile1::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (uiSize * uiCount + m_uiPos > m_uiSize)
        uiSize = (m_uiSize - m_uiPos) / uiSize;

    unsigned int uiNbRead = m_poFile->f_uiRead(pv_Data, uiSize, uiCount);

    m_uiPos += uiNbRead * uiSize;
    return uiNbRead;
}

unsigned int usnd::CUnknownFile1::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    switch (e_Mode)
    {
    case E_Begin:
        if (iOffset >= (int)m_uiSize || iOffset < 0)
            return m_uiPos;
        m_uiPos = m_poFile->f_uiSeek(m_uiBegin + iOffset, SEEK_SET) - m_uiBegin;
        break;
    case E_Current:
        if (m_uiPos + iOffset >= m_uiSize)
            return m_uiPos;
        m_uiPos = m_poFile->f_uiSeek(iOffset, SEEK_CUR) - m_uiBegin;
        break;
    case E_End:
        if (iOffset > 0)
            return m_uiPos;
        m_uiPos = m_poFile->f_uiSeek(m_uiSize + m_uiBegin + iOffset, SEEK_SET) - m_uiBegin;
        break;
    }
    return m_uiPos;
}

unsigned int usnd::CUnknownFile1::fv_uiGetPos(void)
{
    return m_uiPos;
}

bool usnd::CUnknownFile1::fv_bIsEnd(void)
{
    return m_uiPos >= m_uiSize;
}
