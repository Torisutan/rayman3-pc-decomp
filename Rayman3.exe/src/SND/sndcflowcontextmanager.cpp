#include "SND/sndcflowcontext.hpp"

using namespace usnd;

int usnd::CFlowContextManager::f_eGetWritingMode(void)
{
    return m_eWritingMode;
}

bool usnd::CFlowContextManager::f_bGetSwapWhenReading(void)
{
    return m_bSwapWhenReading;
}

usnd::CFlowContextManager::CFlowContextManager(void)
    : m_bInEditor(false), m_eWritingMode(0), m_bSwapWhenReading(false)
{
}

usnd::CFlowContextManager::~CFlowContextManager()
{
}

CFlowContext *usnd::CFlowContextManager::fv_poGetFlowContext(CFlow &ro_Flow)
{
    smap<CFlow *, CFlowContext *, less<CFlow *> >::iterator o_It = m_oContexts.find(&ro_Flow);

    if (o_It == m_oContexts.end())
        return 0;
    return (*o_It).second;
}

bool usnd::CFlowContextManager::fv_bUnregisterContext(CFlow &ro_Flow)
{
    smap<CFlow *, CFlowContext *, less<CFlow *> >::iterator o_It;

    o_It = m_oContexts.find(&ro_Flow);
    if (o_It == m_oContexts.end())
        return false;
    m_oContexts.erase(&ro_Flow);
    return true;
}

void usnd::CFlowContextManager::fv_vRegisterFlowContext(CFlowContext &ro_Context)
{
    m_oContexts.insert(spair<CFlow *const, CFlowContext *>(&ro_Context.m_roFlow, &ro_Context));
}

bool usnd::CFlowContextManager::fv_bInEditor(void)
{
    return m_bInEditor;
}

void usnd::CFlowContextManager::fv_vSetEditorMode(bool bInEditor)
{
    m_bInEditor = bInEditor;
}

CFlowContextManager &usnd::CFlowContextManager::fs_roGetInst(void)
{
    static CFlowContextManager o_Inst;

    return o_Inst;
}
