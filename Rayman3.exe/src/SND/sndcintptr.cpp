#include "SND/sndproginstrs.hpp"

using namespace usnd;

void usnd::CIntPtr::f_vWrite(int iValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(iValue);
    }
    else if (m_p_iValue)
        *m_p_iValue = iValue;
}
