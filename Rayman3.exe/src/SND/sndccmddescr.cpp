#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CCmdDescr::CCmdDescr(unsigned int uiId, const char *sz_Declaration, bool bUnknown)
    : m_uiId(uiId), m_szDeclaration(sz_Declaration), m_bUnknown8(bUnknown)
{
}

usnd::CCmdDescr::CCmdDescr(const CCmdDescr &ro_Command)
    : m_uiId(ro_Command.m_uiId), m_szDeclaration(ro_Command.m_szDeclaration), m_bUnknown8(ro_Command.m_bUnknown8)
{
}
