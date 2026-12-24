#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

void usnd::CCmdInterface::FUN_00420c40(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (!ro_Command.f_bGetUnknown10())
            ro_List.push_back(&ro_Command);
    }
}

void usnd::CCmdInterface::FUN_00420cc0(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (ro_Command.f_bGetUnknown10())
            ro_List.push_back(&ro_Command);
    }
}
