#include "SND/sndcresobjstate.hpp"

using namespace usnd;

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
