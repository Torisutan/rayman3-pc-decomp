#include "SND/sndresdata.hpp"

using namespace usnd;

CClassInfo usnd::CIdObj::ms_oClassInfo("CIdObj", sizeof(CIdObj), 1, &CRTTIClass::ms_oClassInfo, 0, 0);

const CClassInfo &usnd::CIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

usnd::CIdObj::CIdObj(void)
{
    m_oId.f_vGenerate();
}

const CClassInfo &usnd::CIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

void usnd::CIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CUUID o_Id;

    o_Id.f_vReadFromFlow(ro_Flow);
    fv_vSetId(o_Id);
}

void usnd::CIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    m_oId.f_vWriteToFlow(ro_Flow);
}

void usnd::CIdObj::fv_vSetId(const CUUID &ro_Id)
{
    m_oId = ro_Id;
}
