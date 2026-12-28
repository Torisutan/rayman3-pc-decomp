#include "SND/sndvar.hpp"

using namespace usnd;

char *usnd::sstring::ms_szEmpty = "";

void usnd::CVar::f_vValueChanged(void)
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); it++)
        (*it)->fv_vVarChanged(*this);
}

void usnd::CVar::f_vValueAccessed(void)
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); it++)
        (*it)->fv_vVarAccessed(*this);
}

void usnd::CVar::f_vAddNotifTarget(CVarNotifTarget &ro_Target)
{
    m_oTargets.insert(&ro_Target);
}

usnd::CVar::CVar(const char *sz_Name) : m_oName(sz_Name)
{
}

usnd::CVar::~CVar()
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); it++)
        (*it)->fv_vVarDestroyed(*this);
}

void usnd::CVar::f_vRemoveNotifTarget(CVarNotifTarget &ro_Target)
{
    m_oTargets.erase(&ro_Target);
}
