#include <stddef.h>
#include <stdio.h>
#include "MAT.h"
#include "AI.h"
#include "MTH.h"
#include "COL.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MMG.h"
#include "ago.h"
#include "SPO.h"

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

#define MEC_C_xFrameEpsilon   1.0e-3f
#define MEC_C_xFrameNominal   (MTH_C_ONE / 60.0f)

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)

ACP_tdxBool MEC_fn_bWallNormal (struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool MEC_fn_bGroundNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool MEC_fn_bCeilObstacle(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
struct HIE_tdstSuperObject_* MEC_fn_hGetFatherActor(struct HIE_tdstSuperObject_* hSupObj);

#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
static __inline
void POS_fn_vSetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH4D_tdstVector_ *p_stColumn = (struct MTH4D_tdstVector_ *)POS_fn_p_stGetTranslationVector( _hMatrix );
	if (_hMatrix->eType == MAT_eTransform_Identity)
		_hMatrix->eType = MAT_eTransform_Translation;
	MTH3D_M_vCopyVector( (struct MTH3D_tdstVector_ *)p_stColumn, _p_stTrs );
	p_stColumn->xW = 1.0f;
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

static __inline ACP_tdxBool MEC_fn_bIsEdge (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)((DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xHighEdgeEntity) || (DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xLowEdgeEntity)); }

void __cdecl MEC_fn_vCutPlatformLink (struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_ *hSupObj);
static __inline ACP_tdxBool MEC_fn_bGroundObstacle (struct DNM_stDynamics *p_stDynamic, struct DNM_stMecObstacle *o)
{ return MEC_fn_bGroundNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }

static __inline ACP_tdxBool MEC_fn_bWallObstacle (struct DNM_stDynamics *p_stDynamic, struct DNM_stMecObstacle *o)
{ return MEC_fn_bWallNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }

__inline unsigned char MEC_fn_bHasIdentityCardOfType1(struct DNM_stDynamics* p_stDynamic)
{
    return (p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard != 0) && (DNM_fn_eIdentityCardGetType((void*)p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard) == 1);
}

__inline unsigned char MEC_fn_bIn(float x, float b) { unsigned char r; if (x > -b && x < b) r = 1; else r = 0; return r; }

__inline unsigned char MEC_fn_bMaterialHasType4(struct GMT_tdstGameMaterial_* hMaterial)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & 0x10) == 0x10);
}

__inline float MTH_M_xTruncate(float _xValue)
{
    long _lResult;
    float _xResult;
    _lResult = (long)(_xValue);
    return _xResult;
}

__inline float MTH_M_xLastLongToReal(void) { float _xResult; ; return _xResult; }

__inline struct HIE_tdstSuperObject_* MEC_fn_hFA(struct HIE_tdstSuperObject_* h)
{
    if (h->ulTypeOfLinkedObject != 2)
    {
        do {
            h = h->hFatherDyn;
            if (h == NULL) return h;
        } while (h->ulTypeOfLinkedObject != 2);
    }
    return h;
}

void MEC_fn_vUpdatePlatform(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MAT_tdstTransformation_* hPreviousReferenceMatrix, struct MAT_tdstTransformation_* hInvPreviousReferenceMatrix)
{
    void* hIdCard;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct HIE_tdstSuperObject_* hChild;
    struct DNM_stDynamics* p_stChildDynamic;

    hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
    for (hChild = hSupObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (hChild->ulTypeOfLinkedObject == 2)
        {
            p_stChildDynamic = fn_p_stDynamGetDynamicsSO(hChild);
            if (p_stChildDynamic != NULL)
            {
                hIdCard = (void*)p_stChildDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard;
                if ((hIdCard != NULL) && (DNM_fn_eIdentityCardGetType(hIdCard) == 1))
                    MEC_fn_vDynamicComputeAbsoluteMatrix(p_stChildDynamic, hChild, hPreviousReferenceMatrix, hInvPreviousReferenceMatrix, hCurrentMatrix);
            }
        }
    }
}

ACP_tdxBool __cdecl MEC_fn_vBasePlatformManagement ( struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_ *hSupObj )
{
	struct DNM_stMecObstacle* p_stObstacle;
	struct HIE_tdstSuperObject_ *hGeomSuperObject;
	struct HIE_tdstSuperObject_ *hObstacleSuperObject;

	if (!MEC_fn_bIsBaseMechanic(p_stDynamic)) return FALSE;

	if ( DNM_M_ulReportGetSurfaceState (&g_stReport) & C_WOT_ulMobile )
	{
		p_stObstacle = DNM_M_p_stReportGetCharacter (&g_stReport);

		hGeomSuperObject = DNM_M_p_stObstacleGetObject (p_stObstacle);

		if (DNM_M_bDynamicsIsGi(p_stDynamic))
		{
			if (!MEC_fn_bCeilObstacle(p_stDynamic,p_stObstacle)) return FALSE;
		}
		else if (DNM_M_bDynamicsIsClimb(p_stDynamic))
		{
			if (!MEC_fn_bWallObstacle(p_stDynamic,p_stObstacle) ) return FALSE;
		}
		else if (!MEC_fn_bGroundObstacle (p_stDynamic,p_stObstacle)) return FALSE;

		if (HIE_fn_bIsSuperObjectValid(hGeomSuperObject))
		{

			hObstacleSuperObject = MEC_fn_hGetFatherActor (hGeomSuperObject);

			if (HIE_fn_bIsSuperObjectValid(hObstacleSuperObject))
			{
				if (fn_bStandardGameIsAPlatform(hObstacleSuperObject))
				{
					if (fn_bStandardGameIsAPlatform(hSupObj)) return FALSE;
					if (MEC_fn_bIsPlatform(p_stDynamic))
					{
						if (DNM_M_hDynamicsGetPlatformSO(p_stDynamic)==hObstacleSuperObject) return FALSE;
						MEC_fn_vCutPlatformLink (p_stDynamic,hSupObj);
						MEC_fn_vSetPlatformLink (p_stDynamic,hSupObj,hObstacleSuperObject);
						return TRUE;
					}
					MEC_fn_vSetPlatformLink (p_stDynamic,hSupObj,hObstacleSuperObject);
					return TRUE;
				}
			}
		}
	}
	if (MEC_fn_bIsPlatform(p_stDynamic))
	{
		MEC_fn_vCutPlatformLink (p_stDynamic,hSupObj);
		return TRUE;
	}
	return FALSE;
}

