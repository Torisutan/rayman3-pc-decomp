#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

bool usnd::CObjPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;
    bool        bReturn;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_ppoValue = (CResObj **)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsObjVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_ppoValue = (CResObj **)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsObjVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_ppoValue = (CResObj **)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsObjVar = false;
                    bReturn = m_ppoValue != 0;
                    if (!bReturn)
                    {
                        m_ppoValue = 0;
                        m_bIsObjVar = false;
                    }
                    return bReturn;
                case 2:
                    m_poVar = (CVar *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eObjVar)
                    {
                        m_bIsObjVar = true;
                        return true;
                    }
                    m_ppoValue = 0;
                    m_bIsObjVar = false;
                    return false;
            }
            m_ppoValue = 0;
            m_bIsObjVar = false;
            return false;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (poAccess)
            {
                m_bIsObjVar = true;
                czName = m_roContext.m_czStrings + iOffset;
                m_poVar = poAccess->fv_poGetVar(czName);
                if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eObjVar)
                    return true;
            }
            m_ppoValue = 0;
            m_bIsObjVar = false;
            return false;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (poAccess)
            {
                czName = m_roContext.m_czStrings + iOffset;
                m_poVar = poAccess->fv_poGetVar(czName);
                if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eObjVar)
                {
                    m_bIsObjVar = true;
                    return true;
                }
            }
            m_ppoValue = 0;
            m_bIsObjVar = false;
            return false;
        default:
            m_ppoValue = 0;
            m_bIsObjVar = false;
            return false;
    }
}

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
