#include "SND/sndcwavresdata.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndpath.hpp"

#include <string.h>

using namespace usnd;

CClassInfo usnd::CWaveFileIdObj::ms_oClassInfo("CWaveFileIdObj", sizeof(CWaveFileIdObj), 3, &CRefIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CWaveFileIdObj::fs_poCreateObj(void)
{
    return new CWaveFileIdObj;
}

usnd::CWaveFileIdObj::CWaveFileIdObj(void) : m_fUnknown10(0.0f), m_uiUnknown14(0), m_uiUnknown18(0), m_poEdiWaveFile(NULL)
{
    m_ucUnknown2C = 1;
}

const CClassInfo &usnd::CWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CWaveFileIdObj::~CWaveFileIdObj()
{
    delete m_poEdiWaveFile;
    m_poEdiWaveFile = NULL;
}

CEdiWaveFile *usnd::CWaveFileIdObj::f_poGetEdiWaveFile(void)
{
    return m_poEdiWaveFile;
}

void usnd::CWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CRefIdObj::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, fs_roGetPrivateClassInfo().m_uiVersion);
    WriteToFlow(ro_Flow, m_fUnknown10);
    WriteToFlow(ro_Flow, (char)m_ucUnknown2C);
    if (m_ucUnknown2C & 1)
    {
        char cz_Path[256];
        CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

        if (!usnd_uiComputeRelativePath(po_Context->m_oName.c_str(), m_oUnknown20.c_str(), cz_Path, 0xFF))
            m_oUnknown24.assign(cz_Path, strlen(cz_Path));

        unsigned int uiSize = m_oUnknown24.size();

        WriteToFlow(ro_Flow, uiSize);
        if (uiSize)
            ro_Flow.fv_uiWrite(m_oUnknown24.c_str(), uiSize, 1);
    }
    else
    {
        unsigned int uiUnknown = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_uiUnknown14;

        m_oUnknown20 = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_oName.c_str();

        unsigned int uiPos = ro_Flow.fv_uiGetPos();

        m_uiUnknown14 = uiPos + uiUnknown;
        m_poEdiWaveFile->fv_vWriteToFlow(ro_Flow);
        m_uiUnknown18 = ro_Flow.fv_uiGetPos() - uiPos;
    }
}
