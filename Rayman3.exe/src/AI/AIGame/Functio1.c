#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "SPO.h"
#include "ago.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_script.h"
#include "PCS.h"

#define AI_VPAX_xEpsilon (1.0e-4f)

#define C_ucPlanxOy 0
#define C_ucPlanyOz 1
#define C_ucPlanzOx 2

typedef unsigned char tdeCollSetPrivilegedActivation;

struct SECT_tdstCharElement_ {
    struct HIE_tdstSuperObject_* hSuperObject;
    struct SECT_tdstCharElement_* p_stNextElement;
};

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

unsigned int g_ulCollideTimeCounter = 0;
unsigned int g_ulTypeMode = 0;
int g_CreditsVariables[5];
__inline void MTH3D_M_vAbsSubVector(struct MTH3D_tdstVector_* R, struct MTH3D_tdstVector_* A, struct MTH3D_tdstVector_* B)
{
    R->xX = MTH_M_xAbs(A->xX - B->xX);
    R->xY = MTH_M_xAbs(A->xY - B->xY);
    R->xZ = MTH_M_xAbs(A->xZ - B->xZ);
}

__inline int DNM_M_bDynamicsIsFlag8(struct DNM_stDynamics* p_stDynamic)
{
    return (p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 8) ? 1 : 0;
}

struct tdstNodeInterpret_* fn_p_stCode4LitCentreZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    struct COL_tdstCollideObject_* hGeoObj;
    int lZoneNumber;
    struct MTH3D_tdstVector_ stVectorMin;
    struct MTH3D_tdstVector_ stVectorMax;
    short xMaxPoint;
    short xMinPoint;
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_LitCentreZDM:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitCentreZDE:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitCentreZDD:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    if (hGeoObj != NULL) {
        switch (*hGeoObj->d_xListOfElementsTypes) {
        case 7:
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, hGeoObj->d_stListOfPoints);
            p_stValue->eType = E_vt_Vector;
            break;
        case 8:
            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);
            MTH3D_M_vAddVector(&stVectorMin, &stVectorMin, &stVectorMax);
            MTH3D_M_vMulScalarVector(&stVectorMin, 0.5f, &stVectorMin);
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
            p_stValue->eType = E_vt_Vector;
            break;
        default:
            stVectorMin.xX = 0.0f;
            stVectorMin.xY = 0.0f;
            stVectorMin.xZ = 0.0f;
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
            p_stValue->eType = E_vt_Vector;
            break;
        }
    } else {
        stVectorMin.xX = 0.0f;
        stVectorMin.xY = 0.0f;
        stVectorMin.xZ = 0.0f;
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
        p_stValue->eType = E_vt_Vector;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCode4LitDimensionZDx(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstGetSetParam_    stParam;
    struct HIE_tdstSuperObject_  *hPerso;
    struct COL_tdstCollideObject_ *hGeoObj;
    long                  lZoneNumber;
    struct MTH3D_tdstVector_      stVectorMin,
    stVectorMax;
    ACP_tdxIndex          xMaxPoint,
    xMinPoint;

    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    M_EvalNextParameter( &stParam );
    lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );

    switch( eFuncId )
    {
    case eFunc_LitDimensionZDM:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdm, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    case eFunc_LitDimensionZDE:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZde, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    case eFunc_LitDimensionZDD:

        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex( C_ucTypeZdd, (unsigned short)(lZoneNumber-1), hPerso );
        break;

    default:
        {

            M_AIFatalError(E_uwAIFatalNotValidFunction);
            return(p_stTree);
            break;
        }
    }

    if( hGeoObj )
    {
        switch( *hGeoObj->d_xListOfElementsTypes )
        {
            case GEO_C_xElementSpheres:
            {
                MTH_tdxReal xRadius;
                COL_fn_vGetInfoFromGeometricSphere(&stVectorMin, &xRadius, hGeoObj);
                MTH3D_M_vSetVectorElements(&stVectorMin, xRadius, xRadius, xRadius);
            }
            break;

            case GEO_C_xElementAlignedBoxes:
            {

                COL_vGetMinMaxPointOfIndexedAlignedBox( hGeoObj, 0, 0, &xMinPoint, &xMaxPoint );

                COL_vGetPointOfObject( hGeoObj, &stVectorMin, xMinPoint );
                COL_vGetPointOfObject( hGeoObj, &stVectorMax, xMaxPoint );

                MTH3D_M_vSetVectorElements(&stVectorMin,
                MTH_M_xAbs(MTH_M_xSub(stVectorMin.xX,stVectorMax.xX)),
                MTH_M_xAbs(MTH_M_xSub(stVectorMin.xY,stVectorMax.xY)),
                MTH_M_xAbs(MTH_M_xSub(stVectorMin.xZ,stVectorMax.xZ)));
            }
            break;

        default:
            {

                MTH3D_M_vNullVector( &stVectorMin );
            }
            break;
        }
    }
    else
    {
        MTH3D_M_vNullVector( &stVectorMin );
    }

    M_Full_GetSetParam_p_stVertex( p_stValue, &stVectorMin );
    return(p_stTree);

}

