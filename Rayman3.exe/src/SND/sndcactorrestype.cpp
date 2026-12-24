#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CActorResType::CActorResType(void) : CResType("CActorResData", "Actor")
{
    CCmdInterface *po_Interface;

    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("EventTarget");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res3D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    m_oInterface.f_vAddCommand(1100, "void SetRolloff(float,float,float)", false);
    m_oInterface.f_vAddCommand(1101, "void Kill()", false);
    m_b2D = true;
    m_b3D = true;
    m_bPlayable = true;
}

CActorResType &usnd::CActorResType::fs_roGetInst(void)
{
    static CActorResType o_Inst;

    return o_Inst;
}
