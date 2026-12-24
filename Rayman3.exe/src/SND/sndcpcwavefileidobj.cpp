#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CPCWaveFileIdObj::ms_oClassInfo("CPCWaveFileIdObj", sizeof(CPCWaveFileIdObj), 3, &CWaveFileIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CPCWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CPCWaveFileIdObj::fs_poCreateObj(void)
{
    return new CPCWaveFileIdObj;
}

usnd::CPCWaveFileIdObj::CPCWaveFileIdObj(void) : m_poSample(NULL)
{
    m_poEdiWaveFile = new CUnknownWav9;
}

const CClassInfo &usnd::CPCWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CPCWaveFileIdObj::~CPCWaveFileIdObj()
{
    if (m_poSample)
    {
        delete m_poSample;
        m_poSample = NULL;
    }
}

void usnd::CPCWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vReadFromFlow(ro_Flow);
    if (!(m_ucUnknown2C & 2) && !CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        FUN_0041d590();
}

CUnknownWav2 *usnd::CPCWaveFileIdObj::FUN_0041d790(void)
{
    if (m_ucUnknown2C & 2)
        return NULL;
    if (!m_poSample)
        FUN_0041d590();
    return m_poSample;
}

void usnd::CPCWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vWriteToFlow(ro_Flow);
}
