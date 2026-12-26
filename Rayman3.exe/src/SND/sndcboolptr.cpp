#include "SND/sndproginstrs.hpp"

using namespace usnd;

bool usnd::CBoolPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;
    bool        bReturn;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_p_bValue = (bool *)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_p_bValue = (bool *)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_bValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<bool> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eBool)
            {
                m_poVar = 0;
                return false;
            }
            break;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_bValue = (bool *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    m_roContext.m_uiCodePos += 6;
                    bReturn = m_p_bValue ? true : false;
                    break;
                case 2:
                    m_poVar = (TTypedVar<bool> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_roContext.m_uiCodePos += 6;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eChar)
                    {
                        m_bIsVar = true;
                        bReturn = true;
                        break;
                    }
                    bReturn = false;
                    break;
                default:
                    m_roContext.m_uiCodePos += 6;
                    m_bIsVar = false;
                    m_p_bValue = 0;
                    return false;
            }
            break;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_bValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<bool> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eBool)
            {
                m_poVar = 0;
                return false;
            }
            bReturn = true;
            break;
        default:
            m_p_bValue = 0;
            m_bIsVar = false;
            bReturn = false;
            break;
    }
    return bReturn;
}
