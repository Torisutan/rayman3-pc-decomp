#include "SND/sndclink.hpp"

using namespace usnd;

unsigned char CLinkMicro::mfn_bApplyPositionAndVelocity(void)
{
    struct _stVector stPos;
    struct _stVector stVelocity;
    struct _stVector stNormal;
    struct _stVector stTangent;
    unsigned char b_Answer = 0;

    if (mrstIMicro->pfnPosition(ms32MicroId, &stPos))
    {
        V3Ds o_Pos(stPos.f32x, stPos.f32y, stPos.f32z);

        mroMicro->fv_vSetPos(o_Pos.fX, o_Pos.fY, o_Pos.fZ);
        b_Answer = 1;
    }
    if (mrstIMicro->pfnVelocity(ms32MicroId, &stVelocity))
    {
        V3Ds o_Speed(stVelocity.f32x, stVelocity.f32y, stVelocity.f32z);

        mroMicro->fv_vSetSpeed(o_Speed.fX, o_Speed.fY, o_Speed.fZ);
    }
    if (mrstIMicro->pfnNormal(ms32MicroId, &stNormal) && mrstIMicro->pfnTangent(ms32MicroId, &stTangent))
    {
        V3Ds o_Front(stNormal.f32x, stNormal.f32y, stNormal.f32z);
        V3Ds o_Tangent(stTangent.f32x, stTangent.f32y, stTangent.f32z);
        V3Ds o_Top(o_Tangent.fY * o_Front.fZ - o_Tangent.fZ * o_Front.fY,
            o_Tangent.fX * o_Front.fZ - o_Tangent.fZ * o_Front.fX,
            o_Tangent.fX * o_Front.fY - o_Tangent.fY * o_Front.fX);

        mroMicro->fv_vSetOrientation(o_Front.fX, o_Front.fY, o_Front.fZ, o_Top.fX, o_Top.fY, o_Top.fZ);
    }
    return b_Answer;
}
