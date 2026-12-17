#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "Ago.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "LDR/Specif/u_memory.h"

void GEO_vSetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint)
{
    hObject->d_stListOfPoints[xIndexOfPoint] = *p_stPoint;
}

void GEO_vGetPointOfObject(struct GEO_tdstGeometricObject_* hObject, struct MTH3D_tdstVector_* p_stPoint, short xIndexOfPoint)
{
    *p_stPoint = hObject->d_stListOfPoints[xIndexOfPoint];
}
