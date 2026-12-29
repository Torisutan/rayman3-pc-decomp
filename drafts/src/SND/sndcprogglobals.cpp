#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

bool usnd::CProgGlobals::f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CProgramResObj *po_ResObj)
{
    bool bOk = true;

    if (ro_Hdr.m_uiProgVarSize)
    {
        m_p_ucGlobals = (unsigned char *)usnd_malloc(ro_Hdr.m_uiProgVarSize);
        if (m_p_ucGlobals)
            usnd_memset(m_p_ucGlobals, 0, ro_Hdr.m_uiProgVarSize);
        else
            bOk = false;
    }
    else
        m_p_ucGlobals = 0;
    if (ro_Hdr.m_uiLocalFnNb)
        m_p_stFnHdrs = (tdstHandlerHdr *)&p_ucProgram[ro_Hdr.m_uiFnDescrPos + ro_Hdr.m_uiHdlrNb * sizeof(tdstNamedHandlerHdr)];
    else
        m_p_stFnHdrs = 0;
    if (bOk)
        bOk = m_oHdlrMgr.f_bInit(ro_Hdr, p_ucProgram, po_ResObj);
    return bOk;
}

CHdlrMgr &usnd::CProgGlobals::f_roGetHdlrMgr(void)
{
    return m_oHdlrMgr;
}
