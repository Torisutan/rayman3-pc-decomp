#include "AI.h"
#include "MTH.h"
#include "GEO.h"
#include "acp_base.h"
#include "HDL.h"
#include "MAT.h"

struct GEO_tdstBoundingSphere_ {
    struct MTH4D_tdstVector_ stCenterPoint;
    float xRadius;
};

void GEO_vSetFaceOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xIndexOfFace, ACP_tdxIndex xPoint1, ACP_tdxIndex xPoint2, ACP_tdxIndex xPoint3)
{
    struct GEO_tdstElementIndexedTriangles_* param0;
    param0 = hObject->d_stListOfElements[hElement];
    ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripled->a3_xIndex + 0))[xIndexOfFace].a3_xIndex[0] = xPoint1;
    ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripled->a3_xIndex + 1))[xIndexOfFace].a3_xIndex[0] = xPoint2;
    ((struct GEO_tdstTripledIndex_*)(param0->d_stListOfFacesTripled->a3_xIndex + 2))[xIndexOfFace].a3_xIndex[0] = xPoint3;
}
