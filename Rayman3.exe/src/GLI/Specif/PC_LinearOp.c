#include "GLI.h"
#include "MTH.h"
#include "MAT.h"
#include "GLI/proj.h"
#include "GLI/Specif/PC_LinearOp.h"

void GLI_xSerialLinearOp(long lNbOfVertex, struct MTH3D_tdstVector_ *p_stSource, struct GLI_tdstAligned3DVector_ *p_stDest, struct MAT_tdstTransformation_ *p_stMatrix)
{
    struct GLI_tdstAligned3DVector_ *p_stLast;

    p_stLast = p_stDest + lNbOfVertex;
    for (; p_stDest < p_stLast; p_stDest++, p_stSource++)
        MTH4D_M_vMulMatrixVertex((struct MTH3D_tdstVector_ *)p_stDest, &p_stMatrix->stTransformMatrix, p_stSource);
}
