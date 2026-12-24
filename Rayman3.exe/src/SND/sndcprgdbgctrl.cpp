#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CPrgDbgCtrl::CPrgDbgCtrl(void) : m_poInterf(&CDefPrgDbgInterf::fs_roGetInst())
{
}

CPrgDbgCtrl &usnd::CPrgDbgCtrl::fs_roGetInst(void)
{
    static CPrgDbgCtrl o_Inst;

    return o_Inst;
}

CPrgDbgInterf &usnd::CPrgDbgCtrl::f_roGetInterf(void)
{
    return *m_poInterf;
}
