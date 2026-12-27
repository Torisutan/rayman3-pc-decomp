#include "SND/slist.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CStdCmdInterfaces::CStdCmdInterfaces(void)
{
    {
        CCmdInterface o_Interface = "Playable";

        o_Interface.f_vAddCommand(0, "void Play()", false);
        o_Interface.f_vAddCommand(1, "void Stop()", false);
        o_Interface.f_vAddCommand(2, "void Pause()", false);
        o_Interface.f_vAddCommand(3, "void Resume()", false);
        o_Interface.f_vAddCommand(4, "void vIsPlaying(out bool rbIsPlaying)", false);
        FUN_00421920(o_Interface);
    }
    {
        CCmdInterface o_Interface = "EventTarget";

        o_Interface.f_vAddCommand(5, "void SendEvent(string)", false);
        FUN_00421920(o_Interface);
    }
    {
        CCmdInterface o_Interface = "Res2D";

        o_Interface.f_vAddCommand(6, "void SetVolume(float)", false);
        o_Interface.f_vAddCommand(7, "float GetVolume()", false);
        o_Interface.f_vAddCommand(8, "int GetVolumeModifier()", false);
        o_Interface.f_vAddCommand(9, "void ReleaseVolumeModifier(int)", false);
        o_Interface.f_vAddCommand(10, "void SetVolumeEx(int,float)", false);
        o_Interface.f_vAddCommand(11, "float GetVolumeEx(int)", false);
        o_Interface.f_vAddCommand(12, "void SetPitch(float)", false);
        o_Interface.f_vAddCommand(13, "float GetPitch()", false);
        o_Interface.f_vAddCommand(14, "int GetPitchModifier()", false);
        o_Interface.f_vAddCommand(15, "void ReleasePitchModifier(int)", false);
        o_Interface.f_vAddCommand(16, "void SetPitchEx(int,float)", false);
        o_Interface.f_vAddCommand(17, "float GetPitchEx(int)", false);
        o_Interface.f_vAddCommand(18, "void SetPan(float)", false);
        o_Interface.f_vAddCommand(19, "float fGetPan()", false);
        o_Interface.f_vAddCommand(22, "void vSet2DParams(float,float,float,float)", false);
        o_Interface.f_vAddCommand(23, "void vCommitDeferredSettings()", false);
        FUN_00421920(o_Interface);
    }
    {
        CCmdInterface o_Interface = "Res3D";

        o_Interface.f_vAddCommand(24, "void SetPosition(float,float,float)", false);
        o_Interface.f_vAddCommand(25, "void GetPosition(out float, out float, out float)", false);
        o_Interface.f_vAddCommand(26, "void SetSpeed(float,float,float)", false);
        o_Interface.f_vAddCommand(27, "void GetSpeed(out float, out float, out float)", false);
        o_Interface.f_vAddCommand(28, "void SetOrientation(float,float,float,float,float,float)", false);
        o_Interface.f_vAddCommand(29, "void GetOrientation(out float,out float,out float,out float,out float,out float)", false);
        FUN_00421920(o_Interface);
    }
}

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
