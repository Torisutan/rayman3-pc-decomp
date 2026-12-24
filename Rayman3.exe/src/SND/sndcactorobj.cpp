#include "SND/sndclink.hpp"

void CActorResObj::f_vExecCmdOnObjs(unsigned int uiCmd, void *pv_Param)
{
    for (CResObjState *po_State = m_oProgramContext.m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
        po_State->f_vExecCmd(uiCmd, pv_Param);
}

C3DParam &CActorResObj::f_roGet3DParams(void)
{
    return m_o3DParams;
}

void CActorResObj::f_vSetVolume(float fVolume)
{
    m_oVolModifier.f_vSetDirectValue(fVolume);
}

void CActorResObj::f_vRefresh(void)
{
    m_oProgramContext.f_vUpdateRunningObjs();
    if (m_b3DRes)
    {
        m_b2DParamsComputed = false;
        m_oProgramContext.f_vRefresh();
        m_oPitchModifier.m_bResultChanged = false;
        m_oVolModifier.m_bResultChanged = false;
        m_b3DParamsChanged = false;
    }
}

C2DParams &CActorResObj::f_roGet2DParams(void)
{
    if (!m_b2DParamsComputed)
    {
        CMicroManager::fs_roGetInst().fv_vConvertParams3Dto2D(m_o2DParams, m_o3DParams, m_oRolloff);
        m_b2DParamsComputed = true;
    }
    return m_o2DParams;
}
