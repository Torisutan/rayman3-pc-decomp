#include "SND/sndproginstrs.hpp"

using namespace usnd;

void usnd::CEnumPtr::f_vWrite(unsigned short uwValue)
{
    if (m_p_uwValue)
        *m_p_uwValue = uwValue;
}
