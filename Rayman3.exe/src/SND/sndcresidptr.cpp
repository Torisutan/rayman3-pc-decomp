#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

bool usnd::CResIdPtr::f_bWriteAccess(void)
{
    CVarAccess *poAccess;
    const char *czName;
    tdstOutParam *p_stParam;
    int         iOffset;
    bool        bReturn;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_poValue = (CUUID *)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            bReturn = true;
            m_roContext.m_uiCodePos += 6;
            m_bIsVar = false;
            break;
        case eOperandProgGlobal:
            m_poValue = (CUUID *)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bReturn = true;
            break;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_poValue = (CUUID *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    bReturn = m_poValue != 0;
                    break;
                case 2:
                    m_poVar = (CResIdVar *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    if (!m_poVar)
                        bReturn = false;
                    else if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eResIdVar)
                        bReturn = false;
                    else
                    {
                        m_bIsVar = true;
                        bReturn = true;
                    }
                    break;
                default:
                    bReturn = false;
                    break;
            }
            break;
        case 9:
            poAccess = m_roContext.m_poVarAccess4C;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            bReturn = true;
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_poValue = NULL;
                bReturn = false;
            }
            else
            {
                m_bIsVar = true;
                czName = m_roContext.m_czStrings + iOffset;
                m_poVar = (CResIdVar *)poAccess->fv_poGetVar(czName);
                if (!m_poVar)
                    bReturn = false;
                else if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eResIdVar)
                {
                    m_poVar = NULL;
                    bReturn = false;
                }
            }
            break;
        case 11:
            poAccess = m_roContext.m_poVarAccess50;
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_poValue = NULL;
                bReturn = false;
            }
            else
            {
                m_bIsVar = true;
                czName = m_roContext.m_czStrings + iOffset;
                m_poVar = (CResIdVar *)poAccess->fv_poGetVar(czName);
                if (!m_poVar)
                    bReturn = false;
                else if (m_poVar->f_poGetType()->f_eGetType() != CSndVarType::eResIdVar)
                {
                    m_poVar = NULL;
                    bReturn = false;
                }
                else
                    bReturn = true;
            }
            break;
        default:
            bReturn = false;
            m_poValue = NULL;
            m_bIsVar = false;
            break;
    }
    return bReturn;
}

void usnd::CResIdPtr::f_vWrite(const CUUID &ro_Value)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(ro_Value);
    }
    else if (m_poValue)
    {
        m_poValue->m_uiHighWord = ro_Value.m_uiHighWord;
        m_poValue->m_uiLowWord = ro_Value.m_uiLowWord;
    }
}
