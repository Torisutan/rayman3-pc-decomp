#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CEventResObj::CEventResObj(CResData &ro_ResData) : CResObj(ro_ResData, CEventResType::fs_roGetInst())
{
}

usnd::CEventResType::CEventResType(void) : CResType("CEventResData", "Event")
{
    m_b2D = false;
    m_b3D = false;
    m_bPlayable = false;
    m_oInterface.f_vAddCommand(0, "void Trigger()", false);
}

CEventResType &usnd::CEventResType::fs_roGetInst(void)
{
    static CEventResType o_Inst;

    return o_Inst;
}
