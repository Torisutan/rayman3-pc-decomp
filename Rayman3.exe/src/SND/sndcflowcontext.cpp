#include "SND/sndcflowcontext.hpp"

using namespace usnd;

usnd::CFlowContext::CFlowContext(bool bUnknown, const char *cz_Name, CFlow &ro_Flow, unsigned int uiUnknown)
    : m_oName(cz_Name), m_bUnknownC(bUnknown), m_roFlow(ro_Flow), m_uiUnknown14(uiUnknown)
{
    CFlowContextManager::fs_roGetInst().fv_vRegisterFlowContext(*this);
}

usnd::CFlowContext::~CFlowContext()
{
    CFlowContextManager::fs_roGetInst().fv_bUnregisterContext(m_roFlow);
}

CFlowContext *usnd::CFlowContext::fs_poGetFlowContext(CFlow &ro_Flow)
{
    return CFlowContextManager::fs_roGetInst().fv_poGetFlowContext(ro_Flow);
}

bool usnd::CFlowContext::f_bInEditor(void)
{
    return CFlowContextManager::fs_roGetInst().fv_bInEditor();
}
