#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CEventResObj::CEventResObj(CResData &ro_ResData) : CResObj(ro_ResData, CEventResType::fs_roGetInst())
{
}

CEventResType &usnd::CEventResType::fs_roGetInst(void)
{
    static CEventResType o_Inst;

    return o_Inst;
}
