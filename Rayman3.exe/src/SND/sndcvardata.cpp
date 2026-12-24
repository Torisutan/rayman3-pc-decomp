#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CVarData::CVarData(const CSndVarType *po_Type) : m_poType(po_Type)
{
}

usnd::CVarData::~CVarData()
{
}

void usnd::CVarData::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    m_poType->fv_vWriteVarDataToFlow(*this, ro_Flow);
}

void usnd::CVarData::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    m_poType->fv_vReadVarDataFromFlow(*this, ro_Flow);
}
