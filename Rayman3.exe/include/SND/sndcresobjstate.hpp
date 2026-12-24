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

struct tdstNamedHandlerCall
{
    const char *m_szName;
    void       *m_pvParams;
};

struct tdstProgHandlerCall
{
    const char *m_szName;
    void       *m_pvParams;
    bool        m_bUnknown08;
};

struct tdstValueCmd
{
    int   m_iSource;
    float m_fValue;
};

class CResObjState
{
public:
    SND_M_UsndNewDelete
    CResObjState(void);
    ~CResObjState();
    void f_vScanAvailableCommands(void);
    char f_bIsPlaying(void);
    void f_vInvalidate(void);
    void f_vSetValue(CResObj &ro_Obj, void *pv_UserData, int i_UserDataSize, CResObj *po_Owner);
    void f_vSetValue(CResObj &ro_Obj, CResObjState &ro_Parent);
    void f_vSetUserData(void *pv_UserData, int i_UserDataSize, bool bAddRef);
    void f_vIsolate(void);
    void f_vExecCmd(unsigned int uiCmd, void *pv_Param);
    bool f_bHasUserData(const void *pv_UserData, int i_UserDataSize) const
    {
        if (m_iUserDataSize != i_UserDataSize)
            return false;
        if (m_iUserDataSize <= 0)
            return m_pvUserData == pv_UserData;
        return usnd_memcmp(m_pvUserData, pv_UserData, m_iUserDataSize) == 0;
    }
    static unsigned int ms_uiNextInstanceId;
    CResObj      *m_poResObj;
    unsigned int  m_uiInstance;
    bool          m_bPlayable;
    bool          m_b2DRes;
    bool          m_b3DRes;
    bool          m_bHasPosition;
    bool          m_bAcceptsSet2DParamsCmd;
    bool          m_bOwnerIsAProgram;
    bool          m_bResident;
    void         *m_pvUserData;
    int           m_iUserDataSize;
    CResObjState *m_poNext;
    CResObjState *m_poPrevious;
    CResObj      *m_poOwner;
    unsigned int  m_uiLockCount;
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
    if (m_poOwner && m_bOwnerIsAProgram)
    {
        CBoolRefParam oDone;
        tdstParentCmd stCmd;

        stCmd.m_p_uiCmd = &uiCmd;
        stCmd.m_pvParam = &oDone;
        m_poOwner->fv_vExecCmd(1000, &stCmd);
        if (oDone.f_bGetValue() == true)
            return;
    }
    m_poResObj->fv_vExecCmd(uiCmd, pv_Param);
}

inline char CResObjState::f_bIsPlaying(void)
{
    if (!m_bPlayable)
        return true;

    CBoolRefParam oPlaying;

    f_vExecCmd(4, &oPlaying);
    return oPlaying.f_bGetValue();
}
}

#endif
