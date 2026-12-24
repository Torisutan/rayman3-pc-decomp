#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "AI/AIGame/Specif/AITools.h"

#define C_DISTANCE_X   1
#define C_DISTANCE_XY  3
#define C_DISTANCE_XYZ 7
#define C_DISTANCE_XZ  5
#define C_DISTANCE_Y   2
#define C_DISTANCE_YZ  6
#define C_DISTANCE_Z   4
#define C_DISTANCE_MASK C_DISTANCE_XYZ
#define DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME 0x80
void POS_fn_vInvertIsoMatrix ( struct MAT_tdstTransformation_* _hDest , struct MAT_tdstTransformation_* _hSource ) ;
void POS_fn_vMulMatrixVector ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource );

#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )
static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

char* fn_szGetStringFromTextOrStringParam(struct tdstGetSetParam_* p_stValue)
{
    char* pszString;
    pszString = 0;
    if (p_stValue->eType == E_vt_String) {
        pszString = (char*)p_stValue->uDummy.uParam.szString;
    } else if (p_stValue->eType == E_vt_Text) {
        pszString = FON_fn_szGetTextPointerForHandle(p_stValue->uDummy.uParam.hText);
    }
    return pszString;
}

void fn_vGetCenterOfBoundingVolume(struct HIE_tdstSuperObject_* hPerso, struct MTH3D_tdstVector_* p_stVertex)
{
    struct COL_tdstBoundingSphere_* hBoundingSphere;
    hBoundingSphere = (struct COL_tdstBoundingSphere_*)hPerso->hCollideBoundingVolume;
    if (hBoundingSphere) {
        MAT_fn_vApplyOnVertexInlined(p_stVertex, hPerso->hGlobalMatrix, (struct MTH3D_tdstVector_*)&hBoundingSphere->stCenterPoint);
    } else {
        unsigned int* p_ulPos = (unsigned int*)&hPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        ((unsigned int*)p_stVertex)[0] = p_ulPos[0];
        ((unsigned int*)p_stVertex)[1] = p_ulPos[1];
        ((unsigned int*)p_stVertex)[2] = p_ulPos[2];
    }
}

MTH_tdxReal __cdecl fn_xDistanceBetweenPersoAndWP(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct WP_tdstWayPoint_* hWP)
{
    struct MTH3D_tdstVector_ stVertex1, stVertex2;
    struct MTH3D_tdstVector_ *p_stTranslation;

    p_stTranslation = POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso));
    MTH3D_M_vCopyVector(&stVertex1, p_stTranslation);
    WP_fnv_WayPoint_ComputeLocation(hWP, &stVertex2);
    MTH3D_M_vSubVector(&stVertex1, &stVertex1, &stVertex2);
    return (MTH3D_M_xNormVector(&stVertex1));
}

MTH_tdxReal fn_xInternalDistance(struct MTH3D_tdstVector_ *p_stVector, unsigned char ucFlags)
{
    MTH_tdxReal xX, xY, xZ;

    xX = MTH3D_M_xGetXofVector(p_stVector);
    xY = MTH3D_M_xGetYofVector(p_stVector);
    xZ = MTH3D_M_xGetZofVector(p_stVector);

    switch (ucFlags)
    {

        case C_DISTANCE_X:
            return (xX);
        case C_DISTANCE_Y:
            return (xY);
        case C_DISTANCE_Z:
            return (xZ);

        case C_DISTANCE_XY:
            return MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xSqr(xX), MTH_M_xSqr(xY)));
        case C_DISTANCE_XZ:
            return MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xSqr(xX), MTH_M_xSqr(xZ)));
        case C_DISTANCE_YZ:
            return MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xSqr(xY), MTH_M_xSqr(xZ)));
        case C_DISTANCE_XYZ:
            return (MTH3D_M_xNormVector(p_stVector));
        default:
            return 0;
            break;
    }
}

MTH_tdxReal fn_xExtendedDistanceBetweenPerso(struct HIE_tdstSuperObject_ *p_SuperObjPerso1, struct HIE_tdstSuperObject_ *p_SuperObjPerso2, unsigned char ucFlags)
{
    struct MTH3D_tdstVector_ stVertex1, stVertex2;
    struct MAT_tdstTransformation_ stMatrix;

    if (ucFlags & DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME)
    {
        fn_vGetCenterOfBoundingVolume(p_SuperObjPerso1, &stVertex1);
        fn_vGetCenterOfBoundingVolume(p_SuperObjPerso2, &stVertex2);
    }
    else
    {
            {
        struct MTH3D_tdstVector_ *p_stTrans = (struct MTH3D_tdstVector_ *)&p_SuperObjPerso1->hGlobalMatrix->stTransformMatrix.stCol_3;
        MTH3D_M_vCopyVector(&stVertex1, p_stTrans);
    }
            {
        struct MTH3D_tdstVector_ *p_stTrans = (struct MTH3D_tdstVector_ *)&p_SuperObjPerso2->hGlobalMatrix->stTransformMatrix.stCol_3;
        MTH3D_M_vCopyVector(&stVertex2, p_stTrans);
    }
    }
    MTH3D_M_vSubVector(&stVertex1, &stVertex1, &stVertex2);

    ucFlags &= C_DISTANCE_MASK;
    if (ucFlags != C_DISTANCE_MASK)
    {

        POS_fn_vInvertIsoMatrix(&stMatrix, HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso2));
        POS_fn_vMulMatrixVector(&stVertex1, &stMatrix, &stVertex1);
    }
    return (fn_xInternalDistance(&stVertex1, ucFlags));
}

