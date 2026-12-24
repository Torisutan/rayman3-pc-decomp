#ifndef SND_SNDCACTORPROGRAMCONTEXT_HPP
#define SND_SNDCACTORPROGRAMCONTEXT_HPP

#include "SND/sndcprogramcontext.hpp"
#include "SND/sndcresobjstate.hpp"
#include "SND/sndthread.hpp"

class CActorResObj;

namespace usnd
{

class CUnknownNotifTarget
{
public:
    virtual void fv_vUnknown0(CActorResObj *po_Actor, CResObj *po_Obj) = 0;
    virtual void fv_vUnknown1(CActorResObj *po_Actor, CResObj *po_Obj) = 0;
    virtual void fv_vUnknown2(CActorResObj *po_Actor, CVar *po_Var) = 0;
    virtual void fv_vUnknown3(void) = 0;
    virtual void fv_vUnknown4(CActorResObj *po_Actor) = 0;
    virtual void fv_vUnknown5(CActorResObj *po_Actor) = 0;
    virtual void fv_vUnknown6(CActorResObj *po_Actor) = 0;
};

class CActorProgramContext : public CProgramContext, public CVarAccess
{
public:
    CActorProgramContext(CActorResObj *po_Actor);
    ~CActorProgramContext();
    virtual void fv_vAddRunningObj(CResObj &ro_Obj, void *pv_UserData, int s32_Data, bool b_Flag, CResObj *po_Parent);
    virtual bool fv_bAddRunningObj(CResObj &ro_Obj, CResObj &ro_Parent, bool b_Flag);
    virtual void fv_vRemoveRunningObj(CResObj &ro_Obj);
    virtual unsigned int fv_uiGetAllRunningObjs(CResObj **ppo_Objs, unsigned int ui_Max);
    virtual void fv_vCallHandler(const char *sz_Name, void *pv_Param);
    virtual void fv_vAddRunningObjRef(CResObj &ro_Obj);
    virtual void fv_vReleaseRunningObjRef(CResObj &ro_Obj);
    virtual bool fv_bAreThereRunningObjs(void);
    virtual unsigned int fv_uiGetRunningObjsWithUserData(const void *pv_UserData, int i_UserDataSize, CResObj **ppo_Objs, unsigned int ui_Max);
    virtual CVar *fv_poGetVar(const char *sz_Name);
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CSndVarType &ro_Type, const CVarData *po_Data);
    void f_vUpdateRunningObjs(void);
    void f_vRefresh(void);
    void f_vKill(void);
    void f_vExecCmdOnObjsWithUserData(unsigned int uiCmd, const void *pv_UserData, int i_UserDataSize)
    {
        for (CResObjState *po_State = m_oObjStates.m_poNext; po_State; po_State = po_State->m_poNext)
        {
            if (po_State->f_bHasUserData(pv_UserData, i_UserDataSize))
                po_State->f_vExecCmd(uiCmd, NULL);
        }
    }
    virtual bool fv_bGetRunningObjUserData(CResObj *po_Obj, void *&rpv_UserData, int &ri_UserDataSize, unsigned int &rui_Instance);
    void f_vSetRunningObjResident(CResObj *po_Obj);
    CResObjState *f_poAddState(CResObj &ro_Obj, void *pv_UserData, int i_UserDataSize, CResObj *po_Owner);
    CResObjState *f_poAddState(CResObj &ro_Obj, CResObjState &ro_Parent);
    CResObjState *f_poFindState(CResObj &ro_Obj);
    static CUnknownNotifTarget *ms_poNotifTarget;
    CResObjState  m_oObjStates;
    CActorResObj *m_pActor;
    CVarPtrMap    m_oVariables;
    CCritSect     m_oMutex;
};
}

#endif
