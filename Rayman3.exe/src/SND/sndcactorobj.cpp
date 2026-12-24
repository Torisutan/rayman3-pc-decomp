#include "SND/sndclink.hpp"

void CActorResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    switch (uiCmd)
    {
    case 6:
        f_vSetVolume(*(float *)pv_Param);
        break;
    case 7:
        *(float *)pv_Param = f_fGetVolume();
        break;
    case 24:
        fv_vSetPos(((V3Ds *)pv_Param)->fX, ((V3Ds *)pv_Param)->fY, ((V3Ds *)pv_Param)->fZ);
        break;
    case 26:
        m_o3DParams.m_oSpeed.f_vSet(((V3Ds *)pv_Param)->fX, ((V3Ds *)pv_Param)->fY, ((V3Ds *)pv_Param)->fZ);
        m_b3DParamsChanged = true;
        break;
    case 28:
        f_vExecCmdOnObjs(28, pv_Param);
        break;
    case 1100:
        m_oRolloff = *(CRolloffParam *)pv_Param;
        break;
    case 1101:
        f_vKill();
        break;
    case 1:
    case 2:
    case 3:
    case 5:
        f_vExecCmdOnObjs(uiCmd, pv_Param);
        break;
    default:
        f_vExecCmdOnObjs(uiCmd, pv_Param);
        break;
    }
}

void CActorResObj::f_vExecCmdOnObjs(unsigned int uiCmd, void *pv_Param)
{
    for (CResObjState *po_State = m_oProgramContext.m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
        po_State->f_vExecCmd(uiCmd, pv_Param);
}

C3DParam &CActorResObj::f_roGet3DParams(void)
{
    return m_o3DParams;
}

void CActorResObj::fv_vSetPos(float f_X, float f_Y, float f_Z)
{
    m_o3DParams.m_oPos.fX = f_X;
    m_o3DParams.m_oPos.fY = f_Y;
    m_o3DParams.m_oPos.fZ = f_Z;
    m_b3DParamsChanged = true;
}

void CActorResObj::f_vSetVolume(float fVolume)
{
    m_oVolModifier.f_vSetDirectValue(fVolume);
}

float CActorResObj::f_fGetVolume(void)
{
    return m_oVolModifier.m_fDirectValue;
}

void CActorResObj::fv_vCallHandler(const char *sz_Name, void *pv_Data)
{
    sstring oName(sz_Name);
    tdstHandlerCall stCall;

    stCall.m_poName = &oName;
    stCall.m_pvParams = pv_Data;
    f_vExecCmdOnObjs(5, &stCall);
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

void CActorResObj::f_vRefreshObjState(CResObjState &ro_State, bool bForce)
{
    if (bForce && ro_State.m_b2DRes)
    {
        tdstValueCmd stValue;

        stValue.m_iSource = 2;
        stValue.m_fValue = m_oVolModifier.f_fGetValue();
        ro_State.f_vExecCmd(10, &stValue);
        stValue.m_fValue = m_oPitchModifier.f_fGetValue();
        ro_State.f_vExecCmd(16, &stValue);
    }
    if (m_b3DRes && ro_State.m_bHasPosition)
    {
        if (ro_State.m_b3DRes)
        {
            C3DParam &ro_3DParams = m_o3DParams;

            ro_State.f_vExecCmd(24, &ro_3DParams);
        }
        else if (ro_State.m_b2DRes)
        {
            C2DParams &ro_2DParams = f_roGet2DParams();

            if (ro_State.m_bAcceptsSet2DParamsCmd)
                ro_State.f_vExecCmd(22, &ro_2DParams);
            else
            {
                tdstValueCmd stValue;

                float &rf_Pan = m_o2DParams.m_fPan;

                ro_State.f_vExecCmd(18, &rf_Pan);

                float &rf_Space = m_o2DParams.m_fSpace;

                ro_State.f_vExecCmd(20, &rf_Space);
                stValue.m_iSource = 1;
                stValue.m_fValue = m_o2DParams.m_fVol;
                ro_State.f_vExecCmd(10, &stValue);
                stValue.m_fValue = m_o2DParams.m_fPitch;
                ro_State.f_vExecCmd(16, &stValue);
            }
        }
    }
}

void CActorResObj::f_vInternalCallHandler(const char *sz_Name, void *pv_Data)
{
    tdstNamedHandlerCall stCall;

    stCall.m_szName = sz_Name;
    stCall.m_pvParams = pv_Data;
    f_vExecCmdOnObjs(1001, &stCall);
}

void CActorResObj::f_vKill(void)
{
    m_oProgramContext.f_vKill();
}
