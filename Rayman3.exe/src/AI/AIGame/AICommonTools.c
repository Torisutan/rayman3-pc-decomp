#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"
#include "PLD.h"
#include "SPO.h"
#include "AI/AIGame/Specif/AITools.h"

struct MTH3D_tdstVector_ vVectorZ = { 0.0f, 0.0f, 1.0f };

#define MTH_SQR3_OF(_result, _v) \
    do { \
        float _mthX = (_v).xX; \
        float _mthY = (_v).xY; \
        float _mthZ = (_v).xZ; \
        MTH_SQR3_TO(_result, _mthX, _mthY, _mthZ); \
    } while (0)

#define MTH_DOT3_OF(_result, _a, _b) \
    do { \
        float _mthBX = (_b).xX; \
        float _mthAX = (_a).xX; \
        float _mthBY = (_b).xY; \
        float _mthAY = (_a).xY; \
        float _mthBZ = (_b).xZ; \
        float _mthAZ = (_a).xZ; \
        _result = _mthAX * _mthBX + _mthAY * _mthBY + _mthAZ * _mthBZ; \
    } while (0)

#define MTH_CROSS_Z_OF(_result, _a, _b) \
    do { \
        float _mthAX = (_a).xX; \
        float _mthBX = (_b).xX; \
        float _mthAY = (_a).xY; \
        float _mthBY = (_b).xY; \
        _result = _mthAX * _mthBY - _mthAY * _mthBX; \
    } while (0)

void fn_GetPersoSighting(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso)
{
    MAT_fn_vGetRotationVectorBaseJ(hSuperObjPerso->hGlobalMatrix, p_stDest);
    MTH3D_M_vNegVector(p_stDest, p_stDest);
}

void fn_GetPersoNegativeSighting(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso)
{
    MAT_fn_vGetRotationVectorBaseJ(hSuperObjPerso->hGlobalMatrix, p_stDest);
}

void fn_GetPersoHorizon(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso)
{
    HIE_fn_vUpdateGlobalMatrix(hSuperObjPerso);
    MAT_fn_vGetRotationVectorBaseI(hSuperObjPerso->hGlobalMatrix, p_stDest);
}

void fn_GetPersoBanking(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics* p_stDynamic;
    struct MAT_tdstTransformation_* hGlobalMatrix;
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;

    HIE_fn_vUpdateGlobalMatrix(hSuperObjPerso);
    hGlobalMatrix = hSuperObjPerso->hGlobalMatrix;

    h_Dynam = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic && ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 8) ? 1 : 0))
        {
            p_stDest->xX = 0.0f; p_stDest->xY = 0.0f; p_stDest->xZ = 1.0f;
        }
        else
        {
            p_stDest->xX = 0.0f; p_stDest->xY = 0.0f; p_stDest->xZ = 0.0f;
        }
    }

    MAT_fn_vGetRotationVectors(hGlobalMatrix, &stV1, &stV2, p_stDest);
}

int fn_bCollideWithGround(struct HIE_tdstSuperObject_* hPerso)
{
    struct DNM_stReport* p_stDynamReport;
    p_stDynamReport = fn_pstGetDNMReport(hPerso);
    if (p_stDynamReport == 0) {
        return 0;
    }
    return (p_stDynamReport->m_ulCurrSurfaceState & 1) == 1;
}

float fn_xAngleVectorXOY(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV)
{
    struct MTH3D_tdstVector_ vUtemp;
    struct MTH3D_tdstVector_ vUtemp2;
    float xAngle;
    float xCos;

    vUtemp.xX = stVectorU->xX;
    vUtemp.xY = stVectorU->xY;
    vUtemp2.xX = stVectorV->xX;
    vUtemp2.xY = stVectorV->xY;
    vUtemp.xZ = vUtemp2.xZ = 0.0f;
    if (MTH3D_M_bIsNullVector(&vUtemp) || MTH3D_M_bIsNullVector(&vUtemp2))
        return 0.0f;

    MTH3D_M_vQuickNormalizeVector(&vUtemp, &vUtemp);
    MTH3D_M_vQuickNormalizeVector(&vUtemp2, &vUtemp2);

    xCos = MTH3D_M_xDotProductVector(&vUtemp2, &vUtemp);
    if (xCos > 1.0f)
        xCos = 1.0f;
    else if (xCos < -1.0f)
        xCos = -1.0f;
    xAngle = MTH_M_xACos(xCos);
    if (MTH_M_bLessZero(vUtemp.xX * vUtemp2.xY - vUtemp.xY * vUtemp2.xX))
        xAngle = MTH_M_xNeg(xAngle);
    return xAngle;
}

