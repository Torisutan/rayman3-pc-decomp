#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CBoolVarType::CBoolVarType(void) : TBaseVarType<bool>(eBool, "Bool")
{
}

CBoolVarType &usnd::CBoolVarType::fs_roGetInst(void)
{
    static CBoolVarType o_BoolVarType;

    return o_BoolVarType;
}