ACP_tdxBool MEC_fn_bWallNormal (struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_* p_stNormal)
{
	return (ACP_tdxBool)( (p_stNormal->xZ > MEC_fn_xWallLimit(p_stDynamic)) && (p_stNormal->xZ < MEC_fn_xGroundLimit(p_stDynamic)) );
}

ACP_tdxBool MEC_fn_bGroundNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal)
{

    if (p_stDynamic->m_tdstDynamicsBaseBlock.m_xCosSlope <= p_stNormal->xZ)
        return 1;
    else
        return 0;
}

ACP_tdxBool MEC_fn_bCeilObstacle(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle)
{

    if (p_stObstacle->m_stNorm.xZ < MEC_fn_xWallLimit(p_stDynamic))
        return 1;
    else
        return 0;
}

ACP_tdxBool MEC_fn_bCanCrashActor (struct DNM_stMecObstacle* p_stCollideObstacle)
{
	struct HIE_tdstSuperObject_* hSupObj;

	hSupObj = DNM_M_p_stObstacleGetObject (p_stCollideObstacle);
	if (!HIE_fn_bIsSuperObjectValid(hSupObj))
		return FALSE;
	hSupObj = MEC_fn_hGetFatherActor (hSupObj);
	return (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_NO_CRASH_CUSTOM_BIT) != C_ulDNM_NO_CRASH_CUSTOM_BIT;
}

int MEC_fn_bDynamicsNeedCollide(struct DNM_stDynamics* p_stDynamic)
{
    return !MAT_fn_bAreEquivalent(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix);
}

float MEC_fn_xGetSlide(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle)
{
    float xSlide;

    if (p_stObstacle == NULL)
        return 0.0f;

    xSlide = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x80) ? 1 : 0)
        xSlide = p_stDynamic->m_tdstDynamicsBaseBlock.m_xSlide;
    return xSlide;
}

float MEC_fn_xGetRebound(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle)
{
    float xRebound;

    if (p_stObstacle == NULL)
        return 0.0f;

    xRebound = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x80) ? 1 : 0)
        xRebound = p_stDynamic->m_tdstDynamicsBaseBlock.m_xRebound;
    return xRebound;
}

void __cdecl MEC_fn_vComputeCollisionTranslation ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct MTH3D_tdstVector_ *p_stMove )
{
	long lCounter;
	MTH_tdxReal xRate;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct MTH3D_tdstVector_ stVector;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			xRate = DNM_M_xObstacleGetRate(p_stTmpObstacle);
			if (MTH_M_bGreater(xRate, MTH_C_ONE))
			{
				DNM_M_xObstacleSetRate (p_stTmpObstacle, MTH_C_ONE);

				MTH3D_M_vNormalizeVector (&stVector, DNM_M_pObstacleGetZoneMove(p_stTmpObstacle));
				MTH3D_M_vMulScalarVector (&stVector, DNM_M_xObstacleGetZoneRadius(p_stTmpObstacle), &stVector);
				MTH3D_M_vAddVector (&stVector, &stVector, DNM_M_pObstacleGetZonePosition(p_stTmpObstacle));
				DNM_M_ObstacleSetContact (p_stTmpObstacle, &stVector);
			}
			else if (MTH_M_bGreaterEqual(xRate, MTH_C_ZERO))

				{
					DNM_M_xObstacleGetTranslation (p_stTmpObstacle)->xX = MTH_M_xMul(p_stMove->xX, MTH_M_xSub(MTH_C_ONE,DNM_M_xObstacleGetRate(p_stTmpObstacle)));
					DNM_M_xObstacleGetTranslation (p_stTmpObstacle)->xY = MTH_M_xMul(p_stMove->xY, MTH_M_xSub(MTH_C_ONE,DNM_M_xObstacleGetRate(p_stTmpObstacle)));
					DNM_M_xObstacleGetTranslation (p_stTmpObstacle)->xZ = MTH_M_xMul(p_stMove->xZ, MTH_M_xSub(MTH_C_ONE,DNM_M_xObstacleGetRate(p_stTmpObstacle)));
				}
		}
	}
}

void MEC_fn_vDeleteWallEdge (long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic)
{
	long lCounter;
	long lCounter1;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct DNM_stMecObstacle *p_stTmpObstacle1;
	struct MTH3D_tdstVector_ stVector;
	ACP_tdxBool bRemoveEdge = TRUE;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
			{
				if ( MEC_fn_bIsLowEdge(p_stTmpObstacle) )
				{
					if (!MEC_fn_bIsDoubleEdge(p_stTmpObstacle))
					{
						for (lCounter1=0; lCounter1<lObstacle; lCounter1++)
						{
							if (lCounter1!=lCounter)
							{
								p_stTmpObstacle1 = p_stObstacle + lCounter1;
								if (MEC_fn_bIsObstacleValid(p_stTmpObstacle1))
								{
									if (MEC_fn_bIsEdge(p_stTmpObstacle1) && MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle1))
									{
										MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stTmpObstacle),DNM_M_p_stObstacleGetContact(p_stTmpObstacle1));
										if (MEC_fn_bIsNullVector(&stVector))
											bRemoveEdge = FALSE;
									}
								}
							}
						}

						if (bRemoveEdge)
							MEC_fn_vInvalidateObstacle (p_stTmpObstacle);
					}
				}
			}
		}
	}
}