float fn_xAngleVectorVertical(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV)
{
    float xCos;
    float xAngle;
    struct MTH3D_tdstVector_ vU;
    struct MTH3D_tdstVector_ vV;
    struct MTH3D_tdstVector_ vN;
    struct MTH3D_tdstVector_ vW;
    struct MTH3D_tdstVector_ vTemp;

    if (stVectorU->xX == 0.0f && stVectorU->xY == 0.0f)
    {
        if (stVectorV->xX == 0.0f && stVectorV->xY == 0.0f)
            return 0.0f;
        MTH3D_M_vCopyVector(&vU, stVectorV);
        MTH3D_M_vCopyVector(&vV, stVectorU);
    }
    else
    {
        MTH3D_M_vCopyVector(&vU, stVectorU);
        MTH3D_M_vCopyVector(&vV, stVectorV);
    }

    MTH3D_M_vQuickNormalizeVector(&vU, &vU);
    MTH3D_M_vQuickNormalizeVector(&vV, &vV);

    MTH3D_M_vCrossProductVectorASM(&vN, &vU, &vVectorZ);

    xCos = MTH3D_M_xDotProductVector(&vV, &vN);
    MTH3D_M_vMulScalarVector(&vTemp, xCos, &vN);
    MTH3D_M_vSubVectorASM(&vW, &vV, &vTemp);
    MTH3D_M_vQuickNormalizeVector(&vW, &vW);

    xCos = MTH3D_M_xDotProductVector(&vU, &vW);
    if (xCos > 1.0f)
        xCos = 1.0f;
    else if (xCos < -1.0f)
        xCos = -1.0f;
    xAngle = MTH_M_xACos(xCos);
    if (stVectorU->xZ < stVectorV->xZ)
        xAngle = MTH_M_xNeg(xAngle);
    return xAngle;
}

void fn_RotateVectorByAngle(struct MTH3D_tdstVector_* vector1, float xAngle, struct MTH3D_tdstVector_* vector2)
{
    struct MTH3D_tdstVector_ vTemp;
    struct MTH4D_tdstMatrix_ stMatrix;

    MTH3D_M_vCopyVector(&vTemp, vector2);
    if (!MTH_M_bEqualZero(xAngle))
    {
        xAngle = MTH_M_xMul(xAngle, MTH_M_xNeg(MTH_C_Inv2));
        MTH3D_M_vMulScalarVector(&vTemp, MTH_M_xSin(xAngle), &vTemp);
        MAT_fn_vQuatToMatrix(&stMatrix, vTemp.xX, vTemp.xY, vTemp.xZ, MTH_M_xCos(xAngle));
        MTH4D_M_vMulMatrixVector(&vTemp, &stMatrix, vector1);
        MTH3D_M_vCopyVector(vector1, &vTemp);
    }
}

void fn_CollisionRayCast(struct HIE_tdstSuperObject_* hSender, struct MTH3D_tdstVector_* p_vPoint, struct MTH3D_tdstVector_* p_vDirection, unsigned long ulMode)
{
    MTH3D_M_vCopyVector(&g_stCollideParameterPoint, p_vPoint);
    MTH3D_M_vCopyVector(&g_stCollideParameterVector, p_vDirection);
    g_ulMode = ulMode;
    g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_hSuperObjectHit = 0;
    g_hColMatHit = 0;
    fn_vComputeCollideResult(hSender);
}

int fn_bIsValidObject(struct HIE_tdstSuperObject_* pPerso)
{
    return pPerso != 0;
}
