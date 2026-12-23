#ifndef __MEC_DNMCAME_H__
#define __MEC_DNMCAME_H__

#include "HDL.h"
#include "MTH/MTH3d.h"

struct DNM_stDynamics;
struct DNM_stMecObstacle;
struct DNM_stParsingDatas;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

struct MTH_stRotation {
    float m_xAngle;
    struct MTH3D_tdstVector_ m_stAxis;
};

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

#define MTH_ABS_TO(_result, _value) \
    _result = (float)fabs((double)(_value));

void CAM_fn_vComputeCameraSystemAxis(struct DNM_stDynamics* _p_stDynamics, struct HIE_tdstSuperObject_* _h_SupObj, struct MTH3D_tdstVector_* _p_stNewPosition, struct MTH3D_tdstVector_* _p_stNewTarget, struct MTH3D_tdstVector_* _p_stAxisX, struct MTH3D_tdstVector_* _p_stAxisY, struct MTH3D_tdstVector_* _p_stAxisZ);
float CAM_fn_xComputeVerticalAngle(struct MTH3D_tdstVector_* _p_stOrgVector, struct MTH3D_tdstVector_* _p_stDestVector, struct MTH3D_tdstVector_* _p_stAxisZ);
int CAM_lHaveITakeSThgIntoTheMug(struct DNM_stMecObstacle* _p_stResultObstacle, struct HIE_tdstSuperObject_* _p_stSupObj, struct MAT_tdstTransformation_* _p_stStartPosition, struct MAT_tdstTransformation_* _p_stEndPosition);
void DNM_fn_vDynamicsCameraPositionParsing(float _xSpeed, float _xIncSpeed, float _xDecSpeed, float _xLastNorm, char _cIgnoreParsing, char _cIgnoreInertia, struct MTH3D_tdstVector_* _p_stActualPos, struct MTH3D_tdstVector_* _p_stShiftingSrc, struct MTH3D_tdstVector_* _p_stDestPos, struct MTH3D_tdstVector_* _p_stShiftingResult);
void DNM_fn_vDynamicsTakeCareOfLastMove(struct MTH3D_tdstVector_* _p_stShiftingResult, struct MTH3D_tdstVector_* _p_stLastShifting, float _xCutAngleFactor);
float DNM_fn_xDynamicsCameraAngleParsing(float _xSpeed, float _xIncSpeed, float _xDecSpeed, float _xRequestAngle, float _xLastAngle, char _cIgnoreParsing, char _cIgnoreInertia);
struct DNM_stDynamics* DNM_p_stDynamicsCameraMechanics(struct DNM_stDynamics* _p_stDynamics, struct HIE_tdstSuperObject_* _hSupObj, struct DNM_stParsingDatas* _p_stParsingDatas, DNM_tdxHandleToMecIdentityCard _h_MecIdCard, float _xDT);
struct DNM_stDynamics* DNM_p_stDynamicsCameraParsing(struct DNM_stDynamics* _p_stDynamics, struct HIE_tdstSuperObject_* _h_SupObj, struct DNM_stParsingDatas* _p_stExternData, float _xDT);
struct DNM_stMecObstacle* DNM_p_stObstacleCameraObstacle(struct DNM_stMecObstacle* _p_stObstacle, struct DNM_stDynamics* _p_stDynamics, struct DNM_stParsingDatas* _p_stExternData, struct HIE_tdstSuperObject_* _hSupObj, struct MTH3D_tdstVector_* _p_stWantedPosition, struct MTH3D_tdstVector_* _p_stNewPosition, float _xDT);

#define DNM_CAM_C_FixedOrientation				0x0080
#define DNM_CAM_C_NoAngularInertia				0x0008
#define DNM_CAM_C_NoAngularParsing				0x0004
#define DNM_CAM_C_NoLinearInertia				0x0002
#define DNM_CAM_C_NoLinearParsing				0x0001
#define DNM_CAM_C_NoObstacle					0x0040
#define DNM_CAM_C_NoTargetInertia				0x0020
#define DNM_CAM_C_NoTargetParsing				0x0010

#endif
