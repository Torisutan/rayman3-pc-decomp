#ifndef __GEO_GEO_ED_GEOOBJED_H__
#define __GEO_GEO_ED_GEOOBJED_H__

#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;

struct GEO_tdstEdge_ {
    short xPoints[2];
    struct MTH3D_tdstVector_ st_VectorPoints[2];
};

struct GEO_tdstGeometricObject_* GEO_hAllocTMPGeometricObject(short xNbPoints, short xNbElements);
void GEO_vCreateTMPGeometricObjectWithEdges(struct GEO_tdstGeometricObject_** p_hObject, short xNbPoints, short xNbElements, short xNbEdges);

#endif
