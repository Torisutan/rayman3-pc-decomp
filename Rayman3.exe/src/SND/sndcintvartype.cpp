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

CVarData *usnd::CIntVarType::fv_poCreateVarData(void) const
{
    TTypedVarData<int> *po_Data = new TTypedVarData<int>(this);

    po_Data->f_vSetValue(0);
    return po_Data;
}
