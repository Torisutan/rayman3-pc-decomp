#include "SND/sndresdata.hpp"

using namespace usnd;

usnd::CResObj::CResObj(CResData &ro_ResData, CResType &ro_ResType) : m_roResType(ro_ResType), m_roResData(ro_ResData)
{
}

usnd::CResObj::~CResObj()
{
}
