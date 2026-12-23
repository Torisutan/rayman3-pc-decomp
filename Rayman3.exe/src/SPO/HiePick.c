#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "PO.h"
#include "SCT.h"
#include "MEC.h"
#include "SPO.h"

#define MTH3D_M_vNormalizeVector(p_stVector) \
    { \
        float xNorm = MTH3D_M_xNorm3((p_stVector)->xX, (p_stVector)->xY, (p_stVector)->xZ); \
        if (xNorm != 0.0f) \
            MTH3D_M_vMulScalarVector(p_stVector, 1.0f / xNorm, p_stVector); \
    }

__inline struct MAT_tdstTransformation_* HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_* hSuperObj)
{
    return hSuperObj->hGlobalMatrix;
}

struct MAT_tdstTransformation_* GEO_fn_hCreateMatrix(void)
{
    struct MAT_tdstTransformation_* hReturn;

    hReturn = (struct MAT_tdstTransformation_ *)HMU_fn_p_vMalloc(sizeof(struct MAT_tdstTransformation_), 0);
    MAT_fn_vSetIdentity(hReturn);
    return hReturn;
}

short HIE_bIntersectSegmentWithSuperObject(
    struct MTH3D_tdstVector_    *p_stVertexA,
    struct MTH3D_tdstVector_    *p_stVectAB,
    struct HIE_tdstSuperObject_ *hSprObj,
    struct HIE_tdstPickInfo_    *p_stPickInfo)
{
    short xNbPickInfo = 0, xReturnValue;

    HIE_fn_bLoadIdentity();
    xReturnValue = fn_xIntersectSegmentWithRepositioningSuperObject(
        p_stVertexA, p_stVectAB, hSprObj, p_stPickInfo, &xNbPickInfo);
    HIE_fn_bPopMatrix();
    return xReturnValue;
}

ACP_tdxBool HIE_bDetectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_ *p_stVertexA, struct MTH3D_tdstVector_ *p_stVectAB, struct HIE_tdstSuperObject_ *_hSprObj)
{
    short NumberOfObjectsFound = 0;
    long lResult;

    return (ACP_tdxBool)(HIE_cDetectObjectIntersectSegmentWithSuperObject(p_stVertexA, p_stVectAB, _hSprObj, 0, &lResult, &NumberOfObjectsFound) != 0);
}
