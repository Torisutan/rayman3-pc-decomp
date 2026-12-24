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

void POS_fn_vMulMatrixVertex ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource ) ;
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
typedef struct tdstDynam_* MS_tdxHandleToDynam;

struct SYSTEMTIME_ {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

#define MTH3D_M_vNormalizeVector(VectDest, VectA)                                  \
         {																		   \
			register MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA);         \
			MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                \
         }
#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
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

static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

unsigned char fn_ucSetFieldDefaultFunction(void)
{
    return 0;
}

unsigned char fn_ucGetFieldPrevComportIntell(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.pComport = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence->p_stPrevComport; p_stGetSetParam->eType = E_vt_Comport;
    return 1;
}

unsigned char fn_ucGetFieldPrevComportReflex(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.pComport = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex->p_stPrevComport; p_stGetSetParam->eType = E_vt_Comport;
    return 1;
}

static __inline float fn_x3dDataGetShadowScaleXFromSO(struct HIE_tdstSuperObject_* _hSO)
{
    return _hSO->hLinkedObject.p_stCharacter->h_3dData->xShadowScaleX;
}

unsigned char fn_ucGetFieldShadowScaleX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.xValue = fn_x3dDataGetShadowScaleXFromSO(hSuperObjPerso);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucSetFieldShadowScaleX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_v3dDataSetShadowScaleXInSO(hSuperObjPerso, p_stGetSetParam->uDummy.uParam.xValue);
    return 1;
}

unsigned char fn_ucGetFieldShadowScaleY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.xValue = fn_x3dDataGetShadowScaleYFromSO(hSuperObjPerso);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucSetFieldShadowScaleY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_v3dDataSetShadowScaleYInSO(hSuperObjPerso, p_stGetSetParam->uDummy.uParam.xValue);
    return 1;
}

unsigned char fn_ucGetFieldPosition(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    MTH3D_M_vCopyVector(p_stGetSetParam, &hSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3);
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucSetFieldOrientation(void)
{
    return 0;
}

unsigned char fn_ucGetFieldOrientation(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{

	struct MTH3D_tdstVector_ stVertexDirection, stVertex;

	MTH3D_M_vSetVectorElements(&stVertexDirection, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
	POS_fn_vMulMatrixVertex(&stVertexDirection,HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso),&stVertexDirection);

	POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso),&stVertex);

	MTH3D_M_vSubVector(&stVertexDirection, &stVertexDirection, &stVertex);
	MTH3D_M_vNormalizeVector(&stVertexDirection,&stVertexDirection);

	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,&stVertexDirection);
    return(C_VALID_GET);
}

unsigned char fn_ucGetFieldSpeed(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct DNM_stDynamics* p_stDynamic;
    struct tdstDynam_* h_Dynam;

    h_Dynam = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;

    p_stGetSetParam->eType = E_vt_Vector;
    if (h_Dynam)
    {

        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic)
        {

            *(struct MTH3D_tdstVector_*)p_stGetSetParam = p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed;

            return 1;
        }
    }

    ((struct MTH3D_tdstVector_*)p_stGetSetParam)->xX = 0.0f; ((struct MTH3D_tdstVector_*)p_stGetSetParam)->xY = 0.0f; ((struct MTH3D_tdstVector_*)p_stGetSetParam)->xZ = 0.0f;
    return 1;
}

