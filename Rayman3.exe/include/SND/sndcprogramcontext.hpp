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
    CProgramContext(void);
    void f_vSetVarAccess(CVarAccess *po_First, CVarAccess *po_Second);
    virtual void fv_vAddRunningObj(CResObj &ro_Obj, const sstring &ro_Name, bool bResident, CResObj *po_Parent) = 0;
    virtual void fv_vRemoveRunningObj(CResObj &ro_Obj) = 0;
    virtual void fv_vUnknown2(const sstring &ro_Name, slist<CResObj *> &ro_Objs) = 0;
    virtual void fv_uiGetAllRunningObjs(slist<CResObj *> &ro_Objs) = 0;
    virtual void fv_vCallHandler(const sstring &ro_Name, void *pv_Params) = 0;
    virtual bool fv_bGetRunningObjUserData(CResObj &ro_Obj, sstring &ro_Name, unsigned int &rui_Id) = 0;
    virtual void fv_vAddRunningObjRef(CResObj &ro_Obj) = 0;
    virtual void fv_vReleaseRunningObjRef(CResObj &ro_Obj) = 0;
    virtual unsigned char fv_bAreThereRunningObjs(void) = 0;
    CVarAccess *f_poGetVarAccess04(void);
    CVarAccess *f_poGetVarAccess08(void);
    CVarAccess *m_poVarAccess04;
    CVarAccess *m_poVarAccess08;
};
}

#endif
