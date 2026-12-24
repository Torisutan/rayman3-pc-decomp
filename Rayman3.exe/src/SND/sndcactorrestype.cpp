#include "SND/sndrestype.hpp"

using namespace usnd;

CActorResType &usnd::CActorResType::fs_roGetInst(void)
{
    static CActorResType o_Inst;

    return o_Inst;
}
