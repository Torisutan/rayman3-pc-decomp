#ifndef __COL_INTERS_H__
#define __COL_INTERS_H__

#include "acp_base.h"

struct MTH3D_tdstVector_;

ACP_tdxBool INT_fn_bDetectIntersectSegmentWithBox(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, float* _p_xT);
ACP_tdxBool INT_fn_bDetectIntersectSegmentWithSphere(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
ACP_tdxBool INT_fn_bDetectIntersectSegmentWithTriangle(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3, struct MTH3D_tdstVector_* p_stNormal, float xDPlan);
unsigned char INT_fn_bFastRejectIntersectSegmentWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
unsigned char INT_fn_bFastRejectIntersectSegmentWithTriangle(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3);
ACP_tdxBool INT_fn_bGetInclusionPointInBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);
ACP_tdxBool INT_fn_bGetInclusionPointInSphere(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
ACP_tdxBool INT_fn_bGetPointInTriangle(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stVertex0, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool INT_fn_bIntersectBoxWithBox(struct MTH3D_tdstVector_* p_stMinPoint1, struct MTH3D_tdstVector_* p_stMaxPoint1, struct MTH3D_tdstVector_* p_stMinPoint2, struct MTH3D_tdstVector_* p_stMaxPoint2);
ACP_tdxBool INT_fn_bIntersectSegmentWithBox(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, float* p_xT, struct MTH3D_tdstVector_* p_stHit, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool INT_fn_bIntersectSegmentWithCylinder(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, float xCylinderRadius, float* p_xTSegment, struct MTH3D_tdstVector_* p_stHitSegment, struct MTH3D_tdstVector_* p_stHitLine);
ACP_tdxBool INT_fn_bIntersectSegmentWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius, float* p_xT, struct MTH3D_tdstVector_* p_stHit, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool INT_fn_bIntersectSegmentWithTriangle(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3, struct MTH3D_tdstVector_* p_stNormal, float xDPlan, float* p_xT, struct MTH3D_tdstVector_* p_stHit);
ACP_tdxBool INT_fn_bIntersectSegmentWithTriangle2(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVertex2, struct MTH3D_tdstVector_* p_stVertex3, struct MTH3D_tdstVector_* p_stNormal, float xDPlan, float xDotProduct, float* p_xT, struct MTH3D_tdstVector_* p_stHit);
ACP_tdxBool INT_fn_bIntersectSphereWithBox(struct MTH3D_tdstVector_* p_stCenter, float xRadius, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);
ACP_tdxBool INT_fn_bIntersectSphereWithSphere(struct MTH3D_tdstVector_* p_stCenter1, float xRadius1, struct MTH3D_tdstVector_* p_stCenter2, float xRadius2);
unsigned int INT_fn_ulGetPositionPointWithBox(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);
float INT_fn_xDistancePointToLine(struct MTH3D_tdstVector_* p_stPoint, struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, float* p_xT, struct MTH3D_tdstVector_* p_stHit);
ACP_tdxIndex INT_fn_xTrinomeResolution(float xA, float xB, float xC, float* p_xT1, float* p_xT2);
unsigned char ucPlaneCrossingdetect(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, float xT, char cFace);
ACP_tdxBool INT_fn_bIntersectSemiAxeWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius, unsigned char* bBack, float* p_xT, struct MTH3D_tdstVector_* p_stHit, struct MTH3D_tdstVector_* p_stNormal);

#define INT_C_xNoSolution   0
#define INT_C_xOneSolution  1
#define INT_C_xTwoSolutions 2
#define MTH_M_xMulAdd( A, T, B ) ( MTH_M_xAdd(MTH_M_xMul((A),(T)),(B)) )

#endif