float fn_xComputeDirectionAngle(struct MTH3D_tdstVector_* p_stVector)
{
    float xRealX, xRealY, xAngle;

    xRealX = p_stVector->xX;
    xRealY = p_stVector->xY;

    if (xRealX) xAngle = MTH_M_xATan(xRealY / xRealX);
    else if (xRealY < 0.0f) xAngle = MTH_M_xNeg(1.57079632679489661923f);
    else xAngle = 1.57079632679489661923f;

    if (xRealX < 0.0f) xAngle = xAngle + 3.14159265358979323846f;
    if (xAngle < 0.0f) xAngle = xAngle + 6.28318530717958647692f;

    xAngle = xAngle + 1.57079632679489661923f;
    if (xAngle > 6.28318530717958647692f) xAngle = xAngle - 6.28318530717958647692f;

    return xAngle;
}

MTH_tdxReal __cdecl fn_xComputeBestEcartDirectionAngle(MTH_tdxReal xAngleFollowed, MTH_tdxReal xAngleToFollow)
{
    MTH_tdxReal xDeltaAngle = MTH_M_xSub(xAngleToFollow, xAngleFollowed);

    if (MTH_M_bGreater(xDeltaAngle, MTH_C_ZERO))
    {
        if (MTH_M_bGreater(xDeltaAngle, MTH_C_Pi))
        {
            xDeltaAngle = MTH_M_xSub(xDeltaAngle, MTH_C_2Pi);
        }
    }
    else
    {
        if (MTH_M_bLess(xDeltaAngle, MTH_M_xNeg(MTH_C_Pi)))
        {
            xDeltaAngle = MTH_M_xAdd(xDeltaAngle, MTH_C_2Pi);
        }
    }
    return (xDeltaAngle);
}

struct DNM_stReport* fn_pstGetDNMReport(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;

    if (!(h_Dynam = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam))
        return NULL;

    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam); return (p_stDynamics == NULL) ? NULL : p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport;
}

float fn_xRealModuloAround(float xFrom, float xModulus, float xValue)
{
    xValue -= xFrom;
    while (xValue < 0.0f) {
        xValue += xModulus;
    }
    while (xValue >= xModulus) {
        xValue -= xModulus;
    }
    xValue += xFrom;
    return xValue;
}

unsigned char fn_ucIsThereFloatIfYesConvertItToInteger(struct tdstGetSetParam_* p_stParam)
{
    int lValue;
    unsigned char ucIsThereFloat;
    ucIsThereFloat = (p_stParam->eType == E_vt_Float);
    if (ucIsThereFloat)
    {

        if ((p_stParam->uDummy.uParam.xValue < 2147483648.0f) && (p_stParam->uDummy.uParam.xValue > -2147483648.0f))

            lValue = MTH_M_xRealToLong(p_stParam->uDummy.uParam.xValue);
        else if (p_stParam->uDummy.uParam.xValue > 0.0f)
            lValue = 0x7FFFFFFF;

        else
            lValue = 0x80000001;

        p_stParam->uDummy.uParam.lValue = lValue;
        p_stParam->eType = E_vt_Integer;
    }

    return ucIsThereFloat;
}

unsigned char fn_ucAreThereFloatIfYesConvertThem(struct tdstGetSetParam_* p_stParam1, struct tdstGetSetParam_* p_stParam2)
{
    unsigned char ucIsThereFloat;

    ucIsThereFloat = (p_stParam1->eType == 8);
    if (ucIsThereFloat)
    {
        if (p_stParam2->eType != 8)
            p_stParam2->uDummy.uParam.xValue = (float)p_stParam2->uDummy.uParam.lValue;
    }
    else
    {
        ucIsThereFloat = (p_stParam2->eType == 8);
        if (ucIsThereFloat)
            p_stParam1->uDummy.uParam.xValue = (float)p_stParam1->uDummy.uParam.lValue;
    }
    return ucIsThereFloat;
}

unsigned char fn_ucInternalTurn(struct HIE_tdstSuperObject_* p_SuperObjPerso, float xAngle)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics* pstDynamic;

    h_Dynam = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam && (pstDynamic = fn_p_stDynamGetDynamics(h_Dynam)))
    {
        MEC_vTurnAroundZAxis(pstDynamic, xAngle);
        return 1;
    }
    return 0;
}

void fn_vConvertParamToColor(struct tdstGetSetParam_* p_stParam, struct GEO_tdstColor_* p_stColor)
{
    float fValue;
    float lValue;
    float fScale = 0.01f;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Red;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xR = fValue;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Green;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xG = fValue;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Blue;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xB = fValue;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Alpha;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xA = fValue;
}

void fn_vConvertColorToParam(struct GEO_tdstColor_* p_stColor, struct tdstGetSetParam_* p_stParam)
{
    p_stParam->uDummy.uParam.ColorValue.Component.Red = (unsigned int)(100.0f * p_stColor->xR);
    p_stParam->uDummy.uParam.ColorValue.Component.Green = (unsigned int)(100.0f * p_stColor->xG);
    p_stParam->uDummy.uParam.ColorValue.Component.Blue = (unsigned int)(100.0f * p_stColor->xB);
    p_stParam->uDummy.uParam.ColorValue.Component.Alpha = (unsigned int)(100.0f * p_stColor->xA);
    p_stParam->eType = E_vt_Color;
}
