#include "SND/sndproginstrs.hpp"

using namespace usnd;

bool usnd::CStringPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_ppoValue = (sstring **)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_ppoValue = (sstring **)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_ppoValue = (sstring **)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    return *m_ppoValue != 0;
                case 2:
                    m_poVar = (TTypedVar<sstring> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    if (m_poVar && m_poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
                    {
                        m_bIsVar = true;
                        return true;
                    }
                    return false;
                default:
                    return false;
            }
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (m_poVar)
            {
                if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eBaseType)
                {
                    m_poVar = 0;
                    return false;
                }
                if (((const CBaseVarType *)m_poVar->f_poGetType())->f_eGetBaseType() != CBaseVarType::eString)
                {
                    m_poVar = 0;
                    return false;
                }
                return true;
            }
            return false;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (m_poVar)
            {
                if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eBaseType)
                {
                    m_poVar = 0;
                    return false;
                }
                if (((const CBaseVarType *)m_poVar->f_poGetType())->f_eGetBaseType() != CBaseVarType::eString)
                {
                    m_poVar = 0;
                    return false;
                }
                return true;
            }
            return false;
        default:
            m_ppoValue = 0;
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return false;
    }
}

bool usnd::CStringPtr::f_bReadWriteAccess(const char *&rcz_Value)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_ppoValue = (sstring **)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            if (m_ppoValue)
            {
                if (*m_ppoValue)
                    rcz_Value = (*m_ppoValue)->c_str();
                else
                    rcz_Value = "";
            }
            else
                rcz_Value = "";
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_ppoValue = (sstring **)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            if (m_ppoValue)
            {
                if (*m_ppoValue)
                    rcz_Value = (*m_ppoValue)->c_str();
                else
                    rcz_Value = "";
            }
            else
                rcz_Value = "";
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_ppoValue = (sstring **)&((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    if (m_ppoValue)
                        rcz_Value = (*m_ppoValue)->c_str();
                    else
                        rcz_Value = "";
                    m_roContext.m_uiCodePos += 6;
                    return *m_ppoValue != 0;
                case 2:
                    m_poVar = (TTypedVar<sstring> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_roContext.m_uiCodePos += 6;
                    m_bIsVar = false;
                    m_ppoValue = 0;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eString)
                    {
                        m_bIsVar = true;
                        return true;
                    }
                    return false;
            }
            return false;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
            {
                m_poVar = 0;
                return false;
            }
            rcz_Value = m_poVar->f_oGetValue().c_str();
            return true;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
            {
                m_poVar = 0;
                return false;
            }
            rcz_Value = m_poVar->f_oGetValue().c_str();
            return true;
        default:
            m_ppoValue = 0;
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            rcz_Value = "";
            return false;
    }
}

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
