#include "SND/sndvar.hpp"

using namespace usnd;

void usnd::CBaseVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    fv_vWriteToFlow(ro_Flow);
}

void usnd::CBaseVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, (unsigned int)m_eBaseType);
}
