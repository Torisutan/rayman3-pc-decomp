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

__inline void SCT_vSubVec3(struct MTH3D_tdstVector_* _p_stR, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    MTH3D_M_vSubVector(_p_stR, _p_stA, _p_stB);
}

int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((struct MTH3D_tdstVector_*)arg2)->xZ -
        ((struct MTH3D_tdstVector_*)arg1)->xZ;
    return x;
}
