#ifndef SND_SNDCPROGRAMRESOBJ_HPP
#define SND_SNDCPROGRAMRESOBJ_HPP

#include "SND/sndcprogramhdr.hpp"
#include "SND/sndcprogramcontext.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndthread.hpp"

namespace usnd
{
class CProgExecContext;

typedef void (*tdpfn_vProgInstr)(CProgExecContext &ro_Context);
typedef tdpfn_vProgInstr (*tdpfn_poGetFn)(unsigned short uwInstr);

struct tdstHandlerHdr
{
    unsigned int m_uiCodePos;
    unsigned int m_uiCodeSize;
    unsigned int m_uiStackSize;
};

struct tdstNamedHandlerHdr
{
    unsigned int m_uiCodePos;
    unsigned int m_uiCodeSize;
    unsigned int m_uiStackSize;
    unsigned int m_uiNamePos;
};

class CNotifTarget
{
public:
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param) = 0;
};

class CHandler : public CNotifTarget
{
public:
    CHandler(CResObj *po_ResObj);
    virtual void fv_vUnknown1(void *pv_Sender, void *pv_Param) = 0;
    virtual ~CHandler();
    CResObj        *f_poGetResObj(void) const;
    CResObj        *m_poResObj;
};

class CProgHdlr : public CHandler
{
public:
    CProgHdlr(tdstNamedHandlerHdr &ro_Hdr, CResObj *po_ResObj, const char *sz_Name);
    virtual void fv_vNotify(void *pv_Sender, void *pv_Param);
    virtual void fv_vUnknown1(void *pv_Sender, void *pv_Param);
    virtual ~CProgHdlr();
    SND_M_UsndNewDelete
    tdstNamedHandlerHdr *m_p_stHdr;
    const char     *m_szName;
};

class CHdlrMgr
{
public:
    CHdlrMgr(void);
    ~CHdlrMgr();
    virtual CProgHdlr *fv_poGetHdlr(const char *sz_Name);
    bool f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CResObj *po_ResObj);

    CProgHdlr *f_poGetCmdHdlr(unsigned int uiCmd)
    {
        int iHandler = m_poHdr->m_aiStdHandlerIds[uiCmd];

        if (iHandler == -1)
            return 0;
        return &m_d_oHdlrs[iHandler];
    }
    CProgHdlr   *m_d_oHdlrs;
    CProgramHdr *m_poHdr;
};

class CProgGlobals
{
public:
    CProgGlobals(void);
    ~CProgGlobals();
    bool f_bInit(CProgramHdr &ro_Hdr, unsigned char *p_ucProgram, CResObj *po_ResObj);
    CHdlrMgr &f_roGetHdlrMgr(void);
    unsigned char  *m_p_ucGlobals;
    tdstHandlerHdr *m_p_stFnHdrs;
    CHdlrMgr        m_oHdlrMgr;
};

class CTimer
{
public:
    CTimer(void);
    ~CTimer();
    bool f_bSet(unsigned int uiDelay, unsigned int uiResolution, CNotifTarget *po_Target, void *pv_Param, bool bOnce);
    void f_vKill(void);
    static void fs_vLowLevelCallBack(unsigned int uiId, void *pv_Param);
    CNotifTarget *m_poTarget;
    void         *m_pvParam;
    tdstTimer    *m_p_stTimer;
    bool          m_bRepeat;
};

struct CTimerMap : public smap<unsigned int, CTimer, less<unsigned int> >
{
};

class CTimers
{
public:
    CTimers(void);
    ~CTimers();
    unsigned int m_uiNextId;
    CTimerMap    m_oTimers;
};

struct tdstStartTimer
{
    unsigned int  m_uiIdType;
    unsigned int *m_p_uiId;
    unsigned int  m_uiDelay;
    CNotifTarget *m_poTarget;
};

class CProgramResObj : public CResObj
{
public:
    CProgramResObj(CProgramResData &ro_ResData);
    virtual ~CProgramResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    void f_vInterpretHdlr(CProgHdlr &ro_Handler, void *pv_Params, const sstring &ro_Name);
    bool f_bInterpretConstr(CProgramContext *po_Context, CProgramHdr &ro_Hdr);
    bool f_bInterpretDestr(CProgramContext *po_Context, CProgramHdr &ro_Hdr);
    bool FUN_0042add0(CProgExecContext &ro_Context);
    CTimers          m_oTimers;
    CProgGlobals     m_oGlobals;
    tdpfn_poGetFn    m_pfnGetFn;
    bool             m_bUnknown34;
    bool             m_bInitialised;
    CCritSect        m_oCritSect;
    CProgramContext *m_poContext;
    int              m_iNbObjRefs;
};

class CPrgDbgInterf
{
public:
    CPrgDbgInterf(void);
    virtual ~CPrgDbgInterf();
    virtual void fv_vHdlrCall(CProgExecContext &ro_Context, const sstring &ro_Name) = 0;
    virtual void fv_vNewPrgObj(CResObj *po_ResObj) = 0;
    virtual void fv_vSetPrgDbgMode(unsigned int uiMode) = 0;
    virtual void fv_vOutput(CProgExecContext &ro_Context, const sstring &ro_Text) = 0;
};

class CPrgDbgCtrl
{
public:
    static CPrgDbgCtrl &fs_roGetInst(void);
    CPrgDbgInterf &f_roGetInterf(void) { return *ms_poInterf; }
    static CPrgDbgInterf *ms_poInterf;
};
}

#endif
