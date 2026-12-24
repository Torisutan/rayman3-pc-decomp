#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CHdlrMgr::~CHdlrMgr()
{
    unsigned int uiNb = m_poHdr->m_oHandlerIds.size();

    for (unsigned int ui = 0; ui < uiNb; ui++)
        m_d_oHdlrs[ui].~CProgHdlr();
    if (m_d_oHdlrs)
        usnd_free(m_d_oHdlrs);
    m_d_oHdlrs = 0;
}

CProgHdlr *usnd::CHdlrMgr::fv_poGetHdlr(const char *sz_Name)
{
    unsigned int uiHandler = m_poHdr->f_uiGetHandlerId(sz_Name);

    if (uiHandler == m_poHdr->f_uiGetNbHandlers())
        return 0;
    return &m_d_oHdlrs[uiHandler];
}

bool usnd::CHdlrMgr::f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CProgramResObj *po_ResObj)
{
    m_poHdr = &ro_Hdr;
    if (ro_Hdr.m_uiFnDescrPos != -1)
    {
        unsigned int uiNb = ro_Hdr.m_uiHdlrNb;
        tdstNamedHandlerHdr *p_stHdrs = (tdstNamedHandlerHdr *)&p_ucProgram[ro_Hdr.m_uiFnDescrPos];

        if (uiNb)
        {
            m_d_oHdlrs = (CProgHdlr *)usnd_malloc(uiNb * sizeof(CProgHdlr));
            for (unsigned int ui = 0; ui < uiNb; ui++)
            {
                const char *szName = (const char *)&p_ucProgram[ro_Hdr.m_uiConstVarPos + p_stHdrs[ui].m_uiNamePos];

                ::new (&m_d_oHdlrs[ui]) CProgHdlr(p_stHdrs[ui], po_ResObj, szName);
            }
        }
    }
    return true;
}
