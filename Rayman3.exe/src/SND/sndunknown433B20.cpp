#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CUnknownEnumVarType::CUnknownEnumVarType(const char *cz_EnumName) : CSndVarType(eEnumVar, "Enum"), m_oEnumName(cz_EnumName)
{
}

CVar *usnd::CUnknownEnumVarType::fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const
{
    CUnknownEnumVar *po_Var = new CUnknownEnumVar(sz_Name);

    po_Var->m_poType = this;
    if (po_Data)
        po_Var->f_vSetValue(((const CUnknownEnumVarData *)po_Data)->f_uwGetValue());
    return po_Var;
}

CVarData *usnd::CUnknownEnumVarType::fv_poCreateVarData(void) const
{
    return new CUnknownEnumVarData(this);
}

void usnd::CUnknownEnumVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);
}

void usnd::CUnknownEnumVarType::fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const
{
}

void usnd::CUnknownEnumVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
{
}

void usnd::CUnknownEnumVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteToFlow(ro_Flow);

    unsigned int uiSize = m_oEnumName.size();

    WriteToFlow(ro_Flow, uiSize);
    if (uiSize)
        ro_Flow.fv_uiWrite(m_oEnumName.c_str(), uiSize, 1);
}
