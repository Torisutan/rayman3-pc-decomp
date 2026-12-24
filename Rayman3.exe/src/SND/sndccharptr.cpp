#include "SND/sndproginstrs.hpp"

using namespace usnd;

void usnd::CCharPtr::f_vWrite(unsigned char ucValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(ucValue);
    }
    else if (m_p_ucValue)
        *m_p_ucValue = ucValue;
}
