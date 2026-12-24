#include "SND/sndresdata.hpp"

using namespace usnd;

usnd::CResData::CResData(void) : m_uiVersion(0)
{
}

const CClassInfo &usnd::CResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CResData::~CResData()
{
}

void usnd::CResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CRefIdObj::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiVersion);
}
