#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CCharVarType::CCharVarType(void) : TBaseVarType<char>(eChar, "Char")
{
}

CCharVarType &usnd::CCharVarType::fs_roGetInst(void)
{
    static CCharVarType o_CharVarType;

    return o_CharVarType;
}