void __cdecl MEC_fn_vDeleteUnderGroundWall ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic, struct DNM_stMecObstacle *p_stGroundObstacle )
{
	long lCounter;
	struct DNM_stMecObstacle *p_stTmpObstacle, *p_stGroundEdge;
	struct MTH3D_tdstVector_ *p_stNormal;
	struct MTH3D_tdstVector_ stContact, stVector;
	MTH_tdxReal xDotProd;

	if (!p_stGroundObstacle) return;

	p_stGroundEdge = NULL;
	for (lCounter=0; lCounter<lObstacle && !p_stGroundEdge; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if
			(
				MEC_fn_bGroundObstacle (p_stDynamic,p_stTmpObstacle)
			&&	MEC_fn_bIsEdge (p_stTmpObstacle)
			&&	MTH_M_bLessEqual(MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle)),MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stGroundObstacle)))
			)
			p_stGroundEdge = p_stTmpObstacle;
		}
	}

	p_stNormal = DNM_M_p_stObstacleGetNorm (p_stGroundObstacle);
	MTH3D_M_vCopyVector ( &stContact,DNM_M_p_stObstacleGetContact (p_stGroundEdge ? p_stGroundEdge : p_stGroundObstacle) );

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{

			if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
			{
				MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), &stContact);
				xDotProd = MTH3D_M_xDotProductVector (&stVector,p_stNormal);

				if ( MTH_M_bLessEqualZero ( xDotProd ) )
					MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
			}
		}
	}
}

unsigned char MEC_fn_EdgeAnalysisForCliff(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle)
{
	unsigned char bThereIsAWallGround = FALSE;
	int IndWallGround = 0;
	unsigned short xM;
	int i, j, Ind;
	int lCounter;
	struct DNM_stMecObstacle *p_stGroundObstacle, *p_stTmpObstacle;
	struct MTH3D_tdstVector_ V1, V2;

	g_NbTrameSinceLastCanFall++;
	if (lObstacle == 0)
		return FALSE;
	if ((lObstacle == 1) && MEC_fn_bIsEdge(p_stObstacle) && MEC_fn_bGroundObstacle(p_stDynamic, p_stObstacle))
	{
		g_NbTrameSinceLastCanFall = 0;
		return FALSE;
	}
	if (DNM_M_bDynamicsIsSpider(p_stDynamic))
	{
		for (lCounter = 0; lCounter < lObstacle; lCounter++)
		{
			p_stTmpObstacle = p_stObstacle + lCounter;
			if (p_stTmpObstacle->hCollidedMaterial != NULL)
			{
				struct GMT_tdstCollideMaterial_* hCollideMaterial = p_stTmpObstacle->hCollidedMaterial->hCollideMaterial;
				if ((hCollideMaterial != GMT_C_InvalidCollideMaterial) && (hCollideMaterial != NULL))
				{
					xM = GMT_fn_hGetCollideMaterialIdentifier(hCollideMaterial);
					if ((xM & C_xDNM_NO_COLLISION_WITH_GROUND) && (xM & C_xDNM_HAND_TYPE_GAME_MATERIAL))
						MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
				}
			}
		}
	}
	if (lObstacle >= COL_g_lMaxNumberOfCollisions)
	{
		printf("***************************************************************\n");
		printf("WARNING COLLISION :\n");
		printf("Too much collision : %d; number of collided edges : %d\n", lObstacle, COL_fn_iNbCollidedEdges());
		printf("***************************************************************\n");
		return FALSE;
	}

	for (lCounter = 0; lCounter < lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;
		if (!MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(p_stTmpObstacle), C_xDNM_HAND_TYPE_GAME_MATERIAL)
			&& !MEC_fn_bIsEdge(p_stTmpObstacle)
			&& MEC_fn_bGroundObstacle(p_stDynamic, p_stTmpObstacle))
			return FALSE;
	}

	for (lCounter = 0; lCounter < COL_fn_iNbCollidedEdges(); lCounter++)
	{
		COL_fn_vGetCollidedEgde(lCounter, &V1, &V2, &Ind);
		if (Ind < lObstacle)
		{
			p_stGroundObstacle = p_stObstacle + Ind;
			if ((DNM_M_eObstacleGetType(p_stGroundObstacle) != DNM_ObsType_Nothing) && !MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(p_stGroundObstacle), C_xDNM_HAND_TYPE_GAME_MATERIAL) && MEC_fn_bGroundObstacle(p_stDynamic, p_stGroundObstacle))
			{
				for (i = 0; i < COL_fn_iNbCollidedEdges(); i++)
				{
					if ((i != lCounter) && fn_bIsTheSameCollidedEdge(i, &V1, &V2, &Ind))
					{
						p_stTmpObstacle = p_stObstacle + Ind;
						if (!MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(p_stGroundObstacle), C_xDNM_HAND_TYPE_GAME_MATERIAL)
							&& (MEC_fn_bWallObstacle(p_stDynamic, p_stTmpObstacle) || MTH_M_bLess(DNM_M_p_stObstacleGetNorm(p_stTmpObstacle)->xZ, MTH_C_ZERO))
							&& (DNM_M_xObstacleGetCollidedEntity(p_stTmpObstacle) == COL_C_xLowEdgeEntity))
						{
							MTH3D_M_vSubVector(&V1, DNM_M_pObstacleGetZonePosition(p_stTmpObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
							if ((DNM_M_p_stObstacleGetNorm(p_stTmpObstacle)->xX != MTH_C_ZERO) || (DNM_M_p_stObstacleGetNorm(p_stTmpObstacle)->xY != MTH_C_ZERO))
							{
								MTH3D_M_vCopyVector(&V2, DNM_M_p_stObstacleGetNorm(p_stTmpObstacle));
								V2.xZ = MTH_C_ZERO;
								if (MTH_M_bGreater(MTH3D_M_xDotProductVector(&V1, &V2), MTH_C_ZERO))
								{
									if (MTH3D_M_bIsNullVector(&g_stPersoMoveForCollision))
									{
										IndWallGround = i;
										bThereIsAWallGround = TRUE;
										break;
									}
									if (MTH_M_bGreater(MTH3D_M_xDotProductVector(&g_stPersoMoveForCollision, &V2), -0.7f))
									{
										IndWallGround = i;
										bThereIsAWallGround = TRUE;
										break;
									}
									DNM_M_p_stObstacleGetContact(p_stGroundObstacle)->xX = DNM_M_pObstacleGetZonePosition(p_stGroundObstacle)->xX;
									DNM_M_p_stObstacleGetContact(p_stGroundObstacle)->xY = DNM_M_pObstacleGetZonePosition(p_stGroundObstacle)->xY;
									break;
								}
							}
						}
					}
				}
				if (bThereIsAWallGround)
				{
					g_NbTrameSinceLastCanFall = 0;
					for (j = 0; j < COL_fn_iNbCollidedEdges(); j++)
					{
						COL_fn_vGetCollidedEgde(j, &V1, &V2, &Ind);
						p_stTmpObstacle = p_stObstacle + Ind;
						if (MEC_fn_bGroundObstacle(p_stDynamic, p_stTmpObstacle) && fn_bIsOneEdgeInCommon(IndWallGround, j))
							MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
					}
					return TRUE;
				}
			}
		}
		else
		{
			printf("*****************************************************************\n");
			printf("WARNING COLLISION :\n");
			printf("Edge collide Index is too big : %d; number of collision : %d\n", Ind, lObstacle);
			printf("*****************************************************************\n");
		}
	}
	return FALSE;
}

