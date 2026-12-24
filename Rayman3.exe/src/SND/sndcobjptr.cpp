#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

void usnd::CObjPtr::f_vWrite(CResObj *poValue)
{
    if (m_bIsObjVar)
    {
        if (m_poVar)
            ((CObjectVar *)m_poVar)->f_vSetValue(poValue);
    }
    else
    {
        if (poValue)
        {
            m_roContext.m_poContext->fv_vAddRunningObjRef(*poValue);
            if (!*m_ppoValue)
                ((CProgramResObj *)m_roContext.m_poResObj)->m_iNbObjRefs++;
        }
        if (*m_ppoValue)
        {
            m_roContext.m_poContext->fv_vReleaseRunningObjRef(**m_ppoValue);
            if (!poValue)
                ((CProgramResObj *)m_roContext.m_poResObj)->m_iNbObjRefs--;
        }
        *m_ppoValue = poValue;
    }
}
