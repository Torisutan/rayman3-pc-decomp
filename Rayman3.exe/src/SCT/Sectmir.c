#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "IPO.h"
#include "MEC.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"

static int bNotCreateDefaultMaterial;

__inline void SCT_vCopyVec3(struct MTH3D_tdstVector_* _p_stDst, struct MTH3D_tdstVector_* _p_stSrc)
{
    ((int*)_p_stDst)[0] = ((int*)_p_stSrc)[0];
    ((int*)_p_stDst)[1] = ((int*)_p_stSrc)[1];
    ((int*)_p_stDst)[2] = ((int*)_p_stSrc)[2];
}

__inline void SCT_vSubVec3(struct MTH3D_tdstVector_* _p_stR, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    _p_stR->xX = _p_stA->xX - _p_stB->xX;
    _p_stR->xY = _p_stA->xY - _p_stB->xY;
    _p_stR->xZ = _p_stA->xZ - _p_stB->xZ;
}

int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((struct MTH3D_tdstVector_*)arg2)->xZ -
        ((struct MTH3D_tdstVector_*)arg1)->xZ;
    return x;
}
