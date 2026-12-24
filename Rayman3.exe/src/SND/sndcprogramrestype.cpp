#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CProgramResType::CProgramResType(void) : CResType("CProgramResData", "Program")
{
    CCmdInterface *po_Interface;

    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("EventTarget");
    m_oInterface.f_vInsertInterface(*po_Interface);
    m_oInterface.f_vAddCommand(1004, "int iSetTimer(int,tdpfnVoidHandler)", false);
    m_oInterface.f_vAddCommand(1005, "void KillTimer(int)", false);
    m_b2D = true;
    m_b3D = false;
    m_bPlayable = true;
}

CProgramResType &usnd::CProgramResType::fs_roGetInst(void)
{
    static CProgramResType o_Inst;

    return o_Inst;
}
