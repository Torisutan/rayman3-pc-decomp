#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CEventResData::CEventResData(void) : m_fCoeffA(1.0f), m_fCoeffB(1.0f), m_fCoeffC(1.0f), m_fCoeffD(1.0f), m_eEventType(EPLAYEVENT)
{
}

const CClassInfo &usnd::CEventResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

CResType &usnd::CEventResData::fv_roGetResType(void)
{
    return CEventResType::fs_roGetInst();
}
