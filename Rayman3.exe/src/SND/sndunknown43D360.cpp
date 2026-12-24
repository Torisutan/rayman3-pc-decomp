#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CUnknownEnumVar::CUnknownEnumVar(const char *sz_Name) : CVar(sz_Name)
{
}

void usnd::CUnknownEnumVar::f_vSetValue(unsigned short uwValue)
{
    m_uwValue = uwValue;
}

usnd::CUnknownEnumVarData::CUnknownEnumVarData(const CSndVarType *po_Type) : CVarData(po_Type)
{
}

unsigned short usnd::CUnknownEnumVarData::f_uwGetValue(void) const
{
    return m_uwValue;
}