struct DNM_stMecObstacle * __cdecl MEC_fn_pSelectGround (
	struct DNM_stDynamics    *p_stDynamic,
	long                 lObstacle,
	struct DNM_stMecObstacle *p_stObstacle,
	struct MTH3D_tdstVector_    *p_stMove,
	ACP_tdxBool         *bFirstGround )
{
	long lCounter;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct MTH3D_tdstVector_ stVector;
	struct DNM_stMecObstacle *p_stGroundObstacle = NULL;
	MTH_tdxReal xGroundDeltaRate = 0.0f, xDeltaRate;

	*bFirstGround = TRUE;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid (p_stTmpObstacle))
		{
			if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
			{
				if (!p_stGroundObstacle)
				{
					p_stGroundObstacle = p_stTmpObstacle;
					if (DNM_M_bDynamicsIsMechanicChange(p_stDynamic) && !MEC_fn_bIsCollide(p_stGroundObstacle))
						return p_stGroundObstacle;
					xGroundDeltaRate = MTH_M_xAbs ( MTH_M_xSub ( DNM_M_xObstacleGetRate(p_stGroundObstacle), MTH_M_xConstFloatToReal(0.5f) ) );
				}
				else
				{
					MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stGroundObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
					if (MTH_M_bGreater(MTH3D_M_xGetZofVector(&stVector),C_xDNM_ON_GROUND_STEP) &&
					    MTH_M_bLess(MTH3D_M_xDotProductVector(DNM_M_p_stObstacleGetNorm(p_stTmpObstacle), p_stMove), MTH_M_xConstFloatToReal(0.001f)))
					{
						MTH_tdxReal xMoveNorm, xStep, xHyp;

						xMoveNorm = MTH3D_M_xNormVector (p_stMove);
						xStep = MTH_M_xAbs (MTH3D_M_xGetZofVector(&stVector));
						xHyp = MTH_M_xSqrt (MTH_M_xAdd (MTH_M_xMul (xMoveNorm, xMoveNorm), MTH_M_xMul (xStep, xStep)));
						if (MTH_M_bGreater (MTH3D_M_xDotProductVector (DNM_M_p_stObstacleGetNorm (p_stGroundObstacle), DNM_M_p_stObstacleGetNorm (p_stTmpObstacle)),
						                    MTH_M_bIsNull (xHyp) ? MTH_C_ONE : MTH_M_xDiv (xMoveNorm, xHyp)))
						{
							xDeltaRate = MTH_M_xAbs ( MTH_M_xSub ( DNM_M_xObstacleGetRate(p_stTmpObstacle), MTH_M_xConstFloatToReal(0.5f) ) );
							if (MTH_M_bLess (xDeltaRate, xGroundDeltaRate))
							{
								p_stGroundObstacle = p_stTmpObstacle;
								xGroundDeltaRate = xDeltaRate;
								*bFirstGround = FALSE;
							}
						}
					}
				}
			}
		}
	}

	return p_stGroundObstacle;
}

