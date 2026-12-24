#include "SND/sndproginstrs.hpp"

using namespace usnd;

bool usnd::CCharPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_p_ucValue = (unsigned char *)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return m_p_ucValue ? true : false;
        case eOperandProgGlobal:
            m_p_ucValue = (unsigned char *)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return m_p_ucValue ? true : false;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_ucValue = (unsigned char *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    m_roContext.m_uiCodePos += 6;
                    return m_p_ucValue ? true : false;
                case 2:
                    m_poVar = (TTypedVar<char> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_roContext.m_uiCodePos += 6;
                    m_p_ucValue = 0;
                    m_bIsVar = false;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eChar)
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
                m_p_ucValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<char> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eChar)
            {
                m_poVar = 0;
                return false;
            }
            return true;
    }
    m_bIsVar = false;
    m_p_ucValue = 0;
    return false;
}

bool usnd::CCharPtr::f_bReadWriteAccess(unsigned char &ruc_Value)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_p_ucValue = m_roContext.m_uiStackPos - iOffset + m_roContext.m_p_ucStack;
            m_bIsVar = false;
            ruc_Value = m_roContext.m_p_ucStack[m_roContext.m_uiStackPos - iOffset];
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_p_ucValue = &m_roContext.m_p_ucGlobals[iOffset];
            m_bIsVar = false;
            ruc_Value = m_roContext.m_p_ucGlobals[iOffset];
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_ucValue = (unsigned char *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    if (m_p_ucValue)
                        ruc_Value = *m_p_ucValue;
                    else
                        ruc_Value = ' ';
                    m_roContext.m_uiCodePos += 6;
                    return m_p_ucValue ? true : false;
                case 2:
                    m_poVar = (TTypedVar<char> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_roContext.m_uiCodePos += 6;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eChar)
                    {
                        m_bIsVar = true;
                        return true;
                    }
                    return false;
            }
            return false;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            goto Access;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
        Access:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            ruc_Value = ' ';
            if (!poAccess)
            {
                m_p_ucValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<char> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eChar)
            {
                m_poVar = 0;
                return false;
            }
            ruc_Value = m_poVar->f_oGetValue();
            return true;
    }
    m_p_ucValue = 0;
    m_bIsVar = false;
    ruc_Value = ' ';
    return false;
}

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
