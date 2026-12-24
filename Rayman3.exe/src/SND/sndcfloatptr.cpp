#include "SND/sndproginstrs.hpp"

using namespace usnd;

bool usnd::CFloatPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_p_fValue = (float *)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_p_fValue = (float *)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_fValue = (float *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    m_roContext.m_uiCodePos += 6;
                    return m_p_fValue ? true : false;
                case 2:
                    m_poVar = (TTypedVar<float> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_roContext.m_uiCodePos += 6;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eFloat)
                    {
                        m_bIsVar = true;
                        return true;
                    }
                    return false;
                default:
                    m_roContext.m_uiCodePos += 6;
                    break;
            }
            break;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            goto Access;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
        Access:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_fValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<float> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eFloat)
            {
                m_poVar = 0;
                return false;
            }
            return true;
    }
    m_bIsVar = false;
    m_p_fValue = 0;
    return false;
}
