#include "SND/sndrestype.hpp"

using namespace usnd;

CProgramResType &usnd::CProgramResType::fs_roGetInst(void)
{
    static CProgramResType o_Inst;

    return o_Inst;
}
