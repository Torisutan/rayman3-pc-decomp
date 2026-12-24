#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

void usnd::CCmdInterface::f_vAddCommand(unsigned int uiId, const char *sz_Declaration, bool bUnknown)
{
    CCmdDescr o_Command(uiId, sz_Declaration, bUnknown);

    FUN_00420b90(o_Command);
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
