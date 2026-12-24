#include "SND/sndproginstrs.hpp"
#include "SND/sndcresobjstate.hpp"

using namespace usnd;

usnd::CTimers::CTimers(void) : m_uiNextId(1)
{
}

usnd::CTimers::~CTimers()
{
}

unsigned int usnd::CTimers::FUN_0042a140(unsigned int uiDelay, CNotifTarget *po_Target)
{
    unsigned int uiId = m_uiNextId;
    spair<CTimerMap::iterator, bool> oResult;
    CTimerMap::iterator it;

    oResult = m_oTimers.insert(CTimerMap::V(uiId, CTimer()));
    (*oResult.first).second.f_bSet(uiDelay, uiDelay, po_Target, 0, true);
    it = m_oTimers.end();
    --it;
    m_uiNextId = (*it).first + 1;
    return uiId;
}

static const char *DAT_005ba4c8[] =
{
    "OnPlay()<Std>", "OnStop()<Std>", "OnPause<Std>", "OnResume<Std>", "OnIsPlaying<Std>", 0,
    "OnSetVol<Std>", 0, 0, 0, 0, 0,
    "OnSetPitch<Std>", 0, 0, 0, 0, 0,
    0, "OnSetPan<Std>", 0, 0,
    0, "OnSet2DParams<Std>"
};

void usnd::CTimers::FUN_0042a220(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        (*it).second.f_vKill();
}

void usnd::CTimers::FUN_0042a250(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        (*it).second.f_vPause();
}

void usnd::CTimers::FUN_0042a280(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        (*it).second.f_vResume();
}

bool usnd::CTimers::FUN_0042a2b0(void)
{
    for (CTimerMap::iterator it = m_oTimers.begin(); it != m_oTimers.end(); it++)
        if ((*it).second.f_bIsSet())
            return true;
    return false;
}

void usnd::CTimers::FUN_00429ff0(unsigned int uiId)
{
    m_oTimers.erase(uiId);
}

usnd::CProgramResObj::CProgramResObj(CProgramResData &ro_ResData)
    : CResObj(ro_ResData, CProgramResType::fs_roGetInst()), m_pfnGetFn(CProgInstrs::fs_poGetFn), m_bInitialised(false), m_iNbObjRefs(0), m_bPlayed(false), m_poContext(0)
{
    unsigned char *p_ucProgram = ((CProgramResData &)f_roGetResData()).f_pcGetDataPtr();

    if (m_oGlobals.f_bInit(ro_ResData.m_oHdr, p_ucProgram, this))
    {
        m_bInitialised = true;

        CPrgDbgCtrl &ro_Ctrl = CPrgDbgCtrl::fs_roGetInst();

        ro_Ctrl.f_roGetInterf().fv_vNewPrgObj(this);
    }
}

usnd::CProgramResObj::~CProgramResObj()
{
    if (m_bInitialised)
    {
        CProgramResData *po_Data = (CProgramResData *)&f_roGetResData();

        if (po_Data)
            f_bInterpretDestr(m_poContext, po_Data->m_oHdr);
    }
}

void usnd::CProgramResObj::FUN_0042a410(CProgramContext *po_Context)
{
    m_poContext = po_Context;
    m_bInitialised = true;
    m_bPlayed = false;
    f_bInterpretConstr(m_poContext, ((CProgramResData &)f_roGetResData()).m_oHdr);
}

bool usnd::CProgramResObj::FUN_0042a440(const char *sz_Name, void *pv_Params)
{
    CProgHdlr *po_Handler = FUN_0042ae00().m_oHdlrMgr.fv_poGetHdlr(sz_Name);

    if (!po_Handler)
        return false;
    f_vInterpretHdlr(*po_Handler, pv_Params, sz_Name);
    return true;
}

