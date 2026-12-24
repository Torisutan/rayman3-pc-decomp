#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CMicrophone::CMicrophone(void)
{
}

usnd::CMicrophone::~CMicrophone()
{
}

void usnd::CMicrophone::fv_vSetPos(float f_X, float f_Y, float f_Z)
{
    m_o3DParams.m_oPos.f_vSet(f_X, f_Y, f_Z);
    for (sset<CMicrophoneNotifTarget *>::iterator it = m_oNotifTargets.begin(); it != m_oNotifTargets.end(); it++)
        (*it)->fv_vPosChanged(*this);
}

void usnd::CMicrophone::fv_vSetSpeed(float f_X, float f_Y, float f_Z)
{
    m_o3DParams.m_oSpeed.f_vSet(f_X, f_Y, f_Z);
    for (sset<CMicrophoneNotifTarget *>::iterator it = m_oNotifTargets.begin(); it != m_oNotifTargets.end(); it++)
        (*it)->fv_vSpeedChanged(*this);
}

void usnd::CMicrophone::fv_vSetOrientation(float f_FrontX, float f_FrontY, float f_FrontZ, float f_TopX, float f_TopY, float f_TopZ)
{
    m_o3DParams.f_vSetDir(V3Ds(f_FrontX, f_FrontY, f_FrontZ), V3Ds(f_TopX, f_TopY, f_TopZ));
    for (sset<CMicrophoneNotifTarget *>::iterator it = m_oNotifTargets.begin(); it != m_oNotifTargets.end(); it++)
        (*it)->fv_vOrientationChanged(*this);
}