ACP_tdxBool MEC_fn_bDetectStep ( struct DNM_stDynamics *p_stDynamic, long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stMecObstacle *p_stGroundObstacle, struct MTH3D_tdstVector_* p_stMoveDirection )
{
	long lCounter;
	ACP_tdxBool bStep = FALSE;
	ACP_tdxBool bStepCandidate = FALSE;
	ACP_tdxBool bFindGround = FALSE;
	MTH_tdxReal xDotProd;
	struct MTH3D_tdstVector_ stVector;
	struct DNM_stMecObstacle *p_stTmpObstacle;

	if (!MEC_fn_bIsEdge(p_stGroundObstacle))
		return FALSE;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle+lCounter;

		if (MEC_fn_bIsObstacleValid (p_stTmpObstacle))
		{
			if (p_stTmpObstacle==p_stGroundObstacle)
				bFindGround = TRUE;

			else if (MEC_fn_bWallObstacle(p_stDynamic,p_stTmpObstacle))
			{
				MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stGroundObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
				if (MTH3D_M_bIsNullVector(&stVector))
				{
					xDotProd = MTH3D_M_xDotProductVector (DNM_M_p_stObstacleGetNorm(p_stTmpObstacle),p_stMoveDirection);
					if (MTH_M_bLessZero(xDotProd))
						bStepCandidate=TRUE;
				}
			}
			else if (MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
			{
				MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stGroundObstacle), DNM_M_p_stObstacleGetContact(p_stTmpObstacle) );
				if (MTH_M_bLess(MTH3D_M_xGetZofVector(&stVector),MTH_M_xConstFloatToReal(0.3f)) && !MTH3D_M_bIsNullVector(&stVector))
				{
					if (bStepCandidate && bFindGround)
					{
						bStep = TRUE;
						bStepCandidate = FALSE;
					}
				}
			}
		}
	}
	return bStep;
}

void __cdecl MEC_fn_vComputeSpeed (struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT)
{
	struct MTH3D_tdstVector_ stSpeed;

	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stCurrentTranslation, *p_stPreviousTranslation;

	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousTranslation = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );

	MTH3D_M_vSubVector (&stSpeed,p_stCurrentTranslation,p_stPreviousTranslation);

	MTH3D_M_vDivScalarVector (&stSpeed, &stSpeed, xDT);

	DNM_M_vDynamicsSetPreviousSpeed (p_stDynamic, &stSpeed);
}

void MEC_fn_vInitMatrix(struct DNM_stDynamics* p_stDynamic)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;

    hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
    hPreviousMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4) ? 1 : 0)
    {
        p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix = *hPreviousMatrix;
        p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix = *hCurrentMatrix;
    }
    *hPreviousMatrix = *hCurrentMatrix;
}

void MEC_fn_vCorrectMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hMatrix)
{
    MAT_fn_vNormalize(hMatrix);
    MAT_fn_vSetScale(hMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stScale);
}

void MEC_fn_vTranslateMatrixOff(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stMatrixTranslation)
{
    MAT_fn_vTranslate(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, p_stMatrixTranslation);
}

void __cdecl MEC_fn_vTranslateMatrixOn (struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_ *p_stMatrixTranslation)
{
	struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;
	struct MTH3D_tdstVector_ *p_stCurrentVector, *p_stPreviousVector;
	struct MTH3D_tdstVector_ stVector;
	long lx, ly, lz;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	p_stCurrentVector = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	p_stPreviousVector = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );

	lx = MTH_M_xRealToLong(MTH3D_M_xGetXofVector(p_stPreviousVector));
	ly = MTH_M_xRealToLong(MTH3D_M_xGetYofVector(p_stPreviousVector));
	lz = MTH_M_xRealToLong(MTH3D_M_xGetZofVector(p_stPreviousVector));

	MTH3D_M_vSetXofVector ( p_stMatrixTranslation, MTH_M_xLongToReal(lx) );
	MTH3D_M_vSetYofVector ( p_stMatrixTranslation, MTH_M_xLongToReal(ly) );
	MTH3D_M_vSetZofVector ( p_stMatrixTranslation, MTH_M_xLongToReal(lz) );

	MTH3D_M_vSubVector ( &stVector, p_stCurrentVector, p_stMatrixTranslation );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stVector );
	MTH3D_M_vSubVector ( &stVector, p_stPreviousVector, p_stMatrixTranslation );
	POS_fn_vSetTranslationVector ( hPreviousMatrix, &stVector );
}

void MEC_fn_vAdjustScaleVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector)
{
    p_stVector->xX *= *(float*)((char*)p_stDynamic + 0x48);
    p_stVector->xY *= *(float*)((char*)p_stDynamic + 0x4C);
    p_stVector->xZ *= *(float*)((char*)p_stDynamic + 0x50);
}

void MEC_fn_vAdjustSpeed (struct DNM_stDynamics* p_stDynamic, MTH_tdxReal xDT)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stTranslation, stNewPosition;
	MTH_tdxReal xDotProd;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stTranslation, p_stCurrentPosition, p_stPreviousPosition);

	if (!MEC_fn_bIsNullVector(&stTranslation))
	{
		MTH3D_M_vNormalizeVector (&stTranslation, &stTranslation);
	}
	else
		MTH3D_M_vNullVector (&stTranslation);

	xDotProd = MTH3D_M_xDotProductVector (&stTranslation, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
	MTH3D_M_vMulScalarVector (&stTranslation, MTH_M_xMul(xDotProd, xDT), &stTranslation);

	MTH3D_M_vAddVector (&stNewPosition, p_stPreviousPosition, &stTranslation);
	POS_fn_vSetTranslationVector (hCurrentMatrix, &stNewPosition);
}

float MEC_fn_vRoundReal(float xReal, float xEpsilon)
{
    long lValue;
    float xValue;

    xValue = xReal / xEpsilon;
    lValue = (long)xValue;
    xReal = (float)lValue;
    return xReal * xEpsilon;
}

