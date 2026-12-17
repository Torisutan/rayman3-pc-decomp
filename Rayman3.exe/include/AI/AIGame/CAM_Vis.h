#ifndef __AI_AIGAME_CAM_VIS_H__
#define __AI_AIGAME_CAM_VIS_H__

#include <math.h>

#include "MTH/MTH3d.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/cineinfo.h"

struct CAM_tdstUpdateCamera_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;

#define MTH_CROSS_COMPONENT_TO(_destination, _leftA, _rightB, _leftC, _rightD) \
    do {                                                                        \
        float _mthLeftA;                                                        \
        float _mthRightB;                                                       \
        float _mthLeftC;                                                        \
        float _mthRightD;                                                       \
        float _mthResult;                                                       \
        _mthRightB = (_rightB);                                                 \
        _mthLeftA = (_leftA);                                                   \
        _mthRightD = (_rightD);                                                 \
        _mthLeftC = (_leftC);                                                   \
        MTH_CROSS_TO(_mthResult, _mthLeftA, _mthRightB, _mthLeftC, _mthRightD); \
        (_destination) = _mthResult;                                            \
    } while (0)
#define MTH_CROSS_TO(_result, _a, _b, _c, _d) \
    _result = _a * _b - _c * _d;

extern struct CAM_tdstCameraConstants_ CAM_g_stCameraConstants;
extern char cCanTestStatic;
extern struct tdstInternalStructurCineinfo_ gst_Ideal;
extern struct {
    struct MTH3D_tdstVector_ stDir;
    float xPound;
} gast_VectorArrayCpt[256];
extern unsigned short guw_NbVectorArrayCpt;

char CAM_fn_cCameraCantGoFailure(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos);
char CAM_fn_cCameraCantSee(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos);
char CAM_fn_cCanResetConstraintMoveVisFailure(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stWanted);
char CAM_fn_cFindNewGoodIdealPos(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stComputeVector, char _cMode);
char CAM_fn_cIsWantedPosIncorrect(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stWantedPos, char _cMode);
char CAM_fn_cSendMultiSegment(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos, float _xRadiusCamera, float _xRadiusTarget, int _lNbRay, struct tdstCineinfo_* _hCineinfo);
char CAM_fn_cSendSegment(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stDest, struct tdstCineinfo_* _hCineinfo);
char CAM_fn_cSendSegmentInDynamicWorld(struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stDest, struct HIE_tdstSuperObject_* _hSector, struct HIE_tdstSuperObject_* _hCamera);
void CAM_fn_vCheckForABetterPos(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeCineinfoCurrentForAPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vComputeCineinfoWorkForAPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vComputeFailureVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vFillVectorArray(struct CAM_tdstUpdateCamera_* _p_stStruct, char _cMode);
void CAM_fn_vForceFailureVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vMakeAsNewIdealPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vTestBadDistance(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vTestBadVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vTestOppositeCollision(struct CAM_tdstUpdateCamera_* _p_stStruct);
char CAM_fnc_IsDirectionCorrect(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _pst_Dir, float _x_Pound, float _x_PoundRef, char _c_Mode);
int CAM_fni_ComparePositions(void* _pv_Elem1, void* _pv_Elem2);
float CAM_fnx_ComputePosPound(struct CAM_tdstUpdateCamera_* _pst_Struct, struct MTH3D_tdstVector_* _pst_Dir);

__inline float MTH_xSqrt(float _xValue)
{
    float xResult;
    xResult = (float)sqrt((double)(_xValue));
    return xResult;
}

__inline float MTH3D_xSqrVector(struct MTH3D_tdstVector_* _p_stV)
{
    float xZ, xY, xX, xResult;
    xZ = _p_stV->xZ; xY = _p_stV->xY; xX = _p_stV->xX;
    xResult = xX * xX + xY * xY + xZ * xZ;
    return xResult;
}

#endif