struct tdstNodeInterpret_* fn_p_stCode4LitAxeZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lZoneNumber;
    short xMaxPoint;
    short xMinPoint;
    struct MTH3D_tdstVector_ stVectorMin;
    struct MTH3D_tdstVector_ stVectorMax;
    struct MTH3D_tdstVector_ stAxisVector;
    float fMaxX;
    float fMaxY;
    float fMaxZ;
    enum tdeFuncId_ eFuncId;
    struct COL_tdstCollideObject_* hGeoObj;
    int lLocalGlobal;
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    lLocalGlobal = p_stValue->uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_LitAxeZDM:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitAxeZDE:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitAxeZDD:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    stAxisVector.xX = 0.0f;
    stAxisVector.xY = 0.0f;
    stAxisVector.xZ = 0.0f;
    if (hGeoObj != NULL) {
        switch (*hGeoObj->d_xListOfElementsTypes) {
        case 8:
            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);
            fMaxX = stVectorMax.xX;
            fMaxY = stVectorMax.xY;
            fMaxZ = stVectorMax.xZ;
            fMaxX -= stVectorMin.xX;
            fMaxY -= stVectorMin.xY;
            fMaxZ -= stVectorMin.xZ;
            if (fMaxX > fMaxY && fMaxX > fMaxZ) stAxisVector.xX = 1.0f;
            if (fMaxY > fMaxX && fMaxY > fMaxZ) stAxisVector.xY = 1.0f;
            if (fMaxZ > fMaxX && fMaxZ > fMaxY) stAxisVector.xZ = 1.0f;
            break;
        default:
            stVectorMin.xX = 0.0f;
            stVectorMin.xY = 0.0f;
            stVectorMin.xZ = 0.0f;
            break;
        }
    } else {
        stVectorMin.xX = 0.0f;
        stVectorMin.xY = 0.0f;
        stVectorMin.xZ = 0.0f;
    }
    if (lLocalGlobal == 1) MAT_fn_vRotateVector(&stAxisVector, p_SuperObjPerso->hGlobalMatrix, &stAxisVector);
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stAxisVector);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stCode4VecteurPointAxe(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstGetSetParam_    stParam1, stParam2, stParam3;
    struct MTH3D_tdstVector_      stvVector, stdVector, stOMVector, *p_stMVector, *p_stOVector, *p_stuVector;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);

    M_EvalNextParameter( &stParam1 );
    p_stMVector = &M_GetSetParam_stVectorValue( &stParam1 );

    M_EvalNextParameter( &stParam2 );
    p_stOVector = &M_GetSetParam_stVectorValue( &stParam2 );

    M_EvalNextParameter( &stParam3 );
    p_stuVector = &M_GetSetParam_stVectorValue( &stParam3 );
    switch( eFuncId )
    {
    case eFunc_VecteurPointSegment:
        {
            MTH_tdxReal xNormOP, xNormV;
            struct MTH3D_tdstVector_ stPVector = *p_stuVector;

            MTH3D_M_vSubVector( &stOMVector, p_stMVector, p_stOVector );

            MTH3D_M_vSubVector(p_stuVector, p_stuVector, p_stOVector);
            if
            (
                MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(p_stuVector), AI_VPAX_xEpsilon)
            )
            {

                MTH3D_M_vNegVector(&stdVector, &stOMVector);
            }
            else
            {

                xNormOP = MTH3D_M_xNormVector(p_stuVector);
                MTH3D_M_vNormalizeVector(p_stuVector, p_stuVector);

                xNormV = MTH3D_M_xDotProductVector(&stOMVector, p_stuVector);

                if ( MTH_M_bLessZero(xNormV) )
                {

                    MTH3D_M_vNegVector(&stdVector, &stOMVector);
                }
                else
                {

                    MTH3D_M_vMulScalarVector(&stvVector, xNormV, p_stuVector);

                    if ( MTH_M_bGreater(xNormV, xNormOP))
                    {

                        MTH3D_M_vSubVector( &stdVector, &stPVector, p_stMVector);
                    }
                    else
                    {

                        MTH3D_M_vSubVector( &stdVector, &stvVector, &stOMVector);
                    }
                }
            }
        }
        break;
    case eFunc_VecteurPointAxe:
        {

            MTH3D_M_vSubVector( &stOMVector, p_stMVector, p_stOVector );

            if
            (
                MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(p_stuVector), AI_VPAX_xEpsilon)
                && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(p_stuVector), AI_VPAX_xEpsilon)
            )
            {

                MTH3D_M_vNullVector(&stdVector);
            }
            else
            {
                MTH_tdxReal xTmp;
                MTH3D_M_vNormalizeVector(p_stuVector, p_stuVector);
                xTmp = MTH3D_M_xDotProductVector(&stOMVector, p_stuVector);
                MTH3D_M_vMulScalarVector(&stvVector, xTmp, p_stuVector);

                MTH3D_M_vSubVector( &stdVector, &stvVector, &stOMVector);
            }
        }
        break;
    default:
        {

            M_AIFatalError(E_uwAIFatalNotValidFunction);
            return(p_stTree);
            break;
        }
    }

    M_Full_GetSetParam_p_stVertex( p_stValue, &stdVector );
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stCode4LitPositionZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    struct COL_tdstCollideObject_* hGeoObj;
    int lZoneNumber;
    struct MTH3D_tdstVector_ stVectorMin;
    short xMaxPoint;
    short xMinPoint;
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_LitPositionZDM:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitPositionZDE:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    case eFunc_LitPositionZDD:
        hGeoObj = fn_hGetCollideZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    if (hGeoObj != NULL) {
        switch (*hGeoObj->d_xListOfElementsTypes) {
        case 7:
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, hGeoObj->d_stListOfPoints);
            p_stValue->eType = E_vt_Vector;
            return p_stTree;
        case 8:
            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVectorMin);
            p_stValue->eType = E_vt_Vector;
            return p_stTree;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4VitesseHorizontaleDuPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct DNM_stReport* p_stDynamReport;
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport == NULL) {
        return p_stTree;
    }
    switch (eFuncId) {
    case eFunc_VitesseHorizontaleDuPerso:
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Float;
        return p_stTree;
    case eFunc_VitesseVerticaleDuPerso:
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Float;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetDTFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.xValue = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNormalCollideVector(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    struct MTH3D_tdstVector_     stNormalVector;
    struct DNM_stReport      *p_stDynamReport;
    struct DNM_stObstacle    *p_stObstacle = NULL;
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    struct tdstGetSetParam_      stParam;
    unsigned char        ucVarId;
    struct AI_tdstMind_         *p_stMind;
    MTH_tdxReal          xTmp;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MTH3D_M_vNullVector(&stNormalVector);
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    switch ( eFuncId )
    {
    case eFunc_GetNormalCollideVector2:
        {
            long lWhichObstacle;
            M_EvalNextParameter(p_stValue);
            lWhichObstacle = M_GetSetParam_lValue(p_stValue);
            if (fn_bIsTransitionInProgress())
                lWhichObstacle = -1;
            switch ( lWhichObstacle )
            {
            default:
                M_Full_GetSetParam_p_stVertex(p_stValue, &stNormalVector);
                return p_stTree;
                break;
            case 0:
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                break;
            case 1:
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                break;
            case 2:
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                break;
            case 3:
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                break;
            case 4:
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                break;
            case 5:
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                break;
            }
            M_Full_GetSetParam_p_stVertex(p_stValue, DNM_M_p_stObstacleGetNorm(p_stObstacle));
        }
        return p_stTree;
        break;
    case eFunc_GetNormalCollideVector:
    case eFunc_GetNormalSlopeVector:
    case eFunc_GetNormalSlopeVectorAndAngle:
        {
            unsigned long ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);
            if ( (ulSurfState & C_WOT_ulMobile) == C_WOT_ulMobile )
            {
                p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & C_WOT_ulGround) == C_WOT_ulGround )
            {
                p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & C_WOT_ulWall) == C_WOT_ulWall )
            {
                p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & C_WOT_ulWater) == C_WOT_ulWater )
            {
                p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( (ulSurfState & C_WOT_ulCeiling) == C_WOT_ulCeiling )
            {
                p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( ulSurfState == C_WOT_ulNoObstacle )
            {
                p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
                MTH3D_M_vAddVector(&stNormalVector, &stNormalVector, DNM_M_p_stObstacleGetNorm(p_stObstacle));
            }
            if ( !MTH3D_M_bIsNullVector(&stNormalVector) )
            {
                MTH3D_M_vNormalizeVector(&stNormalVector, &stNormalVector);
            }
            if ( eFuncId == eFunc_GetNormalSlopeVector || eFuncId == eFunc_GetNormalSlopeVectorAndAngle )
            {
                struct MTH3D_tdstVector_ stVertical = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE };
                if ( eFuncId == eFunc_GetNormalSlopeVector )
                {
                    M_EvalNextParameter(p_stValue);
                }
                M_vEvalNextVarId(p_stMind, ucVarId);
                xTmp = MTH_M_xMul(MTH_M_xACos(MTH3D_M_xDotProductVector(&stVertical, &stNormalVector)), 57.29578f);
                MTH3D_M_vCrossProductVector(&stVertical, &stNormalVector, &stVertical);
                MTH3D_M_vCrossProductVector(&stNormalVector, &stVertical, &stNormalVector);
                if ( !MTH3D_M_bIsNullVector(&stNormalVector) )
                {
                    MTH3D_M_vNormalizeVector(&stNormalVector, &stNormalVector);
                }
                M_Full_GetSetParam_Float(&stParam, xTmp);
                fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
            }
            M_Full_GetSetParam_p_stVertex(p_stValue, &stNormalVector);
        }
        return p_stTree;
        break;
    default:
        break;
    }
    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stCollideCommunicationFunc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    short wIndex;
    struct tdstCollSet_* _hCollSet;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    wIndex = 0;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    _hCollSet = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_CollSet;
    switch (eFuncId) {
    case eFunc_GetColliderType:
        if (_hCollSet)
            wIndex = fn_ucCollSetGetColliderType(_hCollSet);
        p_stValue->uDummy.uParam.lValue = wIndex; p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_GetColliderActor:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        wIndex = (short)p_stValue->uDummy.uParam.lValue;
        if (_hCollSet) {
            p_stValue->uDummy.uParam.lValue = (fn_stCollSetGetColliderActor(_hCollSet, wIndex) == NULL) ? NULL : ((fn_stCollSetGetColliderActor(_hCollSet, wIndex)->ulTypeOfLinkedObject != 2) ? NULL : (void*)fn_stCollSetGetColliderActor(_hCollSet, wIndex)->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
        } else {
            p_stValue->uDummy.uParam.lValue = NULL; p_stValue->eType = E_vt_Perso;
        }
        break;
    case eFunc_GetColliderVector:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        wIndex = (short)p_stValue->uDummy.uParam.lValue;
        if (_hCollSet)
            p_stValue->uDummy.uParam.stVectorValue = fn_stCollSetGetColliderVector(_hCollSet, wIndex);
        else {
            p_stValue->uDummy.uParam.stVectorValue.xX = 0.0f; p_stValue->uDummy.uParam.stVectorValue.xY = 0.0f; p_stValue->uDummy.uParam.stVectorValue.xZ = 0.0f;
        }
        p_stValue->eType = E_vt_Vector;
        break;
    case eFunc_GetColliderReal:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        wIndex = (short)p_stValue->uDummy.uParam.lValue;
        p_stValue->uDummy.uParam.xValue = _hCollSet ? fn_xCollSetGetColliderReal(_hCollSet, wIndex) : 0.0f; p_stValue->eType = E_vt_Float;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetPersoSighting(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MAT_fn_vGetRotationVectorBaseJ(hNewSuperObjPerso->hGlobalMatrix, &M_GetSetParam_stVectorValue(p_stValue));
    MTH3D_M_vNegVector(&M_GetSetParam_stVectorValue(p_stValue), &M_GetSetParam_stVectorValue(p_stValue));
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_st3DFunc(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned char ucChannel;
    long lGlobalAxis = 1;
    struct MTH3D_tdstVector_ stDstVector;
    struct MAT_tdstTransformation_ *hObjectMatrix;

    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

    MTH3D_M_vNullVector(&stDstVector);

    switch ( eFuncId )
    {
    case eFunc_GetPersoZoomFactor:

        lGlobalAxis = 0;
        break;

    case eFunc_GetModuleRelativePosition:
    case eFunc_GetModuleZoomFactor:

        lGlobalAxis = 0;

    case eFunc_GetModuleAbsolutePosition:
    case eFunc_GetModuleSighting:
    case eFunc_GetModuleHorizon:
    case eFunc_GetModuleBanking:
        {
            struct HIE_tdstSuperObject_ *hChannelSuperObject;

            M_EvalNextParameter(p_stValue);
            ucChannel = M_GetSetParam_lValue(p_stValue);

            if ( ucChannel == C_ucUnknownChannel )
            {
                M_Full_GetSetParam_p_stVertex(p_stValue,&stDstVector);
                return fn_p_stSwapNextParameter(p_stTree);
            }

            hChannelSuperObject = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(hNewSuperObjPerso,3dData)), ucChannel);

            if ( hChannelSuperObject )
            {
                hNewSuperObjPerso = hChannelSuperObject;
            }

            if ( eFuncId == eFunc_GetModuleSighting || eFuncId == eFunc_GetModuleHorizon || eFuncId == eFunc_GetModuleBanking )
            {
                M_EvalNextParameter(p_stValue);
                lGlobalAxis = M_GetSetParam_lValue(p_stValue);
            }
        }
        break;

    case eFunc_GetPersoBanking:
    case eFunc_GetPersoHorizon:

        break;

    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return p_stTree;
        break;
    }

    HIE_fn_vUpdateGlobalMatrix(hNewSuperObjPerso);

    hObjectMatrix = lGlobalAxis ? HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso) : HIE_fn_hGetSuperObjectMatrix(hNewSuperObjPerso);

    switch ( eFuncId )
    {
    case eFunc_GetPersoBanking:
        {
            struct MTH3D_tdstVector_ stV1, stV2;
            struct DNM_stDynamics *p_stDynamic;
            struct tdstDynam_* h_Dynam;

            h_Dynam = M_GetMSHandle (hNewSuperObjPerso,Dynam);
            if ( h_Dynam != 0 )
            {
                p_stDynamic = fn_p_stDynamGetDynamics (h_Dynam);
                if (( p_stDynamic != 0 ) && DNM_M_bDynamicsIsTilt (p_stDynamic))
                {
                    MTH3D_M_vSetVectorElements (& stDstVector , MTH_C_ZERO , MTH_C_ZERO , MTH_C_ONE);
                    break;
                }
            }

            MAT_fn_vGetRotationVectors(hObjectMatrix, &stV1, &stV2, &stDstVector);
        }
        break;

    case eFunc_GetPersoHorizon:

        MAT_fn_vGetRotationVectorBaseI(hObjectMatrix, &stDstVector);
        break;

    case eFunc_GetModuleBanking:
        {
            struct MTH3D_tdstVector_ stV1, stV2;

            MAT_fn_vGetRotationVectors(hObjectMatrix, &stV1, &stV2, &stDstVector);
        }
        break;

    case eFunc_GetModuleHorizon:
        MAT_fn_vGetRotationVectorBaseI(hObjectMatrix, &stDstVector);
        break;

    case eFunc_GetModuleSighting:
        MAT_fn_vGetRotationVectorBaseJ(hObjectMatrix, &stDstVector);

        MTH3D_M_vNegVector(&stDstVector, &stDstVector);
        break;

    case eFunc_GetModuleZoomFactor:
    case eFunc_GetPersoZoomFactor:
        MAT_fn_vGetScale(hObjectMatrix, &stDstVector);
        break;

    case eFunc_GetModuleRelativePosition:
    case eFunc_GetModuleAbsolutePosition:

        MTH3D_M_vCopyVector(&stDstVector, (struct MTH3D_tdstVector_ *)&hObjectMatrix->stTransformMatrix.stCol_3);
        break;

    default:
        break;
    }

    M_Full_GetSetParam_p_stVertex(p_stValue, &stDstVector);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNamesFunc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    switch (eFuncId)
    {
    case eFunc_GetInputEntryName:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        return p_stTree;

    case eFunc_GetFormattedTextInfo:
        {
            unsigned char ucArrayStartCharId, ucArrayEndCharId, ucArrayPosVectorId;
            unsigned char ucMaxNbLines, ucCurrentLine;
            float xScreenWidth;
            char *pszText;
            struct stTfmtStatus_ stStatus;
            struct stTfmtLineResults_ *d_stLineResults;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            pszText = fn_szGetStringFromTextOrStringParam(p_stValue);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            xScreenWidth = M_ReturnParam_xValue(p_stValue);
            ucArrayStartCharId = M_ucVarIdInterpret(p_stTree);
            p_stTree++;
            ucArrayEndCharId = M_ucVarIdInterpret(p_stTree);
            p_stTree++;
            ucArrayPosVectorId = M_ucVarIdInterpret(p_stTree);
            p_stTree++;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            ucMaxNbLines = (unsigned char)M_ReturnParam_lValue(p_stValue);

            d_stLineResults = (struct stTfmtLineResults_ *)alloca(ucMaxNbLines * sizeof(struct stTfmtLineResults_));
            ucMaxNbLines = (unsigned char)TFMT_wPositionModulesAccordingToText(&stStatus, p_SuperObjPerso, pszText, 0, -1, xScreenWidth, d_stLineResults, ucMaxNbLines);

            ucCurrentLine = ucMaxNbLines;
            while (ucCurrentLine--)
            {
                M_Full_GetSetParam_Integer(p_stValue, d_stLineResults[ucCurrentLine].wStartChar);
                if (!fn_ucSetDsgVar(ucArrayStartCharId, ucCurrentLine, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue))
                    break;
                M_Full_GetSetParam_Integer(p_stValue, d_stLineResults[ucCurrentLine].wEndChar);
                if (!fn_ucSetDsgVar(ucArrayEndCharId, ucCurrentLine, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue))
                    break;
                M_Full_GetSetParam_p_stVertex(p_stValue, &d_stLineResults[ucCurrentLine].stLineOrigin);
                if (!fn_ucSetDsgVar(ucArrayPosVectorId, ucCurrentLine, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stValue))
                    break;
            }
            M_Full_GetSetParam_Integer(p_stValue, ucMaxNbLines);
        }
        return p_stTree;

    case eFunc_ScanAsciiKey:
        M_Full_GetSetParam_Integer(p_stValue, IPT_fn_ucScanForAnASCIIKey());
        break;

    case eFunc_GetStringCharAt:
        {
            short wIndexInString, wCpt;
            char *pszString;

            wCpt = 0;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            pszString = fn_szGetStringFromTextOrStringParam(p_stValue);
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            wIndexInString = (short)p_stValue->uDummy.uParam.lValue;
            while (pszString[wCpt] == '/')
            {
                wCpt++;
                while (pszString[wCpt++] != ':');
            }
            wIndexInString += wCpt;
            if (wIndexInString >= 0 && wIndexInString < (short)strlen(pszString))
            {
                M_Full_GetSetParam_Integer(p_stValue, pszString[wIndexInString]);
            }
            else
            {
                M_Full_GetSetParam_Integer(p_stValue, 0);
            }
        }
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCollidePoint(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    struct DNM_stReport* p_stDynamReport;
    unsigned short xMask = 0;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    unsigned int ulSurfState;
    int lWhichObstacle;
    struct DNM_stObstacle* p_stObstacle;
    struct GMT_tdstCollideMaterial_* hCollideMat;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    switch (eFuncId) {
    case eFunc_GetCollideMaterialType:
        if (fn_bIsTransitionInProgress()) {
            M_GetSetParam_ulValue(p_stValue) = 0;
            M_GetSetParam_Type(p_stValue) = E_vt_Mask;
            return p_stTree;
        }
        ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);
        if ((ulSurfState & C_WOT_ulMobile) == C_WOT_ulMobile) {
            p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
            xMask |= fn_xMaskOfObstacle(p_stObstacle);
        }
        if ((ulSurfState & C_WOT_ulGround) == C_WOT_ulGround) {
            p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
            xMask |= fn_xMaskOfObstacle(p_stObstacle);
        }
        if ((ulSurfState & C_WOT_ulWall) == C_WOT_ulWall) {
            p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
            xMask |= fn_xMaskOfObstacle(p_stObstacle);
        }
        if ((ulSurfState & C_WOT_ulWater) == C_WOT_ulWater) {
            p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
            xMask |= fn_xMaskOfObstacle(p_stObstacle);
        }
        if ((ulSurfState & C_WOT_ulCeiling) == C_WOT_ulCeiling) {
            p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
            xMask |= fn_xMaskOfObstacle(p_stObstacle);
        }
        if (ulSurfState == C_WOT_ulNoObstacle) {
            p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
            xMask |= fn_xMaskOfObstacle(p_stObstacle);
        }
        M_GetSetParam_ulValue(p_stValue) = xMask;
        M_GetSetParam_Type(p_stValue) = E_vt_Mask;
        return p_stTree;
    case eFunc_GetCollideMaterialType2:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lWhichObstacle = M_GetSetParam_lValue(p_stValue);
        if (fn_bIsTransitionInProgress())
            lWhichObstacle = 0xFFFF;
        switch (lWhichObstacle) {
        default:
            M_GetSetParam_ulValue(p_stValue) = 0;
            M_GetSetParam_Type(p_stValue) = E_vt_Mask;
            return p_stTree;
        case 0:
            p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
            break;
        case 1:
            p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
            break;
        case 2:
            p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
            break;
        case 3:
            p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
            break;
        case 4:
            p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
            break;
        case 5:
            p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
            break;
        }
        xMask = fn_xMaskOfObstacle(p_stObstacle);
        M_GetSetParam_ulValue(p_stValue) = xMask;
        M_GetSetParam_Type(p_stValue) = E_vt_Mask;
        return p_stTree;
    case eFunc_GetCollidePoint2:
        {
        struct MTH3D_tdstVector_ stVec = {0.0f, 0.0f, 0.0f};
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lWhichObstacle = M_GetSetParam_lValue(p_stValue);
        if (fn_bIsTransitionInProgress())
            lWhichObstacle = 0xFFFF;
        switch (lWhichObstacle) {
        default:
            MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), &stVec);
            M_GetSetParam_Type(p_stValue) = E_vt_Vector;
            return p_stTree;
        case 0:
            p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
            break;
        case 1:
            p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
            break;
        case 2:
            p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
            break;
        case 3:
            p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
            break;
        case 4:
            p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
            break;
        case 5:
            p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
            break;
        }
        MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), DNM_M_p_stObstacleGetContact(p_stObstacle));
        M_GetSetParam_Type(p_stValue) = E_vt_Vector;
        return p_stTree;
        }
    case eFunc_GetHandsCollidePoint:
        {
        struct MTH3D_tdstVector_* p_stCollidePoint = &M_GetSetParam_stVertexValue(p_stValue);
        M_GetSetParam_Type(p_stValue) = E_vt_Vector;
        p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
        if (GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(p_stObstacle), 2)) {
            *p_stCollidePoint = *DNM_M_p_stObstacleGetContact(p_stObstacle);
        } else {
            MTH3D_M_vNullVector(p_stCollidePoint);
        }
        return p_stTree;
        }
    case eFunc_GetCollidePoint:
        MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), DNM_M_p_stObstacleGetContact(DNM_M_p_stReportGetObstacle(p_stDynamReport)));
        M_GetSetParam_Type(p_stValue) = E_vt_Vector;
        return p_stTree;
    case eFunc_GetCollideRate2:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        switch (M_GetSetParam_lValue(p_stValue)) {
        default:
            M_GetSetParam_xValue(p_stValue) = 0.0f;
            M_GetSetParam_Type(p_stValue) = E_vt_Float;
            return p_stTree;
        case 0:
            p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
            break;
        case 1:
            p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
            break;
        case 2:
            p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
            break;
        case 3:
            p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
            break;
        case 4:
            p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
            break;
        case 5:
            p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
            break;
        }
        M_GetSetParam_xValue(p_stValue) = DNM_M_xObstacleGetRate(p_stObstacle);
        M_GetSetParam_Type(p_stValue) = E_vt_Float;
        return p_stTree;
    case eFunc_GetCollideRate:
        M_GetSetParam_xValue(p_stValue) = 1.0f; M_GetSetParam_Type(p_stValue) = E_vt_Float;
        p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
        M_GetSetParam_xValue(p_stValue) = DNM_M_xObstacleGetRate(p_stObstacle);
        M_GetSetParam_Type(p_stValue) = E_vt_Float;
        return p_stTree;
    case eFunc_GetCollideMaterialDirection:
        {
        struct MTH3D_tdstVector_ stNullVector;
        stNullVector.xX = 0.0f; stNullVector.xY = 0.0f; stNullVector.xZ = 0.0f;
        if (fn_bIsTransitionInProgress()) {
            MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), &stNullVector);
            M_GetSetParam_Type(p_stValue) = E_vt_Vector;
            return p_stTree;
        }
        hCollideMat = GMT_fn_hGetCollideMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)));
        if (hCollideMat != NULL && hCollideMat != (struct GMT_tdstCollideMaterial_*)-1) {
            MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), GMT_fn_p_stGetCollideMaterialDirectionHandle(hCollideMat));
            M_GetSetParam_Type(p_stValue) = E_vt_Vector;
        } else {
            MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), &stNullVector); M_GetSetParam_Type(p_stValue) = E_vt_Vector;
        }
        return p_stTree;
        }
    case eFunc_GetCollideMaterialCoeff:
        if (fn_bIsTransitionInProgress()) {
            M_GetSetParam_xValue(p_stValue) = 0.0f;
            M_GetSetParam_Type(p_stValue) = E_vt_Float;
            return p_stTree;
        }
        hCollideMat = GMT_fn_hGetCollideMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)));
        if (hCollideMat != NULL && hCollideMat != (struct GMT_tdstCollideMaterial_*)-1) {
            M_GetSetParam_xValue(p_stValue) = GMT_fn_xGetCollideMaterialCoeff(hCollideMat); M_GetSetParam_Type(p_stValue) = E_vt_Float;
        } else {
            M_GetSetParam_xValue(p_stValue) = 0.0f; M_GetSetParam_Type(p_stValue) = E_vt_Float;
        }
        return p_stTree;
    case eFunc_GetCollideMaterialTypeForAi:
        if (fn_bIsTransitionInProgress()) {
            M_GetSetParam_lValue(p_stValue) = 0;
            M_GetSetParam_Type(p_stValue) = E_vt_Integer;
            return p_stTree;
        }
        hCollideMat = GMT_fn_hGetCollideMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)));
        if (hCollideMat != NULL && hCollideMat != (struct GMT_tdstCollideMaterial_*)-1) {
            M_GetSetParam_lValue(p_stValue) = GMT_fn_wGetCollideMaterialTypeForAi(hCollideMat); M_GetSetParam_Type(p_stValue) = E_vt_Integer;
        } else {
            M_GetSetParam_lValue(p_stValue) = 0; M_GetSetParam_Type(p_stValue) = E_vt_Integer;
        }
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetLastCollisionActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* p_SuperObjPersoTreated;
    struct HIE_tdstSuperObject_* p_SuperObjCollidedActor;
    struct tdstGetSetParam_ stParam;
    eFuncId = p_stTree[-1].uDummy.uId.eFuncId;
    if (eFuncId == eFunc_GetLastCollisionActor) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_SuperObjPersoTreated = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
        p_SuperObjCollidedActor = fn_hSuperObjectGetLastCollidedCharacter(p_SuperObjPersoTreated);
        p_stValue->uDummy.uParam.lValue = (p_SuperObjCollidedActor == NULL) ? NULL : ((p_SuperObjCollidedActor->ulTypeOfLinkedObject != 2) ? NULL : (void*)p_SuperObjCollidedActor->hLinkedObject.p_stCharacter);
        p_stValue->eType = E_vt_Perso;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCollision(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	struct MTH3D_tdstVector_ *p_stPoint;
	struct MTH3D_tdstVector_ *p_stVector,stVectorSave;
	unsigned long ulMode;
	int	bCompute = FALSE;

	M_EvalNextParameter(p_stValue);
	p_stPoint=&M_GetSetParam_stVectorValue(p_stValue);
	if (!MTH3D_M_bEqualVector (&g_stCollideParameterPoint,p_stPoint))
	{
		MTH3D_M_vCopyVector (&g_stCollideParameterPoint,p_stPoint);
		bCompute = TRUE;
	}

	M_EvalNextParameter(p_stValue);
	p_stVector=&M_GetSetParam_stVectorValue(p_stValue);
	if (!MTH3D_M_bEqualVector (&g_stCollideParameterVector,p_stVector))
	{
		MTH3D_M_vCopyVector (&g_stCollideParameterVector,p_stVector);
		bCompute = TRUE;
	}

	M_EvalNextParameter(p_stValue);
	ulMode=M_GetSetParam_ulValue (p_stValue);

	if (bCompute ||
		g_ulCollideTimeCounter != g_stEngineStructure.stEngineTimer.ulCurrentTimerCount ||
		g_ulMode != ulMode ||
		g_ulTypeMode != 2
	)
	{
		MTH3D_M_vCopyVector (&stVectorSave,&g_stCollideParameterVector);
		g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
		g_ulMode = ulMode;
		g_ulTypeMode = 2;
		g_xMask = 0;
		fn_vComputeCollideResult (p_SuperObjPerso);
		MTH3D_M_vCopyVector (&g_stCollideParameterVector,&stVectorSave);
	}

	switch (eFuncId)
	{
		case eFunc_GetCollisionPoint:
		M_Full_GetSetParam_p_stVertex(p_stValue,&g_stCollideResultPoint);
		break;

		case eFunc_GetCollisionVector:
		M_Full_GetSetParam_p_stVertex(p_stValue,&g_stCollideResultVector);
		break;

		case eFunc_GetCollisionPerso:
		M_Full_GetSetParam_Perso(p_stValue,g_hSuperObjectHit);
		break;

		default:
break;
	}

	g_ulOverRideRayTraceSpoMask = HIE_C_Flag_ulNotHitByRayTrace;

	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetCollisionWithCollideMaterial(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ *p_stPoint;
    struct MTH3D_tdstVector_ *p_stVector,stVectorSave;
    unsigned long ulMode;
    unsigned long xTestedMask;
    int	bCompute = FALSE;

    M_EvalNextParameter(p_stValue);
    p_stPoint=&M_GetSetParam_stVectorValue(p_stValue);
    if (!MTH3D_M_bEqualVector (&g_stCollideParameterPoint,p_stPoint))
    {
        MTH3D_M_vCopyVector (&g_stCollideParameterPoint,p_stPoint);
        bCompute = TRUE;
    }

    M_EvalNextParameter(p_stValue);
    p_stVector=&M_GetSetParam_stVectorValue(p_stValue);
    if (!MTH3D_M_bEqualVector (&g_stCollideParameterVector,p_stVector))
    {
        MTH3D_M_vCopyVector (&g_stCollideParameterVector,p_stVector);
        bCompute = TRUE;
    }

    if (!fn_bIsTransitionInProgress())
    {

        M_EvalNextParameter(p_stValue);
        ulMode=M_GetSetParam_ulValue (p_stValue);

        M_EvalNextParameter(p_stValue);
        xTestedMask = (unsigned long) M_GetSetParam_xMaskValue(p_stValue);

        if (bCompute ||
        g_ulCollideTimeCounter != g_stEngineStructure.stEngineTimer.ulCurrentTimerCount ||
        g_ulMode != ulMode ||
        g_ulTypeMode != 1
        )
        {
            MTH3D_M_vCopyVector (&stVectorSave,&g_stCollideParameterVector);
            g_xMask = xTestedMask;
            g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            g_ulMode = ulMode;
            g_ulTypeMode = 1;
            fn_vComputeCollideResult (p_SuperObjPerso);
            MTH3D_M_vCopyVector (&g_stCollideParameterVector,&stVectorSave);
            g_xMask = 0;
        }
    }

    g_ulOverRideRayTraceSpoMask = HIE_C_Flag_ulNotHitByRayTrace;

    M_Full_GetSetParam_p_stVertex(p_stValue,&g_stCollideResultPoint);
    return(p_stTree);
}

struct tdstNodeInterpret_ *fn_p_stGetFirstCollisionInfo(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct tdstGetSetParam_ stParam;
	struct MTH3D_tdstVector_ stVectorSave;
	unsigned long ulMaterialId;
	unsigned long ulMode;
	unsigned char ucVarId;
	struct AI_tdstMind_ *p_stMind;
	struct tdstEngineObject_ *p_stEngineObject;

	M_EvalNextParameter(&stParam);
	MTH3D_M_vCopyVector(&g_stCollideParameterPoint, &M_GetSetParam_stVertexValue(&stParam));
	M_EvalNextParameter(&stParam);
	MTH3D_M_vCopyVector(&g_stCollideParameterVector, &M_GetSetParam_stVectorValue(&stParam));
	M_EvalNextParameter(&stParam);
	ulMode = M_GetSetParam_ulValue(&stParam);
	MTH3D_M_vCopyVector(&stVectorSave, &g_stCollideParameterVector);
	g_xMask = 0;
	g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
	g_ulMode = ulMode;
	g_ulTypeMode = 1;
	fn_vComputeCollideResult(p_SuperObjPerso);
	MTH3D_M_vCopyVector(&g_stCollideParameterVector, &stVectorSave);
	g_xMask = 0;
	if ((g_hColMatHit != NULL) && (g_hColMatHit != (struct GMT_tdstCollideMaterial_*)-1))
		ulMaterialId = GMT_fn_hGetCollideMaterialIdentifier(g_hColMatHit);
	else
		ulMaterialId = 0;
	g_ulOverRideRayTraceSpoMask = 0x40;

	M_vEvalNextVarId(p_stMind, ucVarId);
	stParam.uDummy.uParam.ulValue = ulMaterialId;
	stParam.eType = E_vt_Mask;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_vEvalNextVarId(p_stMind, ucVarId);
	MTH3D_M_vCopyVector(&stParam.uDummy.uParam.stVectorValue, &g_stCollideResultPoint);
	stParam.eType = E_vt_Vector;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_vEvalNextVarId(p_stMind, ucVarId);
	MTH3D_M_vCopyVector(&stParam.uDummy.uParam.stVectorValue, &g_stCollideResultVector);
	stParam.eType = E_vt_Vector;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_vEvalNextVarId(p_stMind, ucVarId);
	if (g_hSuperObjectHit == NULL)
		stParam.uDummy.uParam.p_stEngObjValue = NULL;
	else
	{
		p_stEngineObject = M_GetEngineObject(g_hSuperObjectHit);
		stParam.uDummy.uParam.p_stEngObjValue = p_stEngineObject;
	}
	stParam.eType = E_vt_Perso;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_Full_GetSetParam_Integer(p_stValue, (g_hSuperObjectHit != NULL));
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stComputeRebondVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    float xDot, xCoef, xNorm;
    struct MTH3D_tdstVector_ stInitVector;
    struct MTH3D_tdstVector_ stNormalVector;
    struct MTH3D_tdstVector_ stReactionVector;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stInitVector = p_stValue->uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stNormalVector = p_stValue->uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    if (p_stValue->eType == E_vt_Float) { xNorm = p_stValue->uDummy.uParam.xValue; } else { xNorm = (float)p_stValue->uDummy.uParam.lValue; }
    xDot = MTH3D_M_xDotProductVector(&stInitVector, &stNormalVector);
    xCoef = -2.0f * xDot;
    MTH3D_M_vMulScalarVector(&stReactionVector, xCoef, &stNormalVector);
    MTH3D_M_vAddVector(&stReactionVector, &stReactionVector, &stInitVector);
    MTH3D_M_vMulScalarVector(&stReactionVector, xNorm, &stReactionVector);
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stReactionVector);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stVectorAndAngle(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	unsigned char		ucPlan;
	ACP_tdxBool bASourceVectorIsNull = FALSE;

	struct MTH3D_tdstVector_	stVectorU, stVectorV;
	struct MTH3D_tdstVector_	stOrthVector;
	MTH_tdxReal xSin;
	MTH_tdxReal			xCos,xAngle,xTmp;

#define VectorNul(v) ( MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(&v), 1.0e-5f) && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(&v), 1.0e-5f) && MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetZofVector(&v), 1.0e-5f) )

	M_EvalNextParameter(p_stValue);
	stVectorU = M_GetSetParam_stVectorValue(p_stValue);

	M_EvalNextParameter(p_stValue);
	stVectorV = M_GetSetParam_stVectorValue(p_stValue);

	if (VectorNul(stVectorU))
		bASourceVectorIsNull = TRUE;
	else
		MTH3D_M_vQuickNormalizeVector(&stVectorU, &stVectorU);
	if (VectorNul(stVectorV))
		bASourceVectorIsNull = TRUE;
	else
		MTH3D_M_vQuickNormalizeVector(&stVectorV, &stVectorV);

	switch (eFuncId)
	{
	case eFunc_VectorAngle :
		if ( bASourceVectorIsNull )
		{

			p_stTree = fn_p_stSkipThisArgument(p_stTree);

			xAngle = MTH_C_ZERO;
		}
		else
		{

			M_EvalNextParameter(p_stValue);
			ucPlan = M_GetSetParam_ucValue(p_stValue);

			xCos = MTH3D_M_xDotProductVector(&stVectorU,&stVectorV);
			if ( MTH_M_bGreater(xCos,MTH_C_ONE) )
				xCos = MTH_C_ONE;
			else if ( MTH_M_bLess(xCos,MTH_C_MinusONE) )
				xCos = MTH_C_MinusONE;
			xAngle = (float)acos(xCos);

			switch ( ucPlan )
			{
			case C_ucPlanxOy :
				xTmp = MTH_M_xSub(MTH_M_xMul(stVectorU.xX,stVectorV.xY), MTH_M_xMul(stVectorU.xY,stVectorV.xX));
				if ( MTH_M_bLessZero(xTmp) )
					xAngle = MTH_M_xNeg(xAngle);
				break;

			case C_ucPlanyOz :
				xTmp = MTH_M_xSub(MTH_M_xMul(stVectorU.xY,stVectorV.xZ), MTH_M_xMul(stVectorU.xZ,stVectorV.xY)) ;
				if ( MTH_M_bLessZero(xTmp) )
					xAngle = MTH_M_xNeg(xAngle);
				break;

			case C_ucPlanzOx :
				xTmp = MTH_M_xSub(MTH_M_xMul(stVectorU.xZ,stVectorV.xX), MTH_M_xMul(stVectorU.xX,stVectorV.xZ)) ;
				if ( MTH_M_bLessZero(xTmp) )
					xAngle = MTH_M_xNeg(xAngle);
			}
			xAngle = MTH_M_xRadToDeg(xAngle);
		}
		M_Full_GetSetParam_Float(p_stValue, xAngle);
		break;

	case eFunc_VectorCos :
		if ( bASourceVectorIsNull )
		{

			xCos = MTH_C_ONE;
		}
		else
		{

			xCos = MTH3D_M_xDotProductVector(&stVectorU,&stVectorV);

			if ( MTH_M_bGreater(xCos,MTH_C_ONE) )
				xCos = MTH_C_ONE;
			else if ( MTH_M_bLess(xCos,MTH_C_MinusONE) )
				xCos = MTH_C_MinusONE;
		}
		M_Full_GetSetParam_Float(p_stValue,xCos);
		break;

	case eFunc_VectorSin :
		if ( bASourceVectorIsNull )
		{

			p_stTree = fn_p_stSkipThisArgument(p_stTree);

			xSin = MTH_C_ZERO;
		}
		else
		{

			M_EvalNextParameter(p_stValue);
			ucPlan = M_GetSetParam_ucValue(p_stValue);

			MTH3D_M_vCrossProductVectorWithoutBuffer(&stOrthVector,&stVectorU,&stVectorV);
			xSin = MTH3D_M_xQuickNormVector(&stOrthVector);

			switch (ucPlan)
			{
			case C_ucPlanxOy :
				if ( MTH_M_bLessZero(MTH3D_M_xGetZofVector(&stOrthVector)) )
					xSin = MTH_M_xNeg(xSin);
				break;

			case C_ucPlanyOz :
				if ( MTH_M_bLessZero(MTH3D_M_xGetXofVector(&stOrthVector)) )
					xSin = MTH_M_xNeg(xSin);
				break;

			case C_ucPlanzOx :
				if ( MTH_M_bLessZero(MTH3D_M_xGetYofVector(&stOrthVector)) )
					xSin = MTH_M_xNeg(xSin);

			default :
				break;
			}

			if ( MTH_M_bGreater(xSin,MTH_C_ONE) )
				xSin = MTH_C_ONE;
			else if ( MTH_M_bLess(xSin,MTH_C_MinusONE) )
				xSin = MTH_C_MinusONE;
		}
		M_Full_GetSetParam_Float(p_stValue,xSin);

	default :
		break;
	}
	return p_stTree;
	#undef VectorNul
}

struct tdstNodeInterpret_ *__cdecl fn_p_GetMechanicParameter(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct DNM_stDynamics     *pstDynamic;
    MS_tdxHandleToDynam   h_Dynam;
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    MTH_tdxReal           xNulValue = MTH_C_ZERO;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
    if (!h_Dynam || !fn_p_stDynamGetDynamics(h_Dynam))
    {
        M_Full_GetSetParam_Float ( p_stValue, xNulValue );
        return (p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eFuncId)
    {
    case eFunc_GetMechanicGravityFactor:
        {
            MTH_tdxReal xGravity = DNM_M_xDynamicsGetGravityFactor (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xGravity );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicSlide:
        {
            MTH_tdxReal xSlide = DNM_M_xDynamicsGetSlide (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlide );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicRebound:
        {
            MTH_tdxReal xRebound = DNM_M_xDynamicsGetRebound (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xRebound );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicSlopeLimit:
        {
            MTH_tdxReal xSlopeLimit = MTH_M_xTan (MTH_M_xDegToRad (DNM_M_xDynamicsGetSlopeLimit (pstDynamic)));
            M_Full_GetSetParam_Float ( p_stValue, xSlopeLimit );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicInertiaX:
        {
            MTH_tdxReal xInertiaX = DNM_M_xDynamicsGetInertiaFactorX (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xInertiaX );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicInertiaY:
        {
            MTH_tdxReal xInertiaY = DNM_M_xDynamicsGetInertiaFactorY (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xInertiaY );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicInertiaZ:
        {
            MTH_tdxReal xInertiaZ = DNM_M_xDynamicsGetInertiaFactorZ (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xInertiaZ );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicTiltIntensity:
        {
            MTH_tdxReal xTiltIntensity = DNM_M_xDynamicsGetTiltIntensity (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xTiltIntensity );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicTiltInertia:
        {
            MTH_tdxReal xTiltInertia = DNM_M_xDynamicsGetTiltInertia (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xTiltInertia );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicTiltOrigin:
        {
            MTH_tdxReal xTiltOrigin = DNM_M_xDynamicsGetTiltOrigin (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xTiltOrigin );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicMaxSpeed:
        {
            struct MTH3D_tdstVector_ stSpeedLimit;
            MTH3D_M_vCopyVector ( &stSpeedLimit, DNM_M_pDynamicsGetMaxSpeed (pstDynamic) );
            M_Full_GetSetParam_p_stVertex (p_stValue,&stSpeedLimit);
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicStreamPriority:
        {
            MTH_tdxReal xStreamPriority = DNM_M_xDynamicsGetStreamPriority (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xStreamPriority );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicStreamSpeed:
        {
            struct MTH3D_tdstVector_ stStreamSpeed;
            MTH3D_M_vCopyVector ( &stStreamSpeed, DNM_M_pDynamicsGetStreamSpeed (pstDynamic) );
            M_Full_GetSetParam_p_stVertex (p_stValue,&stStreamSpeed);
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicStreamFactor:
        {
            MTH_tdxReal xStreamFactor = DNM_M_xDynamicsGetStreamFactor (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xStreamFactor );
        }
        return (p_stTree);
        break;

    case eFunc_GetSlideFactorX:
        {
            MTH_tdxReal xSlideFactorX = DNM_M_xDynamicsGetSlideFactorX (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlideFactorX );
        }
        return (p_stTree);
        break;

    case eFunc_GetSlideFactorY:
        {
            MTH_tdxReal xSlideFactorY = DNM_M_xDynamicsGetSlideFactorY (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlideFactorY );
        }
        return (p_stTree);
        break;

    case eFunc_GetSlideFactorZ:
        {
            MTH_tdxReal xSlideFactorZ = DNM_M_xDynamicsGetSlideFactorZ (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlideFactorZ );
        }
        return (p_stTree);
        break;

    case eFunc_GetSpeedAnim:
        M_Full_GetSetParam_p_stVertex (p_stValue,DNM_M_p_stDynamicsGetSpeedAnim (pstDynamic));
        return (p_stTree);
        break;

    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_GetCollidedSPO(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct DNM_stReport* p_stDynamReport;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* p_CollidedSPO;
    enum tdeFuncId_ param0;
    p_CollidedSPO = NULL;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(63), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam == NULL) {
        return p_stTree;
    }
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport != NULL) {
        param0 = p_stTree[-1].uDummy.uId.eFuncId;
        switch (param0) {
        case eFunc_GetSPO_GetCollidedSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 1) == 1) {
                p_CollidedSPO = p_stDynamReport->m_stGround.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedWallSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 4) == 4) {
                p_CollidedSPO = p_stDynamReport->m_stWall.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedCeilingSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 16) == 16) {
                p_CollidedSPO = p_stDynamReport->m_stCeil.mp_stSupObj;
            }
            break;
        default:
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = p_CollidedSPO;
    p_stValue->eType = E_vt_SuperObject;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetHierarchyLink(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* hFather;
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_Dynam = (struct tdstDynam_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam == NULL || fn_p_stDynamGetDynamics(h_Dynam) == NULL) {
        return p_stTree;
    }
    fn_p_stDynamGetDynamics(h_Dynam);
    switch (eFuncId) {
    case eFunc_HierGetFather:
        hFather = hNewSuperObjPerso;
        do {
            hFather = hFather->hFatherDyn;
        } while (hFather != NULL && hFather->ulTypeOfLinkedObject != 2);
        p_stValue->uDummy.uParam.lValue = (hFather == NULL) ? NULL : ((hFather->ulTypeOfLinkedObject != 2) ? NULL : (void*)hFather->hLinkedObject.p_stCharacter);
        p_stValue->eType = E_vt_Perso;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_GetPriviligedActivationZdx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct tdstGetSetParam_					stParam;
	struct HIE_tdstSuperObject_*		hPerso;
	long							lZoneNumber;
	tdeCollSetPrivilegedActivation	ePrivilege;
	enum tdeFuncId_					eFuncId = M_eFuncIdInterpret(p_stTree-1);
	struct tdstCollSet_* hCollSet;

  fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hPerso);

	hCollSet = M_GetMSHandle(hPerso,CollSet);

	M_EvalNextParameter( &stParam );
	lZoneNumber = (long) M_GetSetParam_lZDMIdValue( &stParam );
	lZoneNumber--;

	switch( eFuncId )
	{
	case eFunc_GetActivationZDD:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZdd, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;

	case eFunc_GetActivationZDM:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZdm, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;
	case eFunc_GetActivationZDE:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZde, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;
	case eFunc_GetActivationZDR:
		ePrivilege = CS_fn_eGetPrivilegedActivationZone( C_ucTypeZdr, hCollSet, (unsigned short)lZoneNumber );
		M_Full_GetSetParam_Integer(p_stValue, (unsigned short)ePrivilege);
		break;

	default:

		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return(p_stTree);
		break;
	}

	return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_GetComputationFrequency(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct HIE_tdstSuperObject_ *hPerso;
    unsigned char        ucFrequency;
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    switch( eFuncId )
    {
    case eFunc_GetBrainFrequency:
        ucFrequency = fn_uc3dDataGetBrainComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetCollisionFrequency:
        ucFrequency = fn_ucCollSetGetCollComputeFrequency( M_GetMSHandle(hPerso,CollSet) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetLightFrequency:
        ucFrequency = fn_uc3dDataGetLightComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return(p_stTree);
        break;
    }

    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_GetCustomValuesFunc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    short xIndex;
    enum tdeFuncId_ eFuncId;
    struct MTH3D_tdstVector_ stTmpVec;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xIndex = (short)stParam.uDummy.uParam.lValue;
    switch (eFuncId) {
    case eFunc_GetOneCustomFloat:
        p_stValue->uDummy.uParam.xValue = fn_xStandardGameGetCustomFloatSO(hPerso, xIndex);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_GetOneCustomLong:
        p_stValue->uDummy.uParam.lValue = fn_lStandardGameGetCustomLongSO(hPerso, xIndex);
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_GetOneCustomVector:
        fn_vStandardGameGetCustomVectorSO(hPerso, xIndex, &stTmpVec);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stTmpVec);
        p_stValue->eType = E_vt_Vector;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_ComputeJumpImpulsion(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    struct HIE_tdstSuperObject_  *hPerso;
    struct tdstGetSetParam_    stParam;
    struct MTH3D_tdstVector_      stStartPosition;
    struct MTH3D_tdstVector_      stEndPosition;
    struct MTH3D_tdstVector_      stImpulsion;
    struct MTH3D_tdstVector_      stNullVector;
    MTH_tdxReal           xDeltaZ;
    MTH_tdxReal           xZmax;
    MTH_tdxReal           xG;
    MTH_tdxReal           xDelta;
    MTH_tdxReal           xt;
    MTH_tdxReal           xa, xb, xc;
    struct DNM_stDynamics     *p_stDynamic;
    void                 *h_Dynam;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    MTH3D_M_vNullVector(&stNullVector);

    M_EvalNextParameter(&stParam);
    stStartPosition = M_GetSetParam_stVectorValue(&stParam);

    M_EvalNextParameter(&stParam);
    stEndPosition = M_GetSetParam_stVectorValue(&stParam);

    M_EvalNextParameter(&stParam);
    xDeltaZ = M_ReturnParam_xValue(&stParam);

    if (MTH_M_bLessEqual(xDeltaZ, MTH_C_ZERO))
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    xZmax = MTH_M_xAdd(xDeltaZ, MTH3D_M_xGetZofVector(&stEndPosition));
    if (MTH_M_bLess(xZmax, MTH3D_M_xGetZofVector(&stStartPosition)))
        xZmax = MTH_M_xAdd(xDeltaZ, MTH3D_M_xGetZofVector(&stStartPosition));

    MTH3D_M_vNullVector(&stImpulsion);
    MTH3D_M_vNullVector(&stNullVector);
    M_Full_GetSetParam_p_stVertex(p_stValue, &stImpulsion);

    h_Dynam = M_GetMSHandle(hPerso,Dynam);
    if (!h_Dynam)
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }
    p_stDynamic = (struct DNM_stDynamics *)fn_p_stDynamGetDynamics(h_Dynam);
    if (!p_stDynamic)
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    xG = DNM_M_xDynamicsGetGravityFactor(p_stDynamic);
    if (MTH_M_bIsNull(xG))
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    MTH3D_M_vSetZofVector(&stImpulsion, MTH_M_xSqrt(MTH_M_xMul(MTH_M_xMul(MTH_M_xSub(xZmax, MTH3D_M_xGetZofVector(&stStartPosition)), MTH_C_2), xG)));

    xa = MTH_M_xMul(xG, MTH_C_MinusInv2);
    xb = MTH3D_M_xGetZofVector(&stImpulsion);
    xc = MTH_M_xSub(MTH3D_M_xGetZofVector(&stStartPosition), MTH3D_M_xGetZofVector(&stEndPosition));
    xDelta = MTH_M_xTrinomeDelta(xa, xb, xc);
    if (MTH_M_bLess(xDelta, MTH_C_ZERO))
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    xt = MTH_M_xDiv(MTH_M_xSub(MTH_M_xNeg(xb), MTH_M_xSqrt(xDelta)), MTH_M_xMul(MTH_C_2, xa));

    MTH3D_M_vSetXofVector(&stImpulsion, MTH_M_xDiv(MTH_M_xSub(MTH3D_M_xGetXofVector(&stEndPosition), MTH3D_M_xGetXofVector(&stStartPosition)), xt));

    MTH3D_M_vSetYofVector(&stImpulsion, MTH_M_xDiv(MTH_M_xSub(MTH3D_M_xGetYofVector(&stEndPosition), MTH3D_M_xGetYofVector(&stStartPosition)), xt));

    if (g_iNewImpulseTribe)
    {
        xZmax = MTH_M_xAdd(xZmax, MTH_M_xMul(MTH3D_M_xGetZofVector(&stImpulsion), 0.08f));
        MTH3D_M_vSetZofVector(&stImpulsion, MTH_M_xSqrt(MTH_M_xMul(MTH_M_xMul(MTH_M_xSub(xZmax, MTH3D_M_xGetZofVector(&stStartPosition)), MTH_C_2), xG)));
    }

    M_Full_GetSetParam_p_stVertex(p_stValue, &stImpulsion);
    return (p_stTree);
}

struct tdstNodeInterpret_ *fn_p_GetBooleanInArray(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_             eFuncId = M_eFuncIdInterpret(p_stTree-1);
    struct AI_tdstMind_ *               p_stMind;
    unsigned char               ucArrayId;
    unsigned long               ulFirstIndex;
    unsigned long               ulIndexFirstLong;
    unsigned long               ulIndexFirstBit;

    M_vEvalNextVarId(p_stMind, ucArrayId);

    M_EvalNextParameter(p_stValue);
    ulFirstIndex = M_GetSetParam_lValue(p_stValue);

    ulFirstIndex--;

    ulIndexFirstLong = (ulFirstIndex >> 5);
    ulIndexFirstBit	 = (ulFirstIndex & 31);

    M_Full_GetSetParam_Integer(p_stValue, 0);

    switch (eFuncId)
    {
    case eFunc_GetBooleanInArray:
        {
            if (fn_ucGetDsgVar(ucArrayId, (unsigned char)ulIndexFirstLong, p_stMind, p_stValue)
                == 1)
            {
                unsigned long ulValue = M_GetSetParam_lValue(p_stValue);

                M_Full_GetSetParam_Integer(p_stValue, (ulValue & (1 << ulIndexFirstBit)) ? 1 : 0);
            }
            break;
        }
    case eFunc_GetNumberOfBooleanInArray:
        {
            unsigned long ulLastIndex;
            unsigned long ulIndexLastLong;
            unsigned long ulIndexLastBit;
            unsigned long ulNumberOfBits;
            unsigned long ulIndexLong;

            M_EvalNextParameter(p_stValue);
            ulLastIndex = M_GetSetParam_lValue(p_stValue);
            ulLastIndex--;

            ulIndexLastLong = (ulLastIndex >> 5);
            ulIndexLastBit  = (ulLastIndex & 31);

            ulNumberOfBits = 0;
            for (ulIndexLong = ulIndexFirstLong; ulIndexLong <= ulIndexLastLong; ulIndexLong++)
            {
                if (fn_ucGetDsgVar(ucArrayId, (unsigned char)ulIndexLong, p_stMind, p_stValue)
                    == 1)
                {
                    unsigned long ulValue     = M_GetSetParam_lValue(p_stValue);
                    unsigned long ulFirstBit  = (ulIndexLong == ulIndexFirstLong ? ulIndexFirstBit : 0);
                    unsigned long ulLastBit   = (ulIndexLong == ulIndexLastLong  ? ulIndexLastBit  : 31);
                    unsigned long ulIndexBit;

                    for (ulIndexBit = ulFirstBit; ulIndexBit <= ulLastBit; ulIndexBit++)
                    {
                        if (ulValue & (1 << ulIndexBit))      ulNumberOfBits++;
                    }
                }
            }
            M_Full_GetSetParam_Integer(p_stValue, ulNumberOfBits);
            break;
        }

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return (p_stTree);
        break;
    }
    return (p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetButtonName(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stValue->uDummy.uParam.lValue = IPT_fn_szGetStringOf((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue); p_stValue->eType = E_vt_String;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetDriversAvailable(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCurrentLanguageId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = g_stEngineStructure.ucCurrentLanguage; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbLanguages(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = g_stEngineStructure.ucNbLanguages; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetLanguageText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stValue->uDummy.uParam.lValue = g_stEngineStructure.p_stLanguageTable[stParam.uDummy.uParam.lValue].szLanguageText; p_stValue->eType = E_vt_String;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTextToInt(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    char* pszString;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pszString = fn_szGetStringFromTextOrStringParam(&stParam);
    p_stValue->uDummy.uParam.lValue = atoi(pszString); p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbAvailableResolution(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, GLI_fn_lGetNumberOfDisplayModes());

    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetCurrentResolution(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, GLI_fn_lGetCurrentDisplayMode());

    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stSaveCurrentResolution(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, GLI_fn_iSaveCurrentDisplayMode());

    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stIsDisplayModeAvailable(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    M_EvalNextParameter(p_stValue);
    M_Full_GetSetParam_Integer(p_stValue, GLI_lIsDisplayModeAvailable(M_GetSetParam_lValue(p_stValue)));

    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stGetNameResolution(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	long	lValue;
	static char	szName[60];

    M_EvalNextParameter(p_stValue);
    lValue = M_GetSetParam_lValue(p_stValue);

    GLI_fn_lGetDisplayModeDescription(lValue, szName);
    M_Full_GetSetParam_String(p_stValue, szName);

    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetBrightness(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue, GLI_fn_lGetBrightness());
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetVideoOptions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 1;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetMSSoundValues(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdstMSSound_* hMSSound;
    unsigned int ulValue;
    int xSndValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    hMSSound = hPerso->hLinkedObject.p_stCharacter->h_MSSound;
    if (hMSSound != NULL) {
        switch (eFuncId) {
        case eFunc_GetSaturationDistance:
            xSndValue = fn_xMSSoundGetSaturationDistance(hMSSound);
            ulValue = xSndValue >> 16;
            break;
        case eFunc_GetBackgroundDistance:
            xSndValue = fn_xMSSoundGetBackGroundDistance(hMSSound);
            ulValue = xSndValue >> 16;
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = ulValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetStdGameLimit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdstStandardGame_* hStdGame;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    hStdGame = hPerso->hLinkedObject.p_stCharacter->h_StandardGame;
    if (hStdGame != NULL) {
        switch (eFuncId) {
        case eFunc_GetTooFarLimit:
            ulValue = hStdGame->ucTooFarLimit;
            break;
        case eFunc_GetTransparencyZoneMin:
            ulValue = hStdGame->ucTransparencyZoneMin;
            break;
        case eFunc_GetTransparencyZoneMax:
            ulValue = hStdGame->ucTransparencyZoneMax;
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = ulValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCurrentFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdst3dData_* h3dData;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    h3dData = hPerso->hLinkedObject.p_stCharacter->h_3dData;
    if (h3dData != NULL) {
        switch (eFuncId) {
        case eFunc_GetCurrentFrame:
            ulValue = (unsigned short)MTH_M_xRealToLong(h3dData->xCurrentFrame);
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uDummy.uParam.lValue = ulValue; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stComputeProtectKey(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    struct tdstGetSetParam_    stParam;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    M_Full_GetSetParam_Integer(p_stValue, 0);
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stComputeXor(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstGetSetParam_       stParam1, stParam2;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned long         ulResult = 0;
    unsigned long         ulModule;
    unsigned long         ulValue1;

    ulModule = (unsigned long)GetModuleHandleA(NULL);

    M_EvalNextParameter(&stParam1);
    ulValue1 = (unsigned long)M_GetSetParam_lValue(&stParam1);
    if (eFuncId == eFunc_GetMemoryValue)
    {
        ulResult = *(unsigned long *)(ulModule + ulValue1);
    }
    else
    {
        M_EvalNextParameter(&stParam2);
        switch (eFuncId)
        {
        case eFunc_Xor:         ulResult = ulValue1 ^ (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_And:       ulResult = ulValue1 & (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_Or:        ulResult = ulValue1 | (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_DivUnsigned: ulResult = ulValue1 / (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_MulUnsigned: ulResult = ulValue1 * (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_AddUnsigned: ulResult = ulValue1 + (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_SubUnsigned: ulResult = ulValue1 - (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        }
    }

    M_GetSetParam_lValue(p_stValue) = (long)ulResult;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stComputeNot(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stValue->uDummy.uParam.lValue = ~stParam1.uDummy.uParam.lValue;
    p_stValue->eType = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetXBoxRegion(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stCreditsManagementFunctions(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

    switch (eFuncId)
    {
    case eFunc_CreditsBegin:
        {
            FILE *pCreditsFile;
            unsigned int header = 1;
            char buffer[101];
            unsigned int caract;
            unsigned int r;
            unsigned int i;

            strcpy(g_CreditsPath, fn_szGetGameDataPath());
            strcat(g_CreditsPath, "\\Credits.txt");
            pCreditsFile = fopen(g_CreditsPath, "r");
            g_CreditsVariables[0] = 0;

            while ((r = fread(buffer, 1, 100, pCreditsFile)) > 10)
            {
                for (caract = 0; caract < r - 10; caract++)
                {
                    if (buffer[caract] == '\\' && atoi(&buffer[caract + 1]) == header)
                    {
                        g_CreditsVariables[header] = atoi(&buffer[caract + 3]);
                        header++;
                    }
                    if (buffer[caract] == '\\' && buffer[caract + 1] == 'c')
                        g_CreditsVariables[0]++;
                }
                fseek(pCreditsFile, -10, SEEK_CUR);
            }
            fclose(pCreditsFile);

            g_MaxLinePerChapter = (g_CreditsVariables[4] + g_CreditsVariables[2] + 1) * g_CreditsVariables[1] + g_CreditsVariables[4];
            g_ppCreditsCurrentChapter = (char **)HMU_fn_p_vMalloc(g_MaxLinePerChapter * sizeof(char *), 1);
            for (i = 0; i < g_MaxLinePerChapter; i++)
                g_ppCreditsCurrentChapter[i] = (char *)HMU_fn_p_vMalloc(g_CreditsVariables[3] + 1, 1);

            M_GetSetParam_lValue(p_stValue) = g_CreditsVariables[0];
            M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
            break;
        }

    case eFunc_CreditsGetChapter:
        {
            struct tdstGetSetParam_ stParam;
            FILE *pCreditsFile;
            char buffer[101];
            char *hText;
            unsigned int lChapter;
            unsigned int lLanguage;
            int begin = 0;
            int end = 0;
            unsigned int ligne;
            unsigned int pages;
            unsigned int header;
            unsigned int i;
            unsigned int caract;
            long offset;
            int r;
            int c;

            M_EvalNextParameter(&stParam);
            lChapter = M_ReturnParam_lValue(&stParam);
            M_EvalNextParameter(&stParam);
            lLanguage = M_ReturnParam_lValue(&stParam);
            M_EvalNextParameter(&stParam);
            hText = FON_fn_szGetTextPointerForHandle(M_GetSetParam_hText(&stParam));

            for (c = 0; c < g_MaxLinePerChapter; c++)
                for (caract = 0; caract <= g_CreditsVariables[3]; caract++)
                    g_ppCreditsCurrentChapter[c][caract] = 0;

            ligne = 0;
            caract = 0;
            pCreditsFile = fopen(g_CreditsPath, "r");
            r = fread(buffer, 1, 100, pCreditsFile);
            offset = r;
            while (r != 0 && !end)
            {
                for (c = 0; c < r - 1 || (r < 100 && c < r); c++)
                {
                    if (begin == 2)
                    {
                        if (r > 1 && buffer[c] == '\\' && buffer[c + 1] == 'c')
                        {
                            end = 1;
                            break;
                        }
                        if (buffer[c] == '\n')
                        {
                            if (caract != 0 || ligne == 0)
                            {
                                ligne++;
                                caract = 0;
                            }
                        }
                        else if (ligne != 0 && ligne <= g_MaxLinePerChapter && caract < g_CreditsVariables[3])
                        {
                            g_ppCreditsCurrentChapter[ligne - 1][caract] = buffer[c];
                            caract++;
                        }
                    }
                    else if (buffer[c] == '\\' && buffer[c + 1] == 'c')
                    {
                        if (begin == 0)
                        {
                            offset = offset + c - r - 2;
                            fseek(pCreditsFile, offset, SEEK_SET);
                            begin = 1;
                            break;
                        }
                        begin = (atoi(&buffer[c + 2]) == lChapter) ? 2 : 0;
                    }
                }

                if (r == 100 || begin == 1)
                {
                    fseek(pCreditsFile, -1, SEEK_CUR);
                    r = fread(buffer, 1, 100, pCreditsFile);
                    offset += r - 1;
                }
                else
                    break;
            }
            fclose(pCreditsFile);

            header = 1;
            pages = 0;
            for (i = 0; i < g_MaxLinePerChapter; i++)
            {
                if (g_ppCreditsCurrentChapter[i][0] == '\\' && g_ppCreditsCurrentChapter[i][1] == 'p' && atoi(&g_ppCreditsCurrentChapter[i][2]) == header)
                {
                    pages++;
                    header++;
                }
                if (g_ppCreditsCurrentChapter[i][0] == '\\' && g_ppCreditsCurrentChapter[i][1] == 't' && atoi(&g_ppCreditsCurrentChapter[i][2]) == lLanguage)
                {
                    for (c = 2; c < g_CreditsVariables[3]; c++)
                    {
                        if (g_ppCreditsCurrentChapter[i][c] == ':')
                            memcpy(hText, &g_ppCreditsCurrentChapter[i][c + 1], g_CreditsVariables[3]);
                    }
                }
            }

            M_GetSetParam_lValue(p_stValue) = pages;
            M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
            break;
        }

    case eFunc_CreditsGetPageFromCurrentChapter:
        {
            struct tdstGetSetParam_ stParam;
            char *hText;
            unsigned int lPage;
            unsigned int lLanguage;
            unsigned int lIndex;
            unsigned int NbNames;
            unsigned int i;
            unsigned int caract;
            int begin = 0;

            M_EvalNextParameter(&stParam);
            lPage = M_ReturnParam_lValue(&stParam);
            M_EvalNextParameter(&stParam);
            lLanguage = M_ReturnParam_lValue(&stParam);
            M_EvalNextParameter(&stParam);
            lIndex = M_ReturnParam_lValue(&stParam);
            M_EvalNextParameter(&stParam);
            hText = FON_fn_szGetTextPointerForHandle(M_GetSetParam_hText(&stParam));

            NbNames = 0;
            for (i = 0; i < g_MaxLinePerChapter; i++)
            {
                if (begin)
                {
                    if (g_ppCreditsCurrentChapter[i][0] == '\\')
                    {
                        if (g_ppCreditsCurrentChapter[i][1] == 'p')
                            break;
                        if (lIndex == 0 && g_ppCreditsCurrentChapter[i][1] == 's' && atoi(&g_ppCreditsCurrentChapter[i][2]) == lLanguage)
                        {
                            for (caract = 2; caract < g_CreditsVariables[3]; caract++)
                            {
                                if (g_ppCreditsCurrentChapter[i][caract] == ':')
                                    memcpy(hText, &g_ppCreditsCurrentChapter[i][caract + 1], g_CreditsVariables[3]);
                            }
                        }
                    }
                    else
                    {
                        NbNames++;
                        if (NbNames == lIndex)
                            memcpy(hText, g_ppCreditsCurrentChapter[i], g_CreditsVariables[3]);
                    }
                }
                else if (g_ppCreditsCurrentChapter[i][0] == '\\' && g_ppCreditsCurrentChapter[i][1] == 'p' && atoi(&g_ppCreditsCurrentChapter[i][2]) == lPage)
                    begin = 1;
            }

            M_GetSetParam_lValue(p_stValue) = NbNames;
            M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
            break;
        }
    }
    return p_stTree;
}
