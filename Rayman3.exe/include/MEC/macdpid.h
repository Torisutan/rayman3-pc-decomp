#ifndef __MEC_MACDPID_H__
#define __MEC_MACDPID_H__

#include "MTH/MTH3d.h"

struct stMACDPID {
    float m_xData0;
    struct MTH3D_tdstVector_ m_stData1;
    struct MTH3D_tdstVector_ m_stData2;
    struct MTH3D_tdstVector_ m_stData3;
    float m_xData3;
    float m_xData4;
    float m_xData5;
    struct {
        float m_xAngle;
        struct MTH3D_tdstVector_ m_stAxis;
    } m_stData6;
    struct {
        float m_xAngle;
        struct MTH3D_tdstVector_ m_stAxis;
    } m_stData7;
    char m_cData8;
    unsigned short m_uwData9;
    struct MTH3D_tdstVector_ m_stData10;
    float m_xData11;
    struct MTH3D_tdstVector_ m_stData12;
    float m_xData13;
    unsigned char m_bData14;
};

#define M_p_stMACDPIDGetMovePos(_p_stMACDPID)							(&(_p_stMACDPID)->m_stData2)
#define M_p_stMACDPIDGetPosReferencePoint(_p_stMACDPID)					(&(_p_stMACDPID)->m_stData10)
#define M_p_stMACDPIDGetRefAxisZ(_p_stMACDPID)							(&(_p_stMACDPID)->m_stData12)
#define M_p_stMACDPIDGetTarget(_p_stMACDPID)							(&(_p_stMACDPID)->m_stData1)
#define M_uwMACDPIDGetFlags(_p_stMACDPID)								((_p_stMACDPID)->m_uwData9)
#define M_xMACDPIDGetAngularDecreaseSpeed(_p_stMACDPID)					((_p_stMACDPID)->m_stData7.m_stAxis.xZ)
#define M_xMACDPIDGetAngularIncreaseSpeed(_p_stMACDPID)					((_p_stMACDPID)->m_stData7.m_stAxis.xY)
#define M_xMACDPIDGetAngularSpeed(_p_stMACDPID)							((_p_stMACDPID)->m_stData7.m_stAxis.xX)
#define M_xMACDPIDGetCutAngleFactorPos(_p_stMACDPID)					((_p_stMACDPID)->m_xData11)
#define M_xMACDPIDGetCutAngleFactorTgt(_p_stMACDPID)					((_p_stMACDPID)->m_xData13)
#define M_xMACDPIDGetImpetus(_p_stMACDPID) ((_p_stMACDPID)->m_xData0)
#define M_xMACDPIDGetLinearDecreaseSpeed(_p_stMACDPID)					((_p_stMACDPID)->m_stData6.m_stAxis.xZ)
#define M_xMACDPIDGetLinearIncreaseSpeed(_p_stMACDPID)					((_p_stMACDPID)->m_stData6.m_stAxis.xY)
#define M_xMACDPIDGetLinearSpeed(_p_stMACDPID)							((_p_stMACDPID)->m_stData6.m_stAxis.xX)
#define M_xMACDPIDGetTargetDecreaseSpeed(_p_stMACDPID)					((_p_stMACDPID)->m_stData3.xZ)
#define M_xMACDPIDGetTargetIncreaseSpeed(_p_stMACDPID)					((_p_stMACDPID)->m_stData3.xY)
#define M_xMACDPIDGetTargetSpeed(_p_stMACDPID)							((_p_stMACDPID)->m_stData3.xX)
#define M_xMACDPIDSetTheta(_p_stMACDPID,_xValue)						(M_xMACDPIDGetImpetus(_p_stMACDPID) = (_xValue))

#endif
