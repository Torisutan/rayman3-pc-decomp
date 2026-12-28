#include "SND/sndclink.hpp"
#include "SND/sndcwavresdata.hpp"

static CResObjState *gs_d_poFinished[100];
CUnknownNotifTarget *usnd::CActorProgramContext::ms_poNotifTarget = NULL;
static const char *gs_czProgramResData = "CProgramResData";

usnd::CActorProgramContext::CActorProgramContext(CActorResObj *po_Actor) : m_pActor(po_Actor)
{
    f_vSetVarAccess(&CGlobalVarAccess::fs_roGetInst(), this);
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown4(m_pActor);
}

usnd::CActorProgramContext::~CActorProgramContext()
{
    static const CClassInfo &sroProgramResDataClassInfo = CProgramResData::fs_roGetPrivateClassInfo();
    CResObjState *po_State;

    for (po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
    {
        if (po_State->m_poResObj->f_roGetResData().fv_roGetClassInfo().f_bIs(sroProgramResDataClassInfo))
        {
            po_State->m_poResObj->fv_vExecCmd(1006, NULL);
            if (po_State->m_bResident)
                po_State->m_uiLockCount--;
        }
    }

    unsigned int uiNbLeft = 10000;

    while (m_oObjStates.m_poNext)
    {
        unsigned int  uiNb = 0;
        CResObjState *po_Next = m_oObjStates.m_poNext;

        while (po_Next)
        {
            po_State = po_Next;
            po_Next = po_State->m_poNext;
            if (po_State->m_uiLockCount == 0)
            {
                po_State->f_vIsolate();
                if (ms_poNotifTarget)
                    ms_poNotifTarget->fv_vUnknown1(m_pActor, po_State->m_poResObj);
                po_State->f_vInvalidate();
                CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
            }
            else
                uiNb++;
        }
        if (uiNb == uiNbLeft)
        {
            for (po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
            {
                while (po_State->m_uiLockCount)
                    po_State->m_uiLockCount--;
            }
        }
        uiNbLeft = uiNb;
    }
    for (CVarPtrMap::iterator it = m_oVariables.begin(); it != m_oVariables.end(); it++)
        delete (*it).second;
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown5(m_pActor);
}

void usnd::CActorProgramContext::fv_vAddRunningObj(CResObj &ro_Obj, void *pv_UserData, int s32_Data, bool b_Flag, CResObj *po_Parent)
{
    static const CClassInfo &sroProgramResDataClassInfo = CProgramResData::fs_roGetPrivateClassInfo();
    static const CClassInfo &sroWavResDataClassInfo = CWavResData::fs_roGetPrivateClassInfo();
    bool bIsProgram = ro_Obj.f_roGetResData().fv_roGetClassInfo().f_bIs(sroProgramResDataClassInfo);
    bool bIsWav = ro_Obj.f_roGetResData().fv_roGetClassInfo().f_bIsKindOf(sroWavResDataClassInfo);
    CResObjState *po_State = f_poAddState(ro_Obj, pv_UserData, s32_Data, po_Parent);

    if (b_Flag)
        po_State->m_uiLockCount++;
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown0(m_pActor, &ro_Obj);
    if (bIsProgram)
    {
        ro_Obj.fv_vExecCmd(0x20, this);
        m_pActor->f_vRefreshObjState(*po_State, true);
    }
    else
    {
        if (bIsWav)
        {
            float fValue;

            ro_Obj.fv_vExecCmd(8, &fValue);
            ro_Obj.fv_vExecCmd(8, &fValue);
            ro_Obj.fv_vExecCmd(0xE, &fValue);
            ro_Obj.fv_vExecCmd(0xE, &fValue);
        }
        m_pActor->f_vRefreshObjState(*po_State, true);
    }
}

bool usnd::CActorProgramContext::fv_bAddRunningObj(CResObj &ro_Obj, CResObj &ro_Parent, bool b_Flag)
{
    CResObjState *po_ParentState = f_poFindState(ro_Parent);

    if (!po_ParentState)
        return false;

    static const CClassInfo &sroProgramResDataClassInfo = CProgramResData::fs_roGetPrivateClassInfo();
    static const CClassInfo &sroWavResDataClassInfo = CWavResData::fs_roGetPrivateClassInfo();
    bool bIsProgram = ro_Obj.f_roGetResData().fv_roGetClassInfo().f_bIs(sroProgramResDataClassInfo);
    bool bIsWav = ro_Obj.f_roGetResData().fv_roGetClassInfo().f_bIsKindOf(sroWavResDataClassInfo);
    CResObjState *po_State = f_poAddState(ro_Obj, *po_ParentState);

    if (b_Flag)
        po_State->m_uiLockCount++;
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown0(m_pActor, &ro_Obj);
    if (bIsProgram)
    {
        ro_Obj.fv_vExecCmd(0x20, this);
        m_pActor->f_vRefreshObjState(*po_State, true);
    }
    else
    {
        if (bIsWav)
        {
            float fValue;

            ro_Obj.fv_vExecCmd(8, &fValue);
            ro_Obj.fv_vExecCmd(8, &fValue);
            ro_Obj.fv_vExecCmd(0xE, &fValue);
            ro_Obj.fv_vExecCmd(0xE, &fValue);
        }
        m_pActor->f_vRefreshObjState(*po_State, true);
    }
    return true;
}

unsigned int usnd::CActorProgramContext::fv_uiGetAllRunningObjs(CResObj **ppo_Objs, unsigned int ui_Max)
{

    m_oMutex.f_vEnter();
    CResObjState *po_State = m_oObjStates.m_poNext;
    unsigned int uiNb = 0;

    while (po_State)
    {
        if (uiNb < ui_Max)
            ppo_Objs[uiNb] = po_State->m_poResObj;
        uiNb++;
        po_State = po_State->m_poNext;
    }
    m_oMutex.f_vLeave();
    return uiNb;
}

unsigned int usnd::CActorProgramContext::fv_uiGetRunningObjsWithUserData(const void *pv_UserData, int i_UserDataSize, CResObj **ppo_Objs, unsigned int ui_Max)
{
    unsigned int uiNb;

    m_oMutex.f_vEnter();
    uiNb = 0;
    for (CResObjState *po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
    {
        if (po_State->f_bHasUserData(pv_UserData, i_UserDataSize))
        {
            if (uiNb < ui_Max)
                ppo_Objs[uiNb] = po_State->m_poResObj;
            uiNb++;
        }
    }
    m_oMutex.f_vLeave();
    return uiNb;
}

void usnd::CActorProgramContext::f_vUpdateRunningObjs(void)
{
    unsigned int uiNb = 0;
    unsigned int ui;
    CResObjState *po_State;

    for (po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
    {
        if (po_State->m_uiLockCount == 0 && !po_State->f_bIsPlaying())
            gs_d_poFinished[uiNb++] = po_State;
    }
    m_oMutex.f_vEnter();

    CResObjState *po_Last = 0;

    for (ui = 0; ui < uiNb; ui++)
    {
        po_State = gs_d_poFinished[ui];
        po_State->f_vIsolate();
        po_State->m_poNext = po_Last;
        po_Last = po_State;
        for (CResObjState *po_Child = m_oObjStates.m_poNext; po_Child; po_Child = po_Child->m_poNext)
        {
            if (po_Child->m_poOwner == po_State->m_poResObj)
                po_Child->m_poOwner = 0;
        }
        if (ms_poNotifTarget)
            ms_poNotifTarget->fv_vUnknown1(m_pActor, po_State->m_poResObj);
    }
    m_oMutex.f_vLeave();
    for (ui = 0; ui < uiNb; ui++)
    {
        po_State = gs_d_poFinished[ui];
        po_State->f_vInvalidate();
        CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
    }
}

void usnd::CActorProgramContext::fv_vRemoveRunningObj(CResObj &ro_Obj)
{
    CResObjState *po_State = f_poFindState(ro_Obj);

    po_State->f_vIsolate();
    po_State->f_vInvalidate();
    CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown1(m_pActor, po_State->m_poResObj);
}

CVar *usnd::CActorProgramContext::fv_poGetVar(const char *sz_Name)
{
    CVarPtrMap::iterator it = m_oVariables.find(sz_Name);

    if (it == m_oVariables.end())
        return 0;
    return (*it).second;
}

void usnd::CActorProgramContext::fv_vCallHandler(const char *sz_Name, void *pv_Params)
{
    m_pActor->f_vInternalCallHandler(sz_Name, pv_Params);
}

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

CResObjState *usnd::CActorProgramContext::f_poAddState(CResObj &ro_Obj, void *pv_UserData, int i_UserDataSize, CResObj *po_Owner)
{
    CResObjState *po_State;

    m_oMutex.f_vEnter();
    po_State = CResObjStatePool::fs_roGetInst().f_poGetAState();
    po_State->f_vSetValue(ro_Obj, pv_UserData, i_UserDataSize, po_Owner);
    po_State->m_poPrevious = &m_oObjStates;
    po_State->m_poNext = m_oObjStates.m_poNext;
    m_oObjStates.m_poNext = po_State;
    if (po_State->m_poNext)
        po_State->m_poNext->m_poPrevious = po_State;
    m_oMutex.f_vLeave();
    return po_State;
}

CResObjState *usnd::CActorProgramContext::f_poAddState(CResObj &ro_Obj, CResObjState &ro_Parent)
{
    CResObjState *po_State;

    m_oMutex.f_vEnter();
    po_State = CResObjStatePool::fs_roGetInst().f_poGetAState();
    po_State->f_vSetValue(ro_Obj, ro_Parent);
    po_State->m_poPrevious = &m_oObjStates;
    po_State->m_poNext = m_oObjStates.m_poNext;
    m_oObjStates.m_poNext = po_State;
    if (po_State->m_poNext)
        po_State->m_poNext->m_poPrevious = po_State;
    m_oMutex.f_vLeave();
    return po_State;
}

bool usnd::CActorProgramContext::fv_bAreThereRunningObjs(void)
{
    return m_oObjStates.m_poNext && !m_oObjStates.m_poNext->m_bResident;
}

CResObjState *usnd::CActorProgramContext::f_poFindState(CResObj &ro_Obj)
{
    CResObjState *po_State = m_oObjStates.m_poNext;

    while (po_State && po_State->m_poResObj != &ro_Obj)
        po_State = po_State->m_poNext;
    return po_State;
}

void usnd::CActorProgramContext::f_vKill(void)
{
    CUnknownMutexUser o_User(m_oMutex);
    CResObjState     *po_State;

    for (po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
    {
        CResObj *po_Obj = po_State->m_poResObj;

        if (!strcmp(po_Obj->m_roResType.m_czResDataClassName, gs_czProgramResData))
            po_Obj->fv_vExecCmd(1006, NULL);
    }

    unsigned int uiNbLeft = 10000;

    while (m_oObjStates.m_poNext && !m_oObjStates.m_poNext->m_bResident)
    {
        unsigned int  uiNb = 0;
        CResObjState *po_Next = m_oObjStates.m_poNext;

        while (po_Next && !po_Next->m_bResident)
        {
            po_State = po_Next;
            po_Next = po_State->m_poNext;
            if (po_State->m_uiLockCount == 0)
            {
                po_State->f_vIsolate();
                po_State->f_vInvalidate();
                CResObjStatePool::fs_roGetInst().f_vSalvageState(po_State);
            }
            else
                uiNb++;
        }
        if (uiNb == uiNbLeft)
        {
            for (po_State = m_oObjStates.m_poNext; po_State && !po_State->m_bResident; po_State = po_State->m_poNext)
            {
                while (po_State->m_uiLockCount)
                    po_State->m_uiLockCount--;
            }
        }
        uiNbLeft = uiNb;
    }
    for (po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
        po_State->m_poResObj->fv_vExecCmd(0x20, this);
}

void usnd::CActorProgramContext::f_vSetRunningObjResident(CResObj *po_Obj)
{
    f_poFindState(*po_Obj)->m_bResident = true;
}

bool usnd::CActorProgramContext::fv_bGetRunningObjUserData(CResObj *po_Obj, void *&rpv_UserData, int &ri_UserDataSize, unsigned int &rui_Instance)
{
    CResObjState *po_State;

    m_oMutex.f_vEnter();
    po_State = f_poFindState(*po_Obj);
    if (!po_State)
    {
        m_oMutex.f_vLeave();
        return false;
    }
    rpv_UserData = po_State->m_pvUserData;
    ri_UserDataSize = po_State->m_iUserDataSize;
    rui_Instance = po_State->m_uiInstance;
    m_oMutex.f_vLeave();
    return true;
}

CVar *usnd::CActorProgramContext::fv_poCreateVar(const char *sz_Name, const CSndVarType &ro_Type, const CVarData *po_Data)
{
    CVar *po_Var = ro_Type.fv_poCreateVar(sz_Name, po_Data);

    m_oVariables.insert(CVarPtrMap::V(po_Var->m_oName.c_str(), po_Var));
    if (ms_poNotifTarget)
        ms_poNotifTarget->fv_vUnknown2(m_pActor, po_Var);
    return po_Var;
}
