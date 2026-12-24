#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CWavResData::ms_oClassInfo("CWavResData", sizeof(CWavResData), 3, &CResData::ms_oClassInfo, 0, 0);

const CClassInfo &usnd::CWavResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}
