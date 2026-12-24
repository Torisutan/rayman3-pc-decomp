#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CStringVarType::CStringVarType(void) : TBaseVarType<sstring>(eString, "String")
{
}

CStringVarType &usnd::CStringVarType::fs_roGetInst(void)
{
    static CStringVarType o_StringVarType;

    return o_StringVarType;
}

CVarData *usnd::CStringVarType::fv_poCreateVarData(void) const
{
    TTypedVarData<sstring> *po_Data = new TTypedVarData<sstring>(this);

    po_Data->f_vSetValue("");
    return po_Data;
}
