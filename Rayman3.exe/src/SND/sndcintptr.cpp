#include "SND/sndproginstrs.hpp"

using namespace usnd;

bool usnd::CIntPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;
    bool        bReturn;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_p_iValue = (int *)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_roContext.m_uiCodePos += 6;
            m_bIsVar = false;
            return true;
        case eOperandProgGlobal:
            m_p_iValue = (int *)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_iValue = (int *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    return m_p_iValue ? true : false;
                case 2:
                    m_poVar = (TTypedVar<int> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    if (m_poVar && m_poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eInt)
                    {
                        m_bIsVar = true;
                        bReturn = true;
                        break;
                    }
                    return false;
                default:
                    bReturn = false;
                    break;
            }
            break;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_iValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->f_poGetType())->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                return false;
            }
            bReturn = true;
            break;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_iValue = 0;
                return false;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->f_poGetType())->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                return false;
            }
            bReturn = true;
            break;
        default:
            m_p_iValue = 0;
            m_bIsVar = false;
            bReturn = false;
            break;
    }
    return bReturn;
}

bool usnd::CIntPtr::f_bReadWriteAccess(int &ri_Value)
{
    CVarAccess *poAccess;
    const char *czName;
    int         iOffset;
    bool        bReturn;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_p_iValue = (int *)(m_roContext.m_uiStackPos - iOffset + m_roContext.m_p_ucStack);
            ri_Value = *(int *)&m_roContext.m_p_ucStack[m_roContext.m_uiStackPos - iOffset];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bReturn = true;
            break;
        case eOperandProgGlobal:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_p_iValue = (int *)&m_roContext.m_p_ucGlobals[iOffset];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            if (m_p_iValue)
                ri_Value = *m_p_iValue;
            ri_Value = *(int *)&m_roContext.m_p_ucGlobals[iOffset];
            bReturn = true;
            break;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_iValue = (int *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    if (m_p_iValue)
                        ri_Value = *m_p_iValue;
                    else
                        ri_Value = 0;
                    m_roContext.m_uiCodePos += 6;
                    bReturn = m_p_iValue ? true : false;
                    break;
                case 2:
                    m_poVar = (TTypedVar<int> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_roContext.m_uiCodePos += 6;
                    m_bIsVar = false;
                    m_p_iValue = 0;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
                    {
                        m_bIsVar = true;
                        bReturn = true;
                    }
                    else
                        bReturn = false;
                    break;
                default:
                    bReturn = false;
                    break;
            }
            break;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            ri_Value = 0;
            if (!poAccess)
            {
                m_p_iValue = 0;
                bReturn = false;
                break;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
            {
                bReturn = false;
                break;
            }
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                bReturn = false;
                break;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                bReturn = false;
                break;
            }
            bReturn = true;
            ri_Value = m_poVar->f_oGetValue();
            break;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            ri_Value = 0;
            if (!poAccess)
            {
                m_p_iValue = 0;
                bReturn = false;
                break;
            }
            m_bIsVar = true;
            czName = m_roContext.m_czStrings + iOffset;
            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
            {
                bReturn = false;
                break;
            }
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                bReturn = false;
                break;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                bReturn = false;
                break;
            }
            ri_Value = m_poVar->f_oGetValue();
            bReturn = true;
            break;
        default:
            m_p_iValue = 0;
            ri_Value = 0;
            m_bIsVar = false;
            bReturn = false;
            break;
    }
    return bReturn;
}

void usnd::CIntPtr::f_vWrite(int iValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(iValue);
    }
    else if (m_p_iValue)
        *m_p_iValue = iValue;
}
