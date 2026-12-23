#include "GEO.h"

#define MTH_M_xSqrt(A) ( (float) sqrt((double) (A)) )

void GEO_xMergeSpheres(
    struct MTH3D_tdstVector_ *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    struct MTH3D_tdstVector_ *p_stCenterA,   MTH_tdxReal  xRadiusA,
    struct MTH3D_tdstVector_ *p_stCenterB,   MTH_tdxReal  xRadiusB)
{
    struct MTH3D_tdstVector_ stDiff;
    MTH_tdxReal xDist, xT;

    MTH3D_M_vSubVector(&stDiff, p_stCenterA, p_stCenterB);
    xDist = MTH_M_xSqrt(MTH3D_M_xDotProductVector(&stDiff, &stDiff));

    if (xDist + xRadiusA <= xRadiusB) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stCenterB);
        *p_xOutRadius = xRadiusB;
        return;
    }
    if (xDist + xRadiusB < xRadiusA) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stCenterA);
        *p_xOutRadius = xRadiusA;
        return;
    }

    xT = (1.0f - (xRadiusA - xRadiusB) / xDist) * 0.5f;
    MTH3D_M_vLinearInterpolVector(p_stOutCenter, p_stCenterA, p_stCenterB, xT);
    *p_xOutRadius = (xRadiusA + xDist + xRadiusB) * 0.5f;
}

void GEO_xGrowSphereWithPoint(
    struct MTH3D_tdstVector_ *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    struct MTH3D_tdstVector_ *p_stInCenter,  MTH_tdxReal  xInRadius,
    struct MTH3D_tdstVector_ *p_stPoint)
{
    struct MTH3D_tdstVector_ stDiff;
    MTH_tdxReal xDist, xT;

    MTH3D_M_vSubVector(&stDiff, p_stInCenter, p_stPoint);
    xDist = MTH_M_xSqrt(MTH3D_M_xDotProductVector(&stDiff, &stDiff));

    if (xDist <= xInRadius) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stInCenter);
        *p_xOutRadius = xInRadius;
        return;
    }

    xT = (1.0f - xInRadius / xDist) * 0.5f;
    MTH3D_M_vLinearInterpolVector(p_stOutCenter, p_stInCenter, p_stPoint, xT);
    *p_xOutRadius = (xDist + xInRadius) * 0.5f;
}

void GEO_xComputeSpriteRadius(struct GEO_tdstIndexedSprite_ *p_stSprite, MTH_tdxReal *p_xOutRadius)
{
    struct MTH2D_tdstVector_ *p_stDisplacement = p_stSprite->hSprite->d_xDisplacementOfSprite;
    struct MTH2D_tdstVector_ *p_stSize = p_stSprite->hSprite->d_xSizeOfSprite;
    MTH_tdxReal xW = (p_stSize->xX + p_stDisplacement->xX) * p_stSprite->stSize.xX;
    MTH_tdxReal xH = (p_stSize->xY + p_stDisplacement->xY) * p_stSprite->stSize.xY;

    *p_xOutRadius = MTH_M_xSqrt(xW * xW + xH * xH);
}
