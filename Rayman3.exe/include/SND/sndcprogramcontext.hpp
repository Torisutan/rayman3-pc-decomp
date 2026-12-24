#ifndef SND_SNDCPROGRAMCONTEXT_HPP
#define SND_SNDCPROGRAMCONTEXT_HPP

#include "SND/slist.hpp"
#include "SND/sndresdata.hpp"
#include "SND/sndvar.hpp"

namespace usnd
{
class CProgramContext
{
public:
    CProgramContext(void) : m_poGlobVarAcc(0), m_poOwnerVarAcc(0) {}
    void f_vSetVarAccess(CVarAccess *po_First, CVarAccess *po_Second)
    {
        m_poGlobVarAcc = po_First;
        m_poOwnerVarAcc = po_Second;
    }
    virtual void fv_vAddRunningObj(CResObj &ro_Obj, void *pv_UserData, int s32_Data, bool b_Flag, CResObj *po_Parent) = 0;
    virtual bool fv_bAddRunningObj(CResObj &ro_Obj, CResObj &ro_Parent, bool b_Flag) = 0;
    virtual void fv_vRemoveRunningObj(CResObj &ro_Obj) = 0;
    virtual unsigned int fv_uiGetAllRunningObjs(CResObj **ppo_Objs, unsigned int ui_Max) = 0;
    virtual void fv_vCallHandler(const char *sz_Name, void *pv_Param) = 0;
    virtual void fv_vAddRunningObjRef(CResObj &ro_Obj) = 0;
    virtual void fv_vReleaseRunningObjRef(CResObj &ro_Obj) = 0;
    virtual bool fv_bAreThereRunningObjs(void) = 0;
    CVarAccess *f_poGetVarAccess04(void);
    CVarAccess *f_poGetVarAccess08(void);
    CVarAccess *m_poGlobVarAcc;
    CVarAccess *m_poOwnerVarAcc;
};
}

#endif
