#ifndef SND_SNDCFLOWCONTEXT_HPP
#define SND_SNDCFLOWCONTEXT_HPP

#include "SND/sstring.hpp"

#define SND_M_UsndNewDelete \
    void *operator new(size_t ui_Size) { return usnd_malloc(ui_Size); } \
    void operator delete(void *pv_Ptr) { usnd_free(pv_Ptr); }

namespace usnd
{
class CFlow;

class CFlowContext
{
public:
    CFlowContext(bool bUnknown, const sstring &ro_Name, CFlow &ro_Flow, unsigned int uiUnknown);
    ~CFlowContext();
    static CFlowContext *fs_poGetFlowContext(CFlow &ro_Flow);
    bool f_bInEditor(void);
    sstring      m_oName;
    bool         m_bUnknownC;
    CFlow       &m_roFlow;
    unsigned int m_uiUnknown14;
};

class CFlowContextManager
{
public:
    CFlowContextManager(void);
    ~CFlowContextManager();
    static CFlowContextManager &fs_roGetInst(void);
    virtual CFlowContext *fv_poGetFlowContext(CFlow &ro_Flow);
    virtual bool fv_bUnregisterContext(CFlow &ro_Flow);
    virtual void fv_vRegisterFlowContext(CFlowContext &ro_Context);
    virtual bool fv_bInEditor(void);
    virtual void fv_vSetEditorMode(bool bInEditor);
    int f_eGetWritingMode(void);
    bool f_bGetSwapWhenReading(void);
    smap<CFlow *, CFlowContext *, less<CFlow *> > m_oContexts;
    bool m_bInEditor;
    int  m_eWritingMode;
    bool m_bSwapWhenReading;
};
}

#endif
