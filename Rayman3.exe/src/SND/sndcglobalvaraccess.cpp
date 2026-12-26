#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CGlobalVarAccess::CGlobalVarAccess(void)
{
}

usnd::CGlobalVarAccess::~CGlobalVarAccess()
{
    for (CGlobalVarMap::iterator it = m_oVars.begin(); it != m_oVars.end(); it++)
        delete (*it).second;
}

CVar *usnd::CGlobalVarAccess::fv_poGetVar(const char *sz_Name)
{
    CGlobalVarMap::iterator it = m_oVars.find(sz_Name);

    if (it == m_oVars.end())
        return 0;
    return (*it).second;
}

CVar *usnd::CGlobalVarAccess::fv_poCreateVar(const char *sz_Name, const CSndVarType &ro_Type, const CVarData *po_Data)
{
    CVar *po_Var = ro_Type.fv_poCreateVar(sz_Name, po_Data);

    m_oVars.insert(CGlobalVarMap::V(po_Var->m_oName.c_str(), po_Var));
    return po_Var;
}

CGlobalVarAccess &usnd::CGlobalVarAccess::fs_roGetInst(void)
{
    static CGlobalVarAccess o_Inst;
    return o_Inst;
}

unsigned char usnd::CGlobalVarAccess::FUN_00411b20(const char *sz_Name)
{
    CVar *po_Var = fv_poGetVar(sz_Name);

    if (!po_Var)
        return false;
    m_oVars.erase(sz_Name);
    delete po_Var;
    return true;
}
