#include "SND/sndvar.hpp"

using namespace usnd;

CStringVarType &usnd::CStringVarType::fs_roGetInst(void)
{
    static CStringVarType o_StringVarType;

    return o_StringVarType;
}
