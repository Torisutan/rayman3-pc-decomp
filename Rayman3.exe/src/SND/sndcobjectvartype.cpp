#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CObjectVarType::CObjectVarType(const char *cz_ObjectTypeName) : CSndVarType(eObjVar, "Object"), m_oObjectTypeName(cz_ObjectTypeName)
{
}

const char *usnd::CObjectVarType::f_czGetObjectTypeName(void) const
{
    return m_oObjectTypeName.c_str();
}

CVarData *usnd::CObjectVarType::fv_poCreateVarData(void) const
{
    return new CObjectVarData(this);
}

void usnd::CObjectVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);
    ((const CObjectVarData &)ro_Data).m_oId.f_vWriteToFlow(ro_Flow);
}

void usnd::CObjectVarType::fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const
{
    ((CObjectVarData &)ro_Data).m_oId.f_vReadFromFlow(ro_Flow);
}

CVar *usnd::CObjectVarType::fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const
{
    CObjectVar *po_Var = new CObjectVar(sz_Name);

    po_Var->m_poType = this;
    if (po_Data)
    {
        CResData *po_ResData = (CResData *)CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(((const CObjectVarData *)po_Data)->m_oId);

        if (po_ResData)
            po_Var->m_poValue = po_ResData->fv_poCreateResObj();
    }
    return po_Var;
}

void usnd::CObjectVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
{
    CResObj *const &rpo_Value = ((const CObjectVar &)ro_Var).m_poValue;

    if (rpo_Value == NULL)
        WriteToFlow(ro_Flow, DAT_005d07fc);
    else
    {
        CResData &ro_Data = rpo_Value->f_roGetResData();

        WriteToFlow(ro_Flow, ro_Data.m_oId);
    }
    WriteToFlow(ro_Flow, (unsigned int)&rpo_Value);
}

void usnd::CObjectVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteToFlow(ro_Flow);

    unsigned int uiSize = m_oObjectTypeName.size();

    WriteToFlow(ro_Flow, uiSize);
    if (uiSize)
        ro_Flow.fv_uiWrite(m_oObjectTypeName.c_str(), uiSize, 1);
}
