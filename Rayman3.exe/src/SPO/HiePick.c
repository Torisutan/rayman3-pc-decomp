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
#include "GMT/GmtMacro.h"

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
