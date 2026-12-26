#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CObjectVarData::CObjectVarData(const CSndVarType *po_Type) : CVarData(po_Type), m_oId(CUUID::ms_NULL)
{
}
