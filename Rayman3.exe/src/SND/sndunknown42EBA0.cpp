#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CUnknownEnumVarTypes::CUnknownEnumVarTypes(void)
{
}

usnd::CUnknownEnumVarTypes::~CUnknownEnumVarTypes()
{
    for (iterator it = begin(); it != end(); it++)
        delete (*it).second;
}

CUnknownEnumVarTypes &usnd::CUnknownEnumVarTypes::fs_roGetInst(void)
{
    static CUnknownEnumVarTypes o_Inst;

    return o_Inst;
}

const CUnknownEnumVarType &usnd::CUnknownEnumVarTypes::f_roGetEnumVarType(const char *cz_Name)
{
    iterator it;

    it = find(cz_Name);
    if (it != end())
        return *(*it).second;

    CUnknownEnumVarType *po_Type = new CUnknownEnumVarType(cz_Name);

    return *(*insert(po_Type->f_czGetEnumName(), po_Type).first).second;
}
