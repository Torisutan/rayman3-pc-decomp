#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

bool usnd::CProgExecContext::f_bSetForHdlr(CProgHdlr &ro_Handler)
{
    m_uiStackSize = 0;
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    if (!m_p_ucProgram)
        return false;

    tdstNamedHandlerHdr *p_stHdr = ro_Handler.m_p_stHdr;

    m_uiStackPos = 0;
    m_uiCodePos = 0;
    m_p_ucCode = &m_p_ucProgram[p_stHdr->m_uiCodePos];
    m_uiCodeSize = p_stHdr->m_uiCodeSize;
    if (p_stHdr->m_uiStackSize)
    {
        m_p_ucUnknown44 = m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(p_stHdr->m_uiStackSize);
        if (!m_p_ucStack)
            return false;
    }
    m_uiStackSize = p_stHdr->m_uiStackSize;
    if (m_uiCodePos == -1)
        return false;
    if (!m_p_ucStack)
        m_uiStackSize = 0;
    return true;
}

bool usnd::CProgExecContext::f_bSetForMain(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;

    unsigned int uiPos = ro_Hdr.m_uiMainPos;

    if (uiPos == -1)
        return ro_Hdr.m_uiMainSize == 0 ? true : false;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_p_ucCode = &m_p_ucProgram[uiPos];
    m_uiCodeSize = ro_Hdr.m_uiMainSize;
    if (ro_Hdr.m_uiMainStackSize)
    {
        m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(ro_Hdr.m_uiMainStackSize);
        if (!m_p_ucStack)
        {
            m_p_ucUnknown44 = 0;
            return false;
        }
    }
    else
        m_p_ucStack = 0;
    m_p_ucUnknown44 = m_p_ucStack;
    m_uiStackSize = ro_Hdr.m_uiMainStackSize;
    return true;
}

bool usnd::CProgExecContext::f_bSetForConstr(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    if (ro_Hdr.m_uiConstrPos == -1)
        return ro_Hdr.m_uiConstrSize == 0 ? true : false;
    m_uiCodeSize = ro_Hdr.m_uiConstrSize;
    m_p_ucCode = &m_p_ucProgram[ro_Hdr.m_uiConstrPos];
    if (ro_Hdr.m_uiConstrStackSize)
    {
        m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(ro_Hdr.m_uiConstrStackSize);
        if (!m_p_ucStack)
        {
            m_p_ucUnknown44 = 0;
            return false;
        }
    }
    m_p_ucUnknown44 = m_p_ucStack;
    m_uiStackSize = ro_Hdr.m_uiConstrStackSize;
    return true;
}

bool usnd::CProgExecContext::f_bSetForDestr(CProgramHdr &ro_Hdr)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiStackSize = 0;
    if (ro_Hdr.m_uiDestrPos == -1)
        return ro_Hdr.m_uiDestrSize == 0 ? true : false;
    if (!m_p_ucProgram)
        return false;
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_uiCodeSize = ro_Hdr.m_uiDestrSize;
    m_p_ucCode = &m_p_ucProgram[ro_Hdr.m_uiDestrPos];
    if (ro_Hdr.m_uiDestrStackSize)
    {
        m_p_ucStack = (unsigned char *)CProgExecContextAllocator::fs_roGetInst().f_pvMalloc(ro_Hdr.m_uiDestrStackSize);
        if (!m_p_ucStack)
        {
            m_p_ucUnknown44 = 0;
            return false;
        }
    }
    else
        m_p_ucStack = 0;
    m_p_ucUnknown44 = m_p_ucStack;
    m_uiStackSize = ro_Hdr.m_uiDestrStackSize;
    return true;
}

void usnd::CProgExecContext::f_vRelease(void)
{
    if (m_p_ucStack)
    {
        CProgExecContextAllocator::fs_roGetInst().f_vFree(m_p_ucStack);
        m_p_ucStack = 0;
    }
    m_uiCodePos = 0;
    m_uiStackPos = 0;
    m_uiStackSize = 0;
    m_uiCodeSize = 0;
    m_p_ucProgram = 0;
    m_p_ucCode = 0;
    m_p_ucGlobals = 0;
    m_czStrings = 0;
    m_p_ucStack = 0;
}

void usnd::CProgExecContext::FUN_004332d0(CProgExecContext &ro_Context)
{
    m_p_ucGlobals = ro_Context.m_p_ucGlobals;
    m_czStrings = ro_Context.m_czStrings;
    m_p_stFnHdrs = ro_Context.m_p_stFnHdrs;
    m_p_ucProgram = ro_Context.m_p_ucProgram;
}
