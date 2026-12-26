#include "SND/sndproginstrs.hpp"

using namespace usnd;

bool usnd::CEnumPtr::f_bWriteAccess(void)
{
    int  iOffset;
    bool bResult;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_p_uwValue = (unsigned short *)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_roContext.m_uiCodePos += 6;
            m_bIsVar = false;
            bResult = true;
            break;
        case eOperandProgGlobal:
            m_p_uwValue = (unsigned short *)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = true;
            break;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_uwValue = (unsigned short *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    m_roContext.m_uiCodePos += 6;
                    bResult = m_p_uwValue != 0;
                    break;
                default:
                    m_bIsVar = false;
                    m_p_uwValue = 0;
                    m_roContext.m_uiCodePos += 6;
                    bResult = false;
                    break;
            }
            break;
        default:
            m_p_uwValue = 0;
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = false;
            break;
    }
    return bResult;
}

void usnd::CEnumPtr::f_vWrite(unsigned short uwValue)
{
    if (m_p_uwValue)
        *m_p_uwValue = uwValue;
}
