#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CResIdVarType::CResIdVarType(void) : CSndVarType(eResIdVar, "ResId")
{
}

CVarData *usnd::CResIdVarType::fv_poCreateVarData(void) const
{
    return new CResIdVarData(this);
}

void usnd::CResIdVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);
}

void usnd::CResIdVarType::fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const
{
}

CVar *usnd::CResIdVarType::fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const
{
    CResIdVar *po_Var = new CResIdVar(sz_Name);

    po_Var->m_poType = this;
    if (po_Data)
        po_Var->f_vSetValue(((const CResIdVarData *)po_Data)->f_oGetValue());
    return po_Var;
}

void usnd::CResIdVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, ((const CResIdVar &)ro_Var).f_roGetValue());
}

CResIdVarType &usnd::CResIdVarType::fs_roGetInst(void)
{
    static CResIdVarType o_Inst;

    return o_Inst;
}
