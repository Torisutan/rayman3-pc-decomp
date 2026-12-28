#include "SND/sndresdata.hpp"

using namespace usnd;

CUnknownResTarget *usnd::CResData::ms_poResObjCreationNotifTarget = NULL;

CClassInfo usnd::CResData::ms_oClassInfo("CResData", sizeof(CResData), 2, &CRefIdObj::ms_oClassInfo, 0, 0);

const CClassInfo &usnd::CResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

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

void usnd::CResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CRefIdObj::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, fv_roGetClassInfo().m_uiVersion);
}
