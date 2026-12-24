#include "SND/sndclink.hpp"

static CResObjState *gs_d_poFinished[100];

void usnd::CActorProgramContext::fv_vAddRunningObjRef(CResObj &ro_Obj)
{
    CResObjState *po_State;

    m_oMutex.f_vEnter();
    po_State = f_poFindState(ro_Obj);
    po_State->m_uiLockCount++;
    m_oMutex.f_vLeave();
}

void usnd::CActorProgramContext::fv_vReleaseRunningObjRef(CResObj &ro_Obj)
{
    CResObjState *po_State;

    m_oMutex.f_vEnter();
    po_State = f_poFindState(ro_Obj);
    po_State->m_uiLockCount--;
    m_oMutex.f_vLeave();
}

void usnd::CActorProgramContext::f_vRefresh(void)
{
    m_oMutex.f_vEnter();
    for (CResObjState *po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
        m_pActor->f_vRefreshObjState(*po_State, false);
    m_oMutex.f_vLeave();
}

CResObjState *usnd::CActorProgramContext::f_poFindState(CResObj &ro_Obj)
{
    CResObjState *po_State = m_oObjStates.m_poNext;

    while (po_State && po_State->m_poResObj != &ro_Obj)
        po_State = po_State->m_poNext;
    return po_State;
}
