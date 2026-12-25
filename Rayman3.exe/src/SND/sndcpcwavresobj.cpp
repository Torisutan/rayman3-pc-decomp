#include <math.h>
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknownWav8::CUnknownWav8(CPCWavResData &ro_ResData) : CUnknownWav5(ro_ResData)
{
    m_pvHandle = m_poSample->fv_pvUnknown8();
    fv_vSetVol(m_o2DParams.m_fVol);
    m_poSample->fv_vUnknown30(ro_ResData.m_fUnknown1C, m_pvHandle);
}

usnd::CUnknownWav8::~CUnknownWav8()
{
    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (m_pvHandle)
    {
        m_poSample->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
    ro_ResData.FUN_0041d340(this);
}

void usnd::CUnknownWav8::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    m_poUnknown48->fv_vNotify(this, 0);
}

void usnd::CUnknownWav8::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    switch (uiCmd)
    {
    case 1003:
        m_poUnknown48 = *(CNotifTarget **)pv_Param;
        m_poSample->fv_bUnknown10(m_pvHandle, CUnknownWav6::FUN_0042d9e0(), CUnknownWav6::FUN_00458cf0(this));
        break;
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
}

usnd::CUnknownWav7::CUnknownWav7(CPCWavResData &ro_ResData) : CUnknownWav5(ro_ResData)
{
}

usnd::CUnknownWav7::~CUnknownWav7()
{
}

usnd::CUnknownWav5::CUnknownWav5(CPCWavResData &ro_ResData) : CWavResObj(ro_ResData)
{
    CPCWaveFileIdObj *po_File = (CPCWaveFileIdObj *)(CWaveFileIdObj *)ro_ResData.m_oWaveFile;

    m_poSample = po_File->FUN_0041d790();
    if (m_poSample && (ro_ResData.m_ucUnknown3C & 1))
        ((CUnknownWav4 *)m_poSample)->FUN_00429458(true);
}

usnd::CUnknownWav5::~CUnknownWav5()
{
}

CUnknownWav6::tdfnProc usnd::CUnknownWav6::FUN_0042d9e0(void)
{
    return FUN_0042d9f0;
}

void usnd::CUnknownWav6::FUN_0042d9f0(void *pv_This)
{
    ((CNotifTarget *)pv_This)->fv_vNotify(NULL, 0);
}
