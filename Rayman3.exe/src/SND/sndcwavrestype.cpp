#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CWavResType::CWavResType(void) : CResType("CPCWavResData", "Wave")
{
    CCmdInterface *po_Interface;

    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    m_oInterface.f_vAddCommand(1002, "void DoTransition(Wave)", false);
    m_oInterface.f_vAddCommand(1003, "void SetEndNotif(tdpfnVoidHandler)", false);
    m_oInterface.f_vAddCommand(1014, "void SetSyncEndNotif(tdpfnVoidHandler)", false);
    m_oInterface.f_vAddCommand(1004, "void GotoMarker(string)", false);
    m_oInterface.f_vAddCommand(1005, "void GotoStart()", false);
    m_oInterface.f_vAddCommand(1006, "void SetNextNamedTransMarker(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1007, "void SetNextTransMarker(tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1008, "void SetNamedTransMarkers(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1009, "void SetAllTransMarkers(tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1010, "void SetNextNamedSyncMarker(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1011, "void SetNextSyncMarker(tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1012, "void SetNamedSyncMarkers(string, tdpfnStringHandler)", false);
    m_oInterface.f_vAddCommand(1013, "void SetAllSyncMarkers(tdpfnStringHandler)", false);
    m_b2D = true;
    m_b3D = false;
    m_bPlayable = true;
}

CWavResType &usnd::CWavResType::fs_roGetInst(void)
{
    static CWavResType o_Inst;

    return o_Inst;
}
