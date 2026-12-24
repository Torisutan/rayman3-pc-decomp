#include "SND/sndproginstrs.hpp"

using namespace usnd;

void usnd::CProgHdlr::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    CProgramResObj *po_ResObj = m_poResObj;

    po_ResObj->m_oCritSect.f_vEnter();
    po_ResObj->f_vInterpretHdlr(*this, pv_Param, m_szName);
    po_ResObj->m_oCritSect.f_vLeave();
}

void usnd::CProgHdlr::fv_vRelease(void)
{
    m_poResObj->fv_vExecCmd(0x3EB, 0);
}

void usnd::CProgHdlr::fv_vAddRef(void)
{
    m_poResObj->fv_vExecCmd(0x3EA, 0);
}
