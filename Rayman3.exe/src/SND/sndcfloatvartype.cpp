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

CVarData *usnd::CFloatVarType::fv_poCreateVarData(void) const
{
    TTypedVarData<float> *po_Data = new TTypedVarData<float>(this);

    po_Data->f_vSetValue(0.0f);
    return po_Data;
}
