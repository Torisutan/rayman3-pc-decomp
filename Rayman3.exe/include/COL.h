#ifndef __COL_H__
#define __COL_H__

#include "COL/Box.h"
#include "COL/CollElts.h"
#include "COL/CollGO.h"
#include "COL/CollGOCo.h"
#include "COL/CollObj.h"
#include "COL/CsEltEdg.h"
#include "COL/CsSphElt.h"
#include "COL/Futil.h"
#include "COL/Inters.h"
#include "COL/IntersEd.h"
#include "COL/IntersGO.h"
#include "COL/OctreeGO.h"

#include "MTH/MTH3d.h"

struct COL_tdstGVForCollision_;

struct GLI_tdstDataOfElement_ {
    struct MTH3D_tdstVector_ stHit;
    float xDistance;
    short xElements;
    short xIndexOfFace;
    short xIndexOfEdge;
    short xIndexOfPoint;
};

#define R3_COL_H

extern int gs_hVisualMaterial;
extern int COL_g_d_xSelectedFaceIndexList;
extern short COL_g_xNumberOfFacesLimit;
extern short COL_g_xOctreeMaxDepth;
extern short COL_g_xTotalNumberOfFacesLimit;

unsigned char COL_fn_bIsCollisionPossibleStaticSphereWithStaticIndexedTriangle(struct COL_tdstGVForCollision_* p_stGV);
float MTH_xDot3N(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2);

#endif
