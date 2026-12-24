#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CObjectVarTypes::CObjectVarTypes(void)
{
}

usnd::CObjectVarTypes::~CObjectVarTypes()
{
    for (iterator it = begin(); it != end(); it++)
        delete (*it).second;
}

CObjectVarTypes &usnd::CObjectVarTypes::fs_roGetInst(void)
{
    static CObjectVarTypes o_Inst;

    return o_Inst;
}

const CObjectVarType &usnd::CObjectVarTypes::f_roGetObjectVarType(const char *cz_Name)
{
    iterator it;

    it = find(cz_Name);
    if (it != end())
        return *(*it).second;

    CObjectVarType *po_Type = new CObjectVarType(cz_Name);

    return *(*insert(po_Type->f_czGetObjectTypeName(), po_Type).first).second;
}
