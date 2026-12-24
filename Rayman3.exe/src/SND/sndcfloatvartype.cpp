#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CFloatVarType::CFloatVarType(void) : TBaseVarType<float>(eFloat, "Float")
{
}

CFloatVarType &usnd::CFloatVarType::fs_roGetInst(void)
{
    static CFloatVarType o_FloatVarType;

    return o_FloatVarType;
}
