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

CVarData *usnd::CBoolVarType::fv_poCreateVarData(void) const
{
    TTypedVarData<bool> *po_Data = new TTypedVarData<bool>(this);

    po_Data->f_vSetValue(false);
    return po_Data;
}
