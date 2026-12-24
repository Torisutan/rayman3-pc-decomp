#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

CVarData *usnd::CVarFactory::f_poReadVarDataFromFlow(CSrcFlow &ro_Flow)
{
    CVarData *po_Data = f_poReadVarTypeFromFlow(ro_Flow)->fv_poCreateVarData();

    po_Data->f_vReadFromFlow(ro_Flow);
    return po_Data;
}

CVarFactory &usnd::CVarFactory::fs_roGetInst(void)
{
    static CVarFactory o_Inst;
    return o_Inst;
}

const CSndVarType *usnd::CVarFactory::f_poReadVarTypeFromFlow(CSrcFlow &ro_Flow)
{
    sstring o_Name;
    unsigned int uiType;
    unsigned int uiBaseType;

    ReadFromFlow(ro_Flow, uiType);
    switch (uiType)
    {
    case CSndVarType::eBaseType:
        ReadFromFlow(ro_Flow, uiBaseType);
        switch (uiBaseType)
        {
        case CBaseVarType::eInt:
            return &CIntVarType::fs_roGetInst();
        case CBaseVarType::eFloat:
            return &CFloatVarType::fs_roGetInst();
        case CBaseVarType::eString:
            return &CStringVarType::fs_roGetInst();
        case CBaseVarType::eBool:
            return &CBoolVarType::fs_roGetInst();
        case CBaseVarType::eChar:
            return &CCharVarType::fs_roGetInst();
        }
        break;
    case CSndVarType::eObjVar:
        ReadFromFlow(ro_Flow, o_Name);
        return &CObjectVarTypes::fs_roGetInst().f_roGetObjectVarType(o_Name.c_str());
    case CSndVarType::eResIdVar:
        return &CResIdVarType::fs_roGetInst();
    case CSndVarType::eEnumVar:
        {
            sstring o_EnumName;

            ReadFromFlow(ro_Flow, o_EnumName);
            return &CUnknownEnumVarTypes::fs_roGetInst().f_roGetEnumVarType(o_EnumName.c_str());
        }
    }
    return NULL;
}
