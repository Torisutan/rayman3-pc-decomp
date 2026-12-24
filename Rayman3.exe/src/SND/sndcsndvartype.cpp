#include "SND/sndvar.hpp"

using namespace usnd;

CSndVarType::tdeType usnd::CSndVarType::f_eGetType(void) const
{
    return m_eType;
}

usnd::CSndVarType::CSndVarType(tdeType eType, const char *sz_Name) : m_eType(eType), m_szName(sz_Name)
{
}

void usnd::CSndVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    fv_vWriteToFlow(ro_Flow);
}

void usnd::CSndVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, (unsigned int)m_eType);
}
