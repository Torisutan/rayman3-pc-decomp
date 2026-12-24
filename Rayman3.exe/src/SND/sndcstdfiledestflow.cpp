#include "SND/sndflow.hpp"

using namespace usnd;

usnd::CStdFileDestFlow::CStdFileDestFlow(void) : m_pFile(NULL)
{
}

unsigned int usnd::CStdFileDestFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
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
