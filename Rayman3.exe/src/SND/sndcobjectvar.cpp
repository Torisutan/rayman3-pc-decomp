#include "SND/sndvar.hpp"

using namespace usnd;

CResObj *usnd::CObjectVar::f_poGetValue(void)
{
    f_vValueAccessed();
    return m_poValue;
}