void usnd::CProgramResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();
    CProgHdlr *po_Handler;

    switch (uiCmd)
    {
    case 2:
        m_oTimers.FUN_0042a250();
        po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(2);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, DAT_005ba4c8[2]);
        break;
    case 3:
        m_oTimers.FUN_0042a280();
        po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(3);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, DAT_005ba4c8[3]);
        break;
    case 4:
        if (!m_bInitialised)
        {
            ((CBoolRefParam *)pv_Param)->f_vSetValue(false);
            break;
        }
        switch (((CProgramResData &)f_roGetResData()).m_uiFlags & 7)
        {
        case 0:
            po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(4);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, pv_Param, DAT_005ba4c8[4]);
            else
                ((CBoolRefParam *)pv_Param)->f_vSetValue(true);
            break;
        case 2:
            {
                CProgramResData &ro_ResData = (CProgramResData &)f_roGetResData();

                ((CBoolRefParam *)pv_Param)->f_vSetValue(false);

                unsigned int uiNb = ro_ResData.m_oHdr.m_uiObjectVarNb;

                for (unsigned int ui = 0; ui < uiNb; ui++)
                {
                    unsigned short uwPos = ro_ResData.m_p_uwObjectVars[ui];
                    CResObj *po_Obj = *(CResObj **)&FUN_0042ae00().m_p_ucGlobals[uwPos];

                    if (po_Obj)
                    {
                        po_Obj->fv_vExecCmd(4, pv_Param);
                        if (((CBoolRefParam *)pv_Param)->f_bGetValue() == true)
                            return;
                    }
                }
                if (m_oTimers.FUN_0042a2b0())
                    ((CBoolRefParam *)pv_Param)->f_vSetValue(true);
            }
            break;
        case 1:
            ((CBoolRefParam *)pv_Param)->f_vSetValue(true);
            break;
        case 3:
            ((CBoolRefParam *)pv_Param)->f_vSetValue(!m_bPlayed);
            break;
        case 4:
            ((CBoolRefParam *)pv_Param)->f_vSetValue(false);
            break;
        }
        break;
    case 5:
        m_oMutex.f_vEnter();
        FUN_0042a440(((tdstHandlerCall *)pv_Param)->m_poName->c_str(), ((tdstHandlerCall *)pv_Param)->m_pvParams);
        m_oMutex.f_vLeave();
        break;
    case 0:
    case 1:
    case 6:
    case 12:
        po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(uiCmd);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, DAT_005ba4c8[uiCmd]);
        if (uiCmd == 0)
            m_bPlayed = true;
        break;
    case 0x20:
        m_oMutex.f_vEnter();
        FUN_0042a410((CProgramContext *)pv_Param);
        FUN_0042aad0(m_poContext, ro_Data.m_oHdr);
        m_oMutex.f_vLeave();
        break;
    case 22:
        po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(22);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, DAT_005ba4c8[22]);
        else
        {
            float *p_fParams = (float *)pv_Param;

            po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(6);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, &p_fParams[2], DAT_005ba4c8[6]);
            po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(12);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, &p_fParams[1], DAT_005ba4c8[12]);
            po_Handler = FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(18);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, p_fParams, DAT_005ba4c8[18]);
        }
        break;
    case 0x3E8:
        {
            tdstParentCmd *p_stCmd = (tdstParentCmd *)pv_Param;
            unsigned int uiQuery = *p_stCmd->m_p_uiCmd;
            CBoolRefParam *po_Done = (CBoolRefParam *)p_stCmd->m_pvParam;

            po_Done->f_vSetValue(FUN_0042ae00().m_oHdlrMgr.f_poGetCmdHdlr(uiQuery) != 0);
        }
        break;
    case 0x3EA:
        m_oMutex.f_vEnter();
        m_poContext->fv_vAddRunningObjRef(*this);
        m_oMutex.f_vLeave();
        break;
    case 0x3EB:
        m_oMutex.f_vEnter();
        m_poContext->fv_vReleaseRunningObjRef(*this);
        m_oMutex.f_vLeave();
        break;
    case 0x3E9:
    case 0x3EF:
        FUN_0042a440(((tdstNamedHandlerCall *)pv_Param)->m_szName, ((tdstNamedHandlerCall *)pv_Param)->m_pvParams);
        break;
    case 0x3EE:
        m_oMutex.f_vEnter();
        m_oTimers.FUN_0042a220();
        f_bInterpretDestr(m_poContext, ro_Data.m_oHdr);
        m_oMutex.f_vLeave();
        break;
    case 0x3EC:
        {
            m_oMutex.f_vEnter();

            tdstStartTimer *p_stStart = (tdstStartTimer *)pv_Param;
            unsigned int *p_uiId = p_stStart->m_p_uiId;
            unsigned int uiDelay = p_stStart->m_uiDelay;
            CNotifTarget *po_Target = p_stStart->m_poTarget;

            if (!po_Target)
            {
                *p_uiId = 0xFFFF;
                return;
            }
            *p_uiId = m_oTimers.FUN_0042a140(uiDelay, po_Target);
            m_oMutex.f_vLeave();
        }
        break;
    case 0x3ED:
        m_oMutex.f_vEnter();
        m_oTimers.FUN_00429ff0(*(unsigned int *)pv_Param);
        m_oMutex.f_vLeave();
        break;
    }
}

void usnd::CProgramResObj::f_vInterpretHdlr(CHandler &ro_Handler, void *pv_Params, const char *sz_Name)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (ro_Handler.m_poResObj == this && oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, (unsigned char *)pv_Params))
    {
        oContext.FUN_0048E060(*m_poContext);
        if (oContext.f_bSetForHdlr(ro_Handler))
        {
            CPrgDbgCtrl &ro_Ctrl = CPrgDbgCtrl::fs_roGetInst();

            ro_Ctrl.f_roGetInterf().fv_vHdlrCall(oContext, sz_Name);
            FUN_0042add0(oContext);
        }
    }
}

bool usnd::CProgramResObj::FUN_0042aad0(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    bool bOk = true;
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.FUN_0048E060(*po_Context);
    if (oContext.f_bSetForMain(ro_Hdr))
    {
        if (!FUN_0042add0(oContext))
            bOk = false;
    }
    return bOk;
}

bool usnd::CProgramResObj::f_bInterpretConstr(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.FUN_0048E060(*po_Context);
    if (!oContext.f_bSetForConstr(ro_Hdr))
        return false;
    *(CProgramResObj **)oContext.m_p_ucGlobals = this;
    m_bInitialised = FUN_0042add0(oContext);
    return m_bInitialised;
}

bool usnd::CProgramResObj::f_bInterpretDestr(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    bool bOk;
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.FUN_0048E060(*po_Context);
    *(CProgramResObj **)oContext.m_p_ucGlobals = 0;
    if (!oContext.f_bSetForDestr(ro_Hdr))
        return false;
    bOk = FUN_0042add0(oContext);
    m_bInitialised = false;
    return bOk;
}

bool usnd::CProgramResObj::FUN_0042add0(CProgExecContext &ro_Context)
{
    while (true)
    {
        if (ro_Context.m_uiCodePos >= ro_Context.m_uiCodeSize)
            break;

        unsigned short uwInstr = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
        tdpfn_vProgInstr pfn_vInstr = ro_Context.m_ro_pfnGetFn(uwInstr);

        pfn_vInstr(ro_Context);
    }
    return true;
}

CProgGlobals &usnd::CProgramResObj::FUN_0042ae00(void)
{
    return m_oGlobals;
}
