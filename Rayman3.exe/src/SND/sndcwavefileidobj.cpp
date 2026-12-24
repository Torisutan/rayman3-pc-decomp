#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CWaveFileIdObj::ms_oClassInfo("CWaveFileIdObj", sizeof(CWaveFileIdObj), 3, &CRefIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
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
