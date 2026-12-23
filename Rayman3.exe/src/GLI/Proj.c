#include "GLI.h"
#include "MTH.h"
#include "GLI/camera.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/proj.h"

void GLI_xSerialProjection(struct GLI_tdstCamera_ *p_stCam, long lNbOfVertex, struct GLI_tdstAligned3DVector_ *p_stSource, struct GLI_tdstAligned2DVector_ *p_stDest)
{
    struct GLI_tdstAligned2DVector_ *p_stLast;
    float xInter;
    long lIndex;

    p_stLast = p_stDest + lNbOfVertex;
    switch (p_stCam->lCameraMode)
    {
    case GLI_C_lPersCamWithDistorsion:
    case GLI_C_lPersCamWithoutDistorsion:
        for (; p_stDest < p_stLast; p_stDest++, p_stSource++)
        {
            p_stDest->xOoZ = MTH_M_xInvLow(p_stSource->xZ);
            xInter = p_stCam->xScreen * p_stDest->xOoZ;
            p_stDest->xOoZ = p_stDest->xOoZ * 0.25f;
            p_stDest->xX = p_stCam->stTrans.xX + p_stSource->xX * p_stCam->stScale.xX * xInter;
            p_stDest->xY = p_stCam->stTrans.xY + p_stSource->xY * p_stCam->stScale.xY * xInter;
        }
        break;
    case GLI_C_lIsoCamWithDistorsion:
    case GLI_C_lIsoCamWithoutDistorsion:
        for (lIndex = 0; lIndex < lNbOfVertex; lIndex++)
        {
            p_stDest[lIndex].xOoZ = 1.0f;
            p_stDest[lIndex].xX = p_stCam->stScale.xX * p_stSource[lIndex].xX + p_stCam->stTrans.xX;
            p_stDest[lIndex].xY = p_stCam->stScale.xY * p_stSource[lIndex].xY + p_stCam->stTrans.xY;
        }
        break;
    }
}
