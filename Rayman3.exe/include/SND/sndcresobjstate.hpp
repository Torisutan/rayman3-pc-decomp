#ifndef SND_SNDCRESOBJSTATE_HPP
#define SND_SNDCRESOBJSTATE_HPP

#include "SND/sndresdata.hpp"
#include "SND/sndcboolrefparam.hpp"

namespace usnd
{

struct tdstParentCmd
{
    unsigned int *m_p_uiCmd;
    void         *m_pvParam;
};

struct tdstHandlerCall
{
    const sstring *m_poName;
    void          *m_pvParams;
};

class CResObjState
{
public:
    SND_M_UsndNewDelete
    CResObjState(void);
    ~CResObjState();
    void f_vScanAvailableCommands(void);
    void f_vInvalidate(void);
    void f_vSetValue(CResObj &ro_Obj, const sstring &ro_Name, CResObj *po_Parent);
    void f_vIsolate(void);
    void f_vExecCmd(unsigned int uiCmd, void *pv_Param);
    static unsigned int ms_uiNextInstanceId;
    CResObj      *m_poObj;
    sstring       m_oName;
    unsigned int  m_uiInstanceId;
    bool          m_bPlayable;
    bool          m_bRes2D;
    bool          m_bUnknown16;
    bool          m_bRes3D;
    bool          m_bUnknown18;
    bool          m_bParentCmds;
    CResObjState *m_poNext;
    CResObjState *m_poPrev;
    CResObj      *m_poParent;
    int           m_iNbRefs;
};

class CResObjStatePool
{
public:
    CResObjStatePool(void);
    ~CResObjStatePool();
    static CResObjStatePool &fs_roGetInst(void);
    CResObjState *f_poGetAState(void);
    void f_vSalvageState(CResObjState *po_State);
    CResObjState *m_poFirst;
};

inline void CResObjState::f_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    if (m_poParent && m_bParentCmds)
    {
        CBoolRefParam oDone;
        tdstParentCmd stCmd;

        stCmd.m_p_uiCmd = &uiCmd;
        stCmd.m_pvParam = &oDone;
        m_poParent->fv_vExecCmd(0x3EA, &stCmd);
        if (oDone.f_bGetValue() == true)
            return;
    }
    m_poObj->fv_vExecCmd(uiCmd, pv_Param);
}
}

#endif
