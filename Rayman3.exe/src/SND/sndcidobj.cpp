#include "SND/sndresdata.hpp"

using namespace usnd;

void usnd::CIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CUUID o_Id;

    o_Id.f_vReadFromFlow(ro_Flow);
    fv_vSetId(o_Id);
}

void usnd::CIdObj::fv_vSetId(const CUUID &ro_Id)
{
    m_oId = ro_Id;
}
