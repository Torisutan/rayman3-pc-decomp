#include "SND/sndclink.hpp"

using namespace usnd;

float usnd::C3DParam::ms_fPanWidth = 1.0f;

float usnd::C3DParam::f_fGetObjectPan(const V3Ds &ro_Pos) const
{
    V3Ds  o_Right = m_oDir.m_oFront.f_oCross(m_oDir.m_oTop);
    V3Ds  o_Dir = ro_Pos;
    float f_Distance;

    o_Dir -= m_oPos;
    f_Distance = o_Dir.f_fNorm();
    if (f_Distance == 0.0)
        return 0.5f;
    return (o_Right.f_fDot(o_Dir) / f_Distance * ms_fPanWidth + 1.0f) * 0.5f;
}

float usnd::C3DParam::f_fGetObjectSpace(const V3Ds &ro_Pos) const
{
    V3Ds  o_Dir = ro_Pos;
    float f_Distance;

    o_Dir -= m_oPos;
    f_Distance = sqrt(o_Dir.fX * o_Dir.fX + o_Dir.fY * o_Dir.fY + o_Dir.fZ * o_Dir.fZ);
    if (f_Distance == 0.0)
        return 0.5f;
    f_Distance = (o_Dir.f_fDot(m_oDir.m_oFront) / f_Distance + 1.0f) * 0.5f;
    return f_Distance;
}

void usnd::C3DDirection::operator=(const C3DDirection &ro_Dir)
{
    m_oFront = ro_Dir.m_oFront;
    m_oTop = ro_Dir.m_oTop;
}
