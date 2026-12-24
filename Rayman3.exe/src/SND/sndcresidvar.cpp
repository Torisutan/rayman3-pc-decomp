#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CResIdVarData::CResIdVarData(const CSndVarType *po_Type) : CVarData(po_Type)
{
}

const CUUID &usnd::CResIdVarData::f_oGetValue(void) const
{
    return m_oValue;
}

usnd::CResIdVar::CResIdVar(const char *sz_Name) : CVar(sz_Name)
{
}

const CUUID &usnd::CResIdVar::f_roGetValue(void) const
{
    return m_oValue;
}

void usnd::CResIdVar::f_vSetValue(const CUUID &ro_Value)
{
    m_oValue = ro_Value;
}