void MEC_fn_vRoundVector (struct MTH3D_tdstVector_* p_stVector, MTH_tdxReal xEpsilon)
{
	MTH3D_M_vSetXofVector ( p_stVector, MEC_fn_vRoundReal ( MTH3D_M_xGetXofVector(p_stVector), xEpsilon ) );
	MTH3D_M_vSetYofVector ( p_stVector, MEC_fn_vRoundReal ( MTH3D_M_xGetYofVector(p_stVector), xEpsilon ) );
	MTH3D_M_vSetZofVector ( p_stVector, MEC_fn_vRoundReal ( MTH3D_M_xGetZofVector(p_stVector), xEpsilon ) );
}

MTH_tdxReal MEC_fn_xConvertScale ( MTH_tdxReal xValue, ACP_tdxBool _bFrameComp )
{

	MTH_tdxReal xTmpValue;

	if (xValue >= MTH_C_ONE)
		xTmpValue = xValue;
	else if (xValue > MTH_C_ZERO)
	{
		xTmpValue = MTH_M_xSub ( MTH_C_ONE, xValue );
		xTmpValue = MTH_M_xMul ( xTmpValue, xTmpValue );
		xTmpValue = MTH_M_xMul ( xTmpValue, xTmpValue );
		xTmpValue = MTH_M_xSub ( MTH_C_ONE, xTmpValue );
	}
	else
		xTmpValue = MTH_C_ZERO;

	if (!_bFrameComp)
		return xTmpValue;

	if (MTH_M_xAbs(MTH_M_xSub(g_stEngineStructure.stEngineTimer.xFrameLength, MEC_C_xFrameNominal)) > MEC_C_xFrameEpsilon)
		xTmpValue = (float)pow(xTmpValue, g_stEngineStructure.stEngineTimer.xFrameLength * 60.0f);

	return xTmpValue;
}

void __cdecl MEC_fn_vDeleteOnGroundBackFace ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_ *p_stVector, struct DNM_stMecObstacle *p_stGroundObstacle )
{
	struct MTH3D_tdstVector_ stVector, stAdjustVector;
	long lCounter;
	MTH_tdxReal xDotProd;
	struct DNM_stMecObstacle *p_stCurrentObstacle;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			if (MEC_fn_bWallObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),p_stVector );
				if ( MTH_M_bLessEqual(xDotProd,MTH_C_ZERO))
				{
					MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stCurrentObstacle),POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic)));
					MTH3D_M_vMulScalarVector ( &stAdjustVector, DNM_M_xObstacleGetZoneRadius(p_stCurrentObstacle), DNM_M_pDynamicsGetGroundNormal(p_stDynamic) );
					MTH3D_M_vSubVector ( &stVector, &stVector, &stAdjustVector );

					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),&stVector );

					if ( MTH_M_bGreater(xDotProd,MTH_C_ZERO) )
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
				else MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else if (!MEC_fn_bGroundObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				if (p_stGroundObstacle)
				{
					MTH3D_M_vSubVector (&stVector,DNM_M_p_stObstacleGetContact(p_stCurrentObstacle),DNM_M_p_stObstacleGetContact(p_stGroundObstacle));
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stGroundObstacle),&stVector );
					if (MTH_M_bLess(xDotProd,C_ulDNM_RAYMAN_ZDM_RADIUS))
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
			}
		}
	}
}

void __cdecl MEC_fn_vDeleteGiBackFace ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_ *p_stVector )
{
	long lCounter;
	MTH_tdxReal xDotProd;
	struct MTH3D_tdstVector_ stVerticalVector;

	MTH3D_M_vSetBaseKVector (&stVerticalVector);

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		struct DNM_stMecObstacle *p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			if ( MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_GI_TYPE_GAME_MATERIAL) && !MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL)  )
			{
				xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),&stVerticalVector );

				if ( MTH_M_bGreater(xDotProd,MTH_C_ZERO) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else if (MEC_fn_bCeilObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else if (MEC_fn_bWallObstacle(p_stDynamic,p_stCurrentObstacle))
			{
				xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), p_stVector );
				if ( MTH_M_bGreater(xDotProd,MTH_C_ZERO) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
		}
	}
}

void __cdecl MEC_fn_vDeleteClimbBackFace ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic, struct MTH3D_tdstVector_ *p_stVector )
{
	long lCounter;
	MTH_tdxReal xDotProd;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		struct DNM_stMecObstacle *p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			struct MAT_tdstTransformation_* hCurrentMatrix;
			struct MTH3D_tdstVector_ stY;

			hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
			MAT_fn_vGetRotationVectorBaseJ ( hCurrentMatrix, &stY );

			xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), &stY );

			if ( MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_CLIMB_TYPE_GAME_MATERIAL) && !MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial (p_stCurrentObstacle),C_xDNM_NO_COLLISION_TYPE_GAME_MATERIAL) )
			{
				if ( MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(-0.707f)) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
			else
			{
				if ( MTH_M_bLess(xDotProd,MTH_M_xConstFloatToReal(-0.95f)) )
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				else
				{
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle),p_stVector );

					if ( MTH_M_bGreater(xDotProd,C_xDNM_MTH_EPSILON) )
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
			}

		}
	}
}

