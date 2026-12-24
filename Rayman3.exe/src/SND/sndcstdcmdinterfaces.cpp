#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CStdCmdInterfaces::~CStdCmdInterfaces()
{
}

CStdCmdInterfaces &usnd::CStdCmdInterfaces::fs_roGetInst(void)
{
    static CStdCmdInterfaces s_oInst;

    return s_oInst;
}

CCmdInterface *usnd::CStdCmdInterfaces::f_poGetInterface(const char *sz_Name)
{
    CStdInterfaceMap::iterator it = m_oInterfaces.find(sz_Name);

    return it == m_oInterfaces.end() ? 0 : &(*it).second;
}

void usnd::CStdCmdInterfaces::FUN_00421920(const CCmdInterface &ro_Interface)
{
    m_oInterfaces.insert(CStdInterfaceMap::V(ro_Interface.m_czInterfaceName, ro_Interface));
}
