#include "SND/sndvar.hpp"

using namespace usnd;

CResObj *usnd::CObjectVar::f_poGetValue(void)
{
    f_vValueAccessed();
    return m_poValue;
}

void usnd::CObjectVar::f_vSetValue(CResObj *poValue)
{
    m_poValue = poValue;
    f_vValueChanged();
}
