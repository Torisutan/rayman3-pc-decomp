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

CVarData *usnd::CCharVarType::fv_poCreateVarData(void) const
{
    TTypedVarData<char> *po_Data = new TTypedVarData<char>(this);

    po_Data->f_vSetValue('x');
    return po_Data;
}
