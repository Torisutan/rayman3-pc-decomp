#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

bool usnd::CProgGlobals::f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CResObj *po_ResObj)
{
    bool bOk = true;

    if (ro_Hdr.m_uiGlobalsSize)
    {
        m_p_ucGlobals = (unsigned char *)usnd_malloc(ro_Hdr.m_uiGlobalsSize);
        if (m_p_ucGlobals)
            usnd_memset(m_p_ucGlobals, 0, ro_Hdr.m_uiGlobalsSize);
        else
            bOk = false;
    }
    else
        m_p_ucGlobals = 0;
    if (ro_Hdr.m_uiNbFns)
        m_p_stFnHdrs = (tdstHandlerHdr *)&p_ucProgram[ro_Hdr.m_uiHandlersPos + ro_Hdr.m_uiNbHandlers * sizeof(tdstNamedHandlerHdr)];
    else
        m_p_stFnHdrs = 0;
    if (bOk)
        bOk = m_oHdlrMgr.f_bInit(ro_Hdr, p_ucProgram, po_ResObj);
    return bOk;
}
