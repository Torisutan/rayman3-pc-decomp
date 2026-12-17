#ifndef __COL_COLLGOCO_H__
#define __COL_COLLGOCO_H__

#include "MTH/MTH3d.h"

struct GMT_tdstGameMaterial_;
struct MTH3D_tdstVector_;

extern int COL_g_lMaxNumberOfCollisions;
extern int COL_g_lNbElementsInTable;
extern struct COL_tdstCollisionCase_* COL_g_stCollisionCaseReal;
extern int g_NbCollidedEdges;
extern struct {
    struct MTH3D_tdstVector_ A;
    struct MTH3D_tdstVector_ B;
    int Ind;
} g_aCollidedEdges[50];

int COL_fn_iNbCollidedEdges(void);
void COL_fn_vAddInStaticCollisionTable(float _xT, struct MTH3D_tdstVector_* _p_stTranslation, struct MTH3D_tdstVector_* _p_stHit, struct MTH3D_tdstVector_* _p_stNormal, struct GMT_tdstGameMaterial_* _hDynMat, struct GMT_tdstGameMaterial_* _hStatMat, short _xDynamicGeomEntity, short _xStaticGeomEntity, void* _p_vParameter1, short _sParameter2, struct MTH3D_tdstVector_* _p_stMovement, float _xSphereRadius, struct MTH3D_tdstVector_* _p_stEndPosition);
void COL_fn_vGetCollidedEgde(int Ind, struct MTH3D_tdstVector_* _pV1, struct MTH3D_tdstVector_* _pV2, int* i);
void COL_fn_vResetNbCollidedEdges(void);

#endif
