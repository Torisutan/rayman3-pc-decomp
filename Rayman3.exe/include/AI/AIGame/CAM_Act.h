#ifndef __AI_AIGAME_CAM_ACT_H__
#define __AI_AIGAME_CAM_ACT_H__

#include "MTH/MTH3d.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstNodeInterpret_;

typedef union { struct MTH3D_tdstVector_ v; int i[3]; } UV3;

struct tdstNodeInterpret_* fn_p_stCamCineInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
unsigned char fn_ucCamCineMoveAToBTgtAC(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCineMoveAToBTgtC(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCinePosAMoveTgtBToC(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCinePosATgtB(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCinePosATgtBTurnPosH(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCinePosATgtBTurnPosV(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCinePosATgtBTurnTgtH(struct HIE_tdstSuperObject_* p_SuperObjPerso);
unsigned char fn_ucCamCinePosATgtBTurnTgtV(struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fnv_MoveAToB(struct HIE_tdstSuperObject_* param0, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stCurrent, int _iTime, int _iAccel);
void fnv_TurnAWithB(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stPointAxis, struct MTH3D_tdstVector_* _p_stAxis, struct MTH3D_tdstVector_* _p_stCurrent, float _xAngle, int _iTime, int _iAccel);

#endif
