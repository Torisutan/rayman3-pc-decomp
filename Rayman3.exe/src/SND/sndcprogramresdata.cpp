#include "SND/sndrestype.hpp"
#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

CClassInfo usnd::CProgramResData::ms_oClassInfo("CProgramResData", sizeof(CProgramResData), 9, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CProgramResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}
