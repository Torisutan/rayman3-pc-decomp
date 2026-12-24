#include "SND/sndproginstrs.hpp"

using namespace usnd;

void usnd::CStringPtr::f_vWrite(const char *cz_Value)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            f_vWriteVar(cz_Value);
    }
    else if (m_ppoValue && *m_ppoValue)
        **m_ppoValue = cz_Value;
}
