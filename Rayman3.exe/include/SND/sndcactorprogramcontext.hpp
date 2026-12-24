#ifndef SND_SNDCACTORPROGRAMCONTEXT_HPP
#define SND_SNDCACTORPROGRAMCONTEXT_HPP

#include "SND/sndcprogramcontext.hpp"
#include "SND/sndcresobjstate.hpp"
#include "SND/sndthread.hpp"

class CActorObj;

namespace usnd
{

class CUnknownNotifTarget
{
public:
    virtual void fv_vUnknown0(CActorObj *po_Actor, CResObj *po_Obj) = 0;
    virtual void fv_vUnknown1(CActorObj *po_Actor, CResObj *po_Obj) = 0;
    virtual void fv_vUnknown2(CActorObj *po_Actor, CVar *po_Var) = 0;
    virtual void fv_vUnknown3(void) = 0;
    virtual void fv_vUnknown4(CActorObj *po_Actor) = 0;
    virtual void fv_vUnknown5(CActorObj *po_Actor) = 0;
    virtual void fv_vUnknown6(CActorObj *po_Actor) = 0;
};

class CActorProgramContext : public CProgramContext, public CVarAccess
{
public:
    CActorProgramContext(CActorObj *po_Actor);
    ~CActorProgramContext();
    virtual void fv_vAddRunningObj(CResObj &ro_Obj, const sstring &ro_Name, bool bResident, CResObj *po_Parent);
    virtual void fv_vRemoveRunningObj(CResObj &ro_Obj);
    virtual void fv_vUnknown2(const sstring &ro_Name, slist<CResObj *> &ro_Objs);
    virtual void fv_uiGetAllRunningObjs(slist<CResObj *> &ro_Objs);
    virtual void fv_vCallHandler(const sstring &ro_Name, void *pv_Params);
    virtual bool fv_bGetRunningObjUserData(CResObj &ro_Obj, sstring &ro_Name, unsigned int &rui_Id);
    virtual void fv_vAddRunningObjRef(CResObj &ro_Obj);
    virtual void fv_vReleaseRunningObjRef(CResObj &ro_Obj);
    virtual unsigned char fv_bAreThereRunningObjs(void);
    virtual CVar *fv_poGetVar(const char *sz_Name);
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CSndVarType &ro_Type, const CVarData *po_Data);
    void f_vUpdateRunningObjs(void);
    void f_vRefresh(void);
    void f_vKill(void);
    static CUnknownNotifTarget *ms_poNotifTarget;
    CResObjState m_oHead;
    CActorObj   *m_poActor;
    CVarPtrMap   m_oVars;
    CCritSect    m_oCritSect;
};
}

#endif
