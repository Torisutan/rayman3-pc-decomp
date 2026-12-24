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

CClassInfo usnd::CRTTIClass::ms_oClassInfo("toto", 0, 0, 0, 0, 0);

const CClassInfo &usnd::CRTTIClass::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}
