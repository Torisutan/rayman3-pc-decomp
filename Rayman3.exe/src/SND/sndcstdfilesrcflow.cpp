#include "SND/sndflow.hpp"

using namespace usnd;

usnd::CStdFileSrcFlow::CStdFileSrcFlow(void) : m_pFile(NULL)
{
}

usnd::CStdFileSrcFlow::~CStdFileSrcFlow()
{
    f_vClose();
}

bool usnd::CStdFileSrcFlow::f_bOpen(const char *czName)
{
    m_pFile = FUN_00424aa0(czName, "rb");
    return m_pFile ? true : false;
}

unsigned int usnd::CStdFileSrcFlow::fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (m_pFile && pv_Data)
        return FUN_00424c20(pv_Data, uiSize, uiCount, m_pFile);
    return 0;
}

void usnd::CStdFileSrcFlow::f_vClose(void)
{
    if (m_pFile)
    {
        FUN_00424bd0(m_pFile);
        m_pFile = NULL;
    }
}

unsigned int usnd::CStdFileSrcFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    if (!m_pFile)
        return 0;
    switch (e_Mode)
    {
    case E_Begin:
        return FUN_00424bf0(m_pFile, iOffset, SEEK_SET);
    case E_End:
        return FUN_00424bf0(m_pFile, iOffset, SEEK_END);
    case E_Current:
        return FUN_00424bf0(m_pFile, iOffset, SEEK_CUR);
    }
    return 0;
}

unsigned int usnd::CStdFileSrcFlow::fv_uiGetPos(void)
{
    int iPos;

    if (!m_pFile)
        return 0;
    iPos = FUN_00424c10(m_pFile);
    return iPos >= 0 ? iPos : 0;
}

bool usnd::CStdFileSrcFlow::fv_bIsEnd(void)
{
    if (m_pFile)
        return FUN_00424c30(m_pFile) ? true : false;
    return false;
}