unsigned char fn_ucGetFieldAbsoluteAxisX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{

    struct MTH3D_tdstVector_* p_stVecI = 0;
    struct MTH3D_tdstVector_* p_stVecJ = 0;
    struct MTH3D_tdstVector_* p_stVecK = 0;
    MAT_fn_vGetRotationVectors(hSuperObjPerso->hGlobalMatrix, p_stVecI, p_stVecJ, p_stVecK);
    MTH3D_M_vCopyVector(p_stGetSetParam, p_stVecI);
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetFieldAbsoluteAxisY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{

    struct MTH3D_tdstVector_* p_stVecI = 0;
    struct MTH3D_tdstVector_* p_stVecJ = 0;
    struct MTH3D_tdstVector_* p_stVecK = 0;
    MAT_fn_vGetRotationVectors(hSuperObjPerso->hGlobalMatrix, p_stVecI, p_stVecJ, p_stVecK);
    MTH3D_M_vCopyVector(p_stGetSetParam, p_stVecJ);
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetFieldNormSpeed(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
	struct tdstDynam_* h_Dynam;

	h_Dynam = M_GetMSHandle(hSuperObjPerso,Dynam);

	M_GetSetParam_Type(p_stGetSetParam) = E_vt_Float;

	if (h_Dynam!=NULL)
	{
		struct DNM_stDynamics* pstDynamic;
	  pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
		if ( pstDynamic )
		{
			struct MTH3D_tdstVector_ *p_stCurrSpeed = DNM_M_pDynamicsGetPreviousSpeed (pstDynamic);
			M_GetSetParam_xValue(p_stGetSetParam) = MTH3D_M_xNormVector(p_stCurrSpeed);
			return(C_VALID_GET);
		}
	}

	M_GetSetParam_xValue(p_stGetSetParam) = MTH_C_ZERO;

	return(C_VALID_GET);
}

unsigned char fn_ucGetFieldAbsoluteAxisZ(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{

    struct MTH3D_tdstVector_* p_stVecI = 0;
    struct MTH3D_tdstVector_* p_stVecJ = 0;
    struct MTH3D_tdstVector_* p_stVecK = 0;
    MAT_fn_vGetRotationVectors(hSuperObjPerso->hGlobalMatrix, p_stVecI, p_stVecJ, p_stVecK);
    MTH3D_M_vCopyVector(p_stGetSetParam, p_stVecK);
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetFieldPadGlobalVector(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    union { struct MTH3D_tdstVector_ stVector; unsigned int a3_ulWord[3]; } uVector;

    IPT_fn_vGetGlobalVectorForPadNumber(AI_g_ucLastMarioPadUsed, &uVector.stVector);
    ((unsigned int*)p_stGetSetParam)[0] = uVector.a3_ulWord[0]; ((unsigned int*)p_stGetSetParam)[1] = uVector.a3_ulWord[1]; ((unsigned int*)p_stGetSetParam)[2] = uVector.a3_ulWord[2]; p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucSetFieldPadGlobalVector(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetGlobalVectorForPadNumber(AI_g_ucLastMarioPadUsed, (struct MTH3D_tdstVector_*)p_stGetSetParam);
    return 1;
}

unsigned char fn_ucGetFieldPadHorizontalAxis(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = IPT_fn_vGetHAxisForPadNumber(AI_g_ucLastMarioPadUsed); p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucSetFieldPadHorizontalAxis(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetHAxisForPadNumber(AI_g_ucLastMarioPadUsed, (short)p_stGetSetParam->uDummy.uParam.lValue);
    return 1;
}

unsigned char fn_ucGetFieldPadVerticalAxis(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = IPT_fn_wGetVAxisForPadNumber(AI_g_ucLastMarioPadUsed); p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucSetFieldPadVerticalAxis(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetVAxisForPadNumber(AI_g_ucLastMarioPadUsed, (short)p_stGetSetParam->uDummy.uParam.lValue);
    return 1;
}

unsigned char fn_ucGetFieldPadAnalogForce(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucSetFieldPadAnalogForce(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed, *(float*)p_stGetSetParam);
    return 1;
}

unsigned char fn_ucGetFieldPadTrueAnalogForce(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetTrueAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucSetFieldPadTrueAnalogForce(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetTrueAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed, *(float*)p_stGetSetParam);
    return 1;
}

unsigned char fn_ucGetFieldPadRotationAngle(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetRotationAngleForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucSetFieldPadRotationAngle(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetRotationAngleForPadNumber(AI_g_ucLastMarioPadUsed, *(float*)p_stGetSetParam);
    return 1;
}

unsigned char fn_ucGetFieldPadSector(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(int*)p_stGetSetParam = IPT_fn_xGetSectorForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucSetFieldPadSector(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    IPT_fn_vSetSectorForPadNumber(AI_g_ucLastMarioPadUsed, *(int*)p_stGetSetParam);
    return 1;
}

unsigned char fn_ucSetFieldSystemDate(void)
{
    return 1;
}

unsigned char fn_ucSetFieldSystemTime(void)
{
    return 1;
}

unsigned char fn_ucGetFieldSystemDate(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    SYSTEMTIME stTime;

    GetLocalTime(&stTime);
    M_GetSetParam_lValue(p_stGetSetParam) = (stTime.wYear * 12 + stTime.wMonth) * 31 + stTime.wDay;
    M_GetSetParam_Type(p_stGetSetParam) = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetFieldSystemTime(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    SYSTEMTIME stTime;

    GetLocalTime(&stTime);
    M_GetSetParam_lValue(p_stGetSetParam) = ((stTime.wHour * 60 + stTime.wMinute) * 60 + stTime.wSecond) * 1000 + stTime.wMilliseconds;
    M_GetSetParam_Type(p_stGetSetParam) = E_vt_Integer;
    return 1;
}
