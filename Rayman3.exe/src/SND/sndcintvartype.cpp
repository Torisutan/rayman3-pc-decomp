#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CIntVarType::CIntVarType(void) : TBaseVarType<int>(eInt, "Int")
{
}

CIntVarType &usnd::CIntVarType::fs_roGetInst(void)
{
    static CIntVarType o_IntVarType;

    return o_IntVarType;
}
