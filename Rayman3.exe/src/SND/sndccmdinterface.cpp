#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CCmdInterface::CCmdInterface(const char *sz_Name) : m_czInterfaceName(sz_Name)
{
}

void usnd::CCmdInterface::f_vAddCommand(unsigned int uiId, const char *sz_Declaration, bool bUnknown)
{
    CCmdDescr o_Command(uiId, sz_Declaration, bUnknown);

    FUN_00420b90(o_Command);
}

void usnd::CCmdInterface::f_vInsertInterface(const CCmdInterface &ro_Interface)
{
    CCmdDescrList o_List;

    ro_Interface.FUN_00420c40(o_List);
    ro_Interface.FUN_00420cc0(o_List);
    for (CCmdDescrList::iterator it = o_List.begin(); it != o_List.end(); it++)
        FUN_00420b90(**it);
    m_oInterfaces[ro_Interface.m_czInterfaceName] = &ro_Interface;
    CCmdInterfacePtrMap::iterator itSub;

    for (itSub = ro_Interface.m_oInterfaces.begin(); itSub != ro_Interface.m_oInterfaces.end(); itSub++)
    {
        const CCmdInterface *po_Interface = (*itSub).second;

        m_oSubInterfaces[po_Interface->m_czInterfaceName] = po_Interface;
    }
}

void usnd::CCmdInterface::FUN_00420b90(const CCmdDescr &ro_Command)
{
    m_oCommands.insert(CCmdDescrMap::V(ro_Command.f_uiGetId(), ro_Command));
}

void usnd::CCmdInterface::FUN_00420c40(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (!ro_Command.f_bGetUnknown8())
            ro_List.push_back(&ro_Command);
    }
}

void usnd::CCmdInterface::FUN_00420cc0(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (ro_Command.f_bGetUnknown8())
            ro_List.push_back(&ro_Command);
    }
}