void MEC_fn_vDeleteBaseBackFace(long lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic)
{
	struct MTH3D_tdstVector_ stVector, stTmp;
	long lCounter;
	MTH_tdxReal xDotProd;

	for (lCounter = 0; lCounter < lObstacle; lCounter++)
	{
		struct DNM_stMecObstacle *p_stCurrentObstacle = p_stObstacle + lCounter;

		if ( MEC_fn_bIsObstacleValid(p_stCurrentObstacle) && !MEC_fn_bIsWater(p_stCurrentObstacle) )
		{
			if (GAM_fn_bIsMovedOne(p_stCurrentObstacle->mp_stSupObj, &stTmp))
			{
				if (MTH_M_bGreaterEqual(DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle)->xZ, 0.95f) || MTH_M_bLessEqual(DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle)->xZ, -0.95f))
					continue;
			}

			if (!MEC_fn_bIsNullVector(DNM_M_pObstacleGetZoneMove(p_stCurrentObstacle)))
			{
				MTH3D_M_vNormalizeVector (&stVector, DNM_M_pObstacleGetZoneMove(p_stCurrentObstacle));
			}
			else
				MTH3D_M_vNullVector (&stVector);

			xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), &stVector );

			if ( MTH_M_bGreater(xDotProd, MTH_M_xConstFloatToReal(0.707f)) )
				MEC_fn_vInvalidateObstacle (p_stCurrentObstacle);
			else if (!DNM_M_bDynamicsIsHanging(p_stDynamic))
			{
				if (MTH_M_bEqualZero(DNM_M_xObstacleGetZoneRadius(p_stCurrentObstacle)))
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				else if ((p_stCurrentObstacle->m_xRate != -1.0f) || MTH_M_bLess(DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle)->xZ, -0.9848f))
				{
					MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stCurrentObstacle), DNM_M_pObstacleGetZonePosition(p_stCurrentObstacle) );
					MTH3D_M_vAddVector ( &stVector, &stVector, DNM_M_pObstacleGetZoneMove(p_stCurrentObstacle) );
					MTH3D_M_vNormalizeVector ( &stVector, &stVector );
					xDotProd = MTH3D_M_xDotProductVector ( DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle), &stVector );

					if (MTH_M_bGreater(xDotProd, 0.9848f) || (MTH_M_bLess(DNM_M_p_stObstacleGetNorm(p_stCurrentObstacle)->xZ, -0.9848f) && MTH_M_bGreater(xDotProd, MTH_C_ZERO)))
						MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
				}
			}
		}
	}
}

void __cdecl MEC_fn_vDeleteNoCollidedGroundFace ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic )
{
	long lCounter;
	struct DNM_stMecObstacle *p_stCurrentObstacle;

	for (lCounter = 0; lCounter < lObstacle; lCounter++)
	{
		p_stCurrentObstacle = p_stObstacle + lCounter;

		if (MEC_fn_bIsObstacleValid(p_stCurrentObstacle))
		{
			if (MEC_fn_bGroundObstacle(p_stDynamic, p_stCurrentObstacle))
			{
				if (MEC_fn_bTypeOfGameMaterial((struct GMT_tdstGameMaterial_*)DNM_M_hObstacleGetMyMaterial(p_stCurrentObstacle), C_xDNM_NO_COLLISION_WITH_GROUND))
					MEC_fn_vInvalidateObstacle(p_stCurrentObstacle);
			}
		}
	}
}

void __cdecl MEC_fn_vDeleteHangingObstacle ( long lObstacle, struct DNM_stMecObstacle *p_stObstacle, struct DNM_stDynamics *p_stDynamic )
{
	long lCounter;
	struct MTH3D_tdstVector_  stVector;
	struct DNM_stMecObstacle *p_stTmpObstacle;
	struct DNM_stMecObstacle *p_stGroundObstacle = NULL;
	MTH_tdxReal xZ = MTH_C_InfinitPlus;
	MTH_tdxReal xHandZPosition;

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle)&&MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle))
		{
			if ( MTH_M_bLess ( MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle)), xZ ) )
			{
				p_stGroundObstacle = p_stTmpObstacle;
				xZ = MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle));
			}
		}
	}

	if (MEC_fn_bIsPlatform(p_stDynamic))
		xHandZPosition = MTH_M_xAdd ( DNM_M_xDynamicsGetHangingLimit(p_stDynamic), MTH3D_M_xGetZofVector(POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(DNM_M_hDynamicsGetPlatformSO(p_stDynamic)))) );
	else
		xHandZPosition = DNM_M_xDynamicsGetHangingLimit(p_stDynamic);

	for (lCounter=0; lCounter<lObstacle; lCounter++)
	{
		p_stTmpObstacle = p_stObstacle + lCounter;
		if (MEC_fn_bIsObstacleValid(p_stTmpObstacle))
		{
			if ( !MEC_fn_bGroundObstacle(p_stDynamic,p_stTmpObstacle) && MTH_M_bLessEqual(DNM_M_xObstacleGetRate(p_stTmpObstacle),MTH_C_ONE) && !MEC_fn_bIsEdge(p_stTmpObstacle) )
			{
				if (p_stGroundObstacle)
				{
					MTH3D_M_vSubVector ( &stVector, DNM_M_p_stObstacleGetContact(p_stTmpObstacle), DNM_M_p_stObstacleGetContact(p_stGroundObstacle) );
					if (MTH_M_bLess ( MTH3D_M_xDotProductVector(DNM_M_p_stObstacleGetNorm(p_stGroundObstacle),&stVector), MTH_M_xConstFloatToReal(0.005f) ))
						MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
				}
				else
				{
					if (MTH_M_bLessEqual(MTH3D_M_xGetZofVector(DNM_M_p_stObstacleGetContact(p_stTmpObstacle)), xHandZPosition ))
						MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
				}
			}
			else
				MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
		}
	}
}

