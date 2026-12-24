#include "SND/sndresdata.hpp"

using namespace usnd;

usnd::CRTTIClass::CRTTIClass(void)
{
}

usnd::CRTTIClass::~CRTTIClass()
{
}

const CClassInfo &usnd::CRTTIClass::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}
