#include "SND/sndcresobjstate.hpp"

using namespace usnd;

usnd::CResObjStatePool::~CResObjStatePool()
{
    CResObjState *po_State = m_poFirst;

    while (po_State)
    {
        CResObjState *po_Old = po_State;

        po_State = po_State->m_poNext;
        delete po_Old;
    }
    m_poFirst = 0;
}

CResObjStatePool &usnd::CResObjStatePool::fs_roGetInst(void)
{
    static CResObjStatePool so_Inst;

    return so_Inst;
}

CResObjState *usnd::CResObjStatePool::f_poGetAState(void)
{
    if (m_poFirst)
    {
        CResObjState *po_State = m_poFirst;

        m_poFirst = po_State->m_poNext;
        po_State->m_poNext = 0;
        return po_State;
    }
    return new CResObjState;
}

void usnd::CResObjStatePool::f_vSalvageState(CResObjState *po_State)
{
    po_State->m_poNext = m_poFirst;
    m_poFirst = po_State;
}