void __cdecl MEC_fn_vDeleteNullTranslationObstacle ( long lObstacle, struct DNM_stMecObstacle *a_stObstacle )
{
	long lCounter;
	struct DNM_stMecObstacle *p_stTmpObstacle;

	for (lCounter = 0; lCounter < lObstacle; lCounter++)
	{
		p_stTmpObstacle = a_stObstacle + lCounter;
		if ( MEC_fn_bIsObstacleValid(p_stTmpObstacle) && MEC_fn_bIsNullVector(DNM_M_xObstacleGetTranslation(p_stTmpObstacle)) )
			MEC_fn_vInvalidateObstacle(p_stTmpObstacle);
	}
}

struct HIE_tdstSuperObject_* MEC_fn_hGetFatherActor(struct HIE_tdstSuperObject_* hSupObj)
{
    struct HIE_tdstSuperObject_* hActor;

    for (hActor = hSupObj; hActor->ulTypeOfLinkedObject != 2; )
    {
        hActor = hActor->hFatherDyn;
        if (hActor == NULL)
            return hActor;
    }
    return hActor;
}

void MEC_fn_vSetInitialFrameTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector)
{
    MAT_fn_vTranslate(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix, p_stVector);
}

void __cdecl MEC_fn_vComputeStream ( struct MTH3D_tdstVector_ *p_stStream, struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT, ACP_tdxBool bSlide)
{
	MTH_tdxReal xMultFactor;

	xMultFactor = MTH_M_xMul (xDT,DNM_M_xDynamicsGetStreamFactor(p_stDynamic));
	MTH3D_M_vMulScalarVector ( p_stStream, xMultFactor, DNM_M_pDynamicsGetStreamSpeed ( p_stDynamic ) );
	if (bSlide)
		MTH3D_M_vMulScalarVector ( p_stStream, DNM_M_xDynamicsGetPreviousSlide(p_stDynamic), p_stStream );
}

void __cdecl MEC_fn_vComputeInertiaTranslation ( struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT )
{
	struct MTH3D_tdstVector_ stVector;
	ACP_tdxBool bSlide;

	bSlide = (DNM_M_xDynamicsGetStreamPriority(p_stDynamic) != MTH_C_ONE);
	MEC_fn_vComputeStream ( &stVector, p_stDynamic, xDT, bSlide);

	MTH3D_M_vAddVector ( &stVector, &stVector, DNM_M_pDynamicsGetAddTranslation (p_stDynamic) );

	DNM_M_vDynamicsSetInertiaTranslation ( p_stDynamic, &stVector );
}

ACP_tdxBool MEC_fn_bMainActor(struct HIE_tdstSuperObject_* hSupObj)
{

    return (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_RAYMAN_CUSTOM_BIT) == C_ulDNM_RAYMAN_CUSTOM_BIT;
}

ACP_tdxBool MEC_fn_bNoMove(struct DNM_stDynamics* p_stDynamic)
{
    if ((!MTH_M_bEqualZero(p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX)) || (!MTH_M_bEqualZero(p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY)) || (!MTH_M_bEqualZero(p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ))) return 0;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x4) ? 1 : 0) return 0;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x1) ? 1 : 0) return 0;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0xE0000) ? 1 : 0) return 0;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x20000000) ? 1 : 0) return 0;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x700000) ? 1 : 0) return 0;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x2) ? 1 : 0)
    {
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x400) ? 1 : 0) return 0;
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x20000000) ? 1 : 0) return 0;
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x800) ? 1 : 0) return 0;
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 0x3800000) ? 1 : 0) return 0;
    }
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4) ? 1 : 0)
    {
        if ((unsigned char)(p_stDynamic->m_tdstDynamicsComplexBlock.m_hPlatform != NULL)) return 0;
    }
    return 1;
}

void __cdecl MEC_fn_vSlowMode (struct DNM_stDynamics *p_stDynamic, long lMode)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ *p_stSpeed;
	struct MTH3D_tdstVector_ stVector, stNewPosition;
	MTH_tdxReal xInvMode;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	xInvMode = MTH_M_xInv (MTH_M_xDoubleToReal(lMode));

	MTH3D_M_vSubVector ( &stVector, p_stCurrentPosition, p_stPreviousPosition );
	MTH3D_M_vMulScalarVector ( &stVector, xInvMode , &stVector );
	MTH3D_M_vAddVector ( &stNewPosition, p_stPreviousPosition, &stVector );
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stNewPosition );

	p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
	MTH3D_M_vMulScalarVector ( p_stSpeed, xInvMode , p_stSpeed );
}

void __cdecl MEC_fn_vNormalMode (struct DNM_stDynamics *p_stDynamic, long lMode)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ *p_stSpeed;
	struct MTH3D_tdstVector_ stVector, stNewPosition;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stVector, p_stCurrentPosition, p_stPreviousPosition );
	MTH3D_M_vMulScalarVector ( &stVector, MTH_M_xDoubleToReal(lMode) , &stVector );
	MTH3D_M_vSubVector ( &stNewPosition, p_stCurrentPosition, &stVector );
	POS_fn_vSetTranslationVector ( hPreviousMatrix, &stNewPosition );

	p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
	MTH3D_M_vMulScalarVector ( p_stSpeed, MTH_M_xDoubleToReal(lMode) , p_stSpeed );
}

void __cdecl MEC_fn_vRepeatMove (struct DNM_stDynamics *p_stDynamic)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stVector;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	p_stPreviousPosition = POS_fn_p_stGetTranslationVector ( hPreviousMatrix );
	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );

	MTH3D_M_vSubVector ( &stVector, p_stCurrentPosition, p_stPreviousPosition );
	POS_fn_vSetTranslationVector ( hPreviousMatrix, p_stCurrentPosition );
	MAT_fn_vTranslate ( hCurrentMatrix, &stVector );
}
