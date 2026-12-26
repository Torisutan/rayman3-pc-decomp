#include "SND/sndclink.hpp"

using namespace usnd;

bool  usnd::CMicroManager::ms_bPanOn = true;
bool  usnd::CMicroManager::ms_bDopplerOn = true;
bool  usnd::CMicroManager::ms_bVolOn = true;
float usnd::CMicroManager::ms_fSoundSpeed = 331.6f;

usnd::CMicroManager::CMicroManager(void)
{
}

usnd::CMicroManager::~CMicroManager()
{
}

CMicroManager &usnd::CMicroManager::fs_roGetInst(void)
{
    static CMicroManager o_Inst;

    return o_Inst;
}

void usnd::CMicroManager::fv_vConvertParams3Dto2D(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff)
{
    if (m_oMicrophones.m_oMicrophones.size() == 0)
    {
        ro_2D.m_fPan = 0.5f;
        ro_2D.m_fVol = 0.0f;
        ro_2D.m_fPitch = 1.0f;
        ro_2D.m_fSpace = 0.5f;
        return;
    }
    if (m_oMicrophones.m_oMicrophones.size() == 1)
    {
        f_vConvertParams3Dto2DFor1Micro(ro_2D, ro_3D, ro_Rolloff, **m_oMicrophones.m_oMicrophones.begin());
        return;
    }

    float f_Volume = -100.0f;
    float f_Sum = 0.0f;
    float f_Pan = 0.0f;
    float f_Space = 0.0f;
    float f_Pitch = 0.0f;

    for (sset<CMicrophone *>::iterator it = m_oMicrophones.m_oMicrophones.begin(); it != m_oMicrophones.m_oMicrophones.end(); it++)
    {
        f_vConvertParams3Dto2DFor1Micro(ro_2D, ro_3D, ro_Rolloff, **it);
        if (f_Volume < ro_2D.m_fVol)
            f_Volume = ro_2D.m_fVol;

        float f_Weight = exp(ro_2D.m_fVol);

        f_Sum += f_Weight;
        f_Pan += f_Weight * ro_2D.m_fPan;
        f_Space += f_Weight * ro_2D.m_fSpace;
        f_Pitch += f_Weight * ro_2D.m_fPitch;
    }
    if (f_Sum != 0.0f)
    {
        float f_Inverse = 1.0f / f_Sum;

        ro_2D.m_fPan = f_Pan * f_Inverse;
        ro_2D.m_fSpace = f_Space * f_Inverse;
        ro_2D.m_fPitch = f_Pitch * f_Inverse;
    }
    else
    {
        ro_2D.m_fVol = -100.0f;
        ro_2D.m_fPan = 0.5f;
        ro_2D.m_fPitch = 1.0f;
        ro_2D.m_fSpace = 0.5f;
    }
    ro_2D.m_fVol = f_Volume;
}

unsigned int usnd::CMicroManager::fv_uiGetNbMicrophones(void)
{
    return m_oMicrophones.m_oMicrophones.size();
}

void usnd::CMicroManager::f_vConvertParams3Dto2DFor1Micro(C2DParams &ro_2D, const C3DParam &ro_3D, CRolloffParam &ro_Rolloff, CMicrophone &ro_Micro)
{
    float f_Volume = 0.0f;
    float f_Pan = 0.5f;
    float f_Space = 0.5f;
    float f_Pitch = 1.0f;

    if (ms_bPanOn)
    {
        f_Pan = ro_Micro.f_fGetObjectPan(ro_3D.m_oPos);
        f_Space = ro_Micro.f_fGetObjectSpace(ro_3D.m_oPos);
    }
    if (ms_bDopplerOn)
        f_Pitch = FUN_004156f0(&ro_Micro, ro_3D);
    if (ms_bVolOn)
    {
        f_Volume = ro_Rolloff.f_fGetVolumeFromDistance(ro_3D.m_oPos.f_fDistance(ro_Micro.m_oPos));
    }
    ro_2D.m_fPan = f_Pan;
    ro_2D.m_fVol = f_Volume;
    ro_2D.m_fPitch = f_Pitch;
    ro_2D.m_fSpace = f_Space;
}

float usnd::CMicroManager::FUN_004156f0(const C3DParam *po_Micro, const C3DParam &ro_Object)
{
    V3Ds  o_Dir = ro_Object.m_oPos;
    float f_Distance;

    o_Dir -= po_Micro->m_oPos;
    f_Distance = sqrt(o_Dir.fX * o_Dir.fX + o_Dir.fY * o_Dir.fY + o_Dir.fZ * o_Dir.fZ);
    if (f_Distance == 0.0f)
        return 1.0f;
    float f_Speed = f_Distance * ms_fSoundSpeed;
    float f_Pitch = (f_Speed - o_Dir.f_fDot(po_Micro->m_oSpeed)) / (f_Speed - o_Dir.f_fDot(ro_Object.m_oSpeed));
    return f_Pitch;
}
