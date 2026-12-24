#include "AI.h"
#include "GAM.h"
#include "HDL.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "SCT.h"
#include "SPO.h"
#include "MEC.h"
#include "SHW.h"
#include "ago.h"

#include "GLI.h"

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
#define SHW_C_xMinZValueForShadowedFace  MTH_M_xConstFloatToReal(0.5f)
static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}
static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }
MTH_tdxReal SHW_fn_vComputeZofShadowPoint (struct MTH3D_tdstVector_ *_p_stPickedPoint, struct MTH3D_tdstVector_ *_p_stGlobalNormalOfPickedFace, MTH_tdxReal _xInvGlobalNormalxZ, MTH_tdxReal _xOffsetX, MTH_tdxReal _xOffsetY);

void SECT_fn_vGetMinPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMinPoint)
{
    MTH3D_M_vCopyVector(_p_stMinPoint, &_hSector->stMinMaxPoints[0]);
}

void FUN_0051a900(short hDevice)
{
    long i;
    struct GEO_tdstGeometricObject_ **p_hHandleGeoShwObj = g_p_hHandleOfGeometricShadowObject;

    for (i = 10; i != 0; i--, p_hHandleGeoShwObj++)
    {
        if (*p_hHandleGeoShwObj)
            FUN_00489500(*p_hHandleGeoShwObj);
    }
    FUN_00495a30();
}

void SHW_fn_vGlobalInitShadowCounter(void)
{
    SHW_fn_vInitShadowCounter();
}

void SHW_fn_vInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

void SHW_fn_vSentToViewPort(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hHandleOfCharacter, void* _p_vUnused, int _lSectorDrawmask, ACP_tdxHandleOfObject _hHandleOfGeometricShadowObject)
{
    int lAdditionnalDrawMask = 0;
    float fGlobalAlphaTemp;
    float fTransparenceLevel;

    g_hShadowPolygonVisualMaterial = M_GetMSHandle(_hHandleOfCharacter,3dData)->p_stShadowVisualMaterial;
    GEO_vSetVisualMaterialOfIndexedTriangles(_hHandleOfGeometricShadowObject, g_p_hHandleOfElementForShadow[g_xIndexOfShadow], g_hShadowPolygonVisualMaterial);
    HIE_fn_bLoadIdentity();

    if (fn_ulStandardGameGetCustomBitsSO(_hHandleOfCharacter) & GAM_C_CustBitUsesTransparencyZone)
    {
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        fTransparenceLevel = HIE_fn_fGetSuperObjectTransparenceLevel(_hHandleOfCharacter);
        GLI_vSetGlobalAlpha(GEO_xGetZFarTransparencyLevel() * fTransparenceLevel);
        _lSectorDrawmask &= ~(GLI_C_lNotForceZSorting | GLI_C_lIsNotGrided);
    }
    else if (!(HIE_fn_lGetSuperObjectDrawMask(_hHandleOfCharacter) & GLI_C_lIsNotGrided))
    {
        _lSectorDrawmask &= ~(GLI_C_lNotForceZSorting | GLI_C_lIsNotGrided);
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        fTransparenceLevel = HIE_fn_fGetSuperObjectTransparenceLevel(_hHandleOfCharacter);
        GLI_vSetGlobalAlpha(fTransparenceLevel);
    }
    else
    {
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        GLI_vSetGlobalAlpha(255.0f);
        lAdditionnalDrawMask = - GLI_C_lNotForceZSorting - GLI_C_lIsWriteZBuffer;
    }

    FUN_00489aa0(_hHandleOfGeometricShadowObject);
    FUN_00495930();
    GLI_xSendObjectToViewportWithLights(_p_stVpt, _hHandleOfGeometricShadowObject, lAdditionnalDrawMask | _lSectorDrawmask);
    GLI_vSetGlobalAlpha(fGlobalAlphaTemp);
    HIE_fn_bPopMatrix();
}

MTH_tdxReal SHW_fn_vComputeZofShadowPoint (struct MTH3D_tdstVector_	*_p_stPickedPoint,
										   struct MTH3D_tdstVector_	*_p_stGlobalNormalOfPickedFace,
										   MTH_tdxReal		_xInvGlobalNormalxZ,
										   MTH_tdxReal		_xOffsetX,
										   MTH_tdxReal		_xOffsetY)
{
	return (MTH_M_xSub (_p_stPickedPoint->xZ,
		MTH_M_xMul(_xInvGlobalNormalxZ,
			   MTH_M_xAdd(
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xX, MTH_M_xSub(_xOffsetX, _p_stPickedPoint->xX)),
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xY, MTH_M_xSub(_xOffsetY, _p_stPickedPoint->xY))
											 )
								  )
						)
		   );
}

unsigned char SHW_bDidCharacterHaveAShadowLastFrame(struct HIE_tdstSuperObject_* _hHandleOfCharacter)
{
    int i;
    i = 0;
    while (i < g_xIndexOfShadow) {
        if (p_hHandleOfShadowedSuperObject[i] == _hHandleOfCharacter) {
            return 1;
        }
        i++;
    }
    return 0;
}

void SHW_fn_vDrawShadow (	struct GLD_tdstViewportAttributes_ *_p_stVpt,
							struct HIE_tdstSuperObject_*			_hHandleOfCharacter,
							struct HIE_tdstSuperObject_*			_hSprObjSector,
							long								_lSectorDrawmask)
{
	struct MTH3D_tdstVector_                stGlobalNormalOfPickedFace,stStartPicking,stVertexAB,stPickedPoint;
	GEO_tdxHandleToMatrix           hGlobalMatrixOfCharacter;
	MTH_tdxReal                     xCoefAltitude;
	MTH_tdxReal                     xScaleX;
	MTH_tdxReal                     xScaleY;
	ACP_tdxHandleOfObject			hHandleOfGeometricShadowObject;
	struct HIE_tdstSuperObject_*		hTest = NULL;
	long							lShadow;
	struct GLI_tdstMaterial_		*hShadowMaterial;
	short							xLevelOfQualityOfShadows;
	unsigned char					bNoShadow;

	hShadowMaterial = M_GetMSHandle(_hHandleOfCharacter,3dData)->p_stShadowVisualMaterial;
	xLevelOfQualityOfShadows = M_GetMSHandle(_hHandleOfCharacter,3dData)->xShadowQuality;

	bNoShadow = (hShadowMaterial == NULL);
	if (bNoShadow == TRUE)
		return;

	if (!bNoShadow)
	{
		for (lShadow = 0; lShadow < g_xIndexOfShadow; lShadow++)
		{
			if (p_hHandleOfShadowedSuperObject[lShadow] == _hHandleOfCharacter)
			{
				SHW_g_bCurrentlyDrawingShadow = TRUE;
				SHW_fn_vSentToViewPort(_p_stVpt, _hHandleOfCharacter, _hSprObjSector, _lSectorDrawmask, g_p_hHandleOfGeometricShadowObject[lShadow]);
				SHW_g_bCurrentlyDrawingShadow = FALSE;
				return;
			}
		}
	}

	if( HIE_fn_SO_bIsSuperimposed(_hHandleOfCharacter) ||
		!fn_bf1StandardGameGetIsActive(M_GetMSHandle(_hHandleOfCharacter,StandardGame)))
		return;

	if( ( fn_ulStandardGameGetCustomBitsSO(_hHandleOfCharacter) & GAM_C_CustBitUsesTransparencyZone )
	    && ( GEO_xGetZFarTransparencyLevel() == MTH_C_ZERO ) )
		return;

	if (xLevelOfQualityOfShadows == 0 || xLevelOfQualityOfShadows == 3)
		return;

	SHW_g_bCurrentlyDrawingShadow = TRUE;
	if (g_xIndexOfShadow < SHW_C_xNbMaxOfShadows)
	{
		struct HIE_tdstSuperObject_ *hCurrentPerso, *hHandleOfFather;
		struct SECT_tdstListOfSOCharacters_*				hCharacterList;
		struct SECT_tdstListOfSOSectorsInCollisionInteraction_*	hCollisionElement;
		struct SECT_tdstListOfSOSectorsInActivityInteraction_*	hInteractionElement;
		long											i,j;
		int												bFound = FALSE;

		hGlobalMatrixOfCharacter=HIE_fn_hGetSuperObjectGlobalMatrix(_hHandleOfCharacter);
		MTH3D_M_vNullVector(&stGlobalNormalOfPickedFace);
		MTH3D_M_vNullVector(&stPickedPoint);
		MTH3D_M_vCopyVector(&stStartPicking, (struct MTH3D_tdstVector_ *)&hGlobalMatrixOfCharacter->stTransformMatrix.stCol_3);
		hHandleOfGeometricShadowObject = g_p_hHandleOfGeometricShadowObject[g_xIndexOfShadow];
		p_hHandleOfShadowedSuperObject[g_xIndexOfShadow] = _hHandleOfCharacter;
		xScaleX = MTH_M_xAbs(fn_x3dDataGetShadowScaleX(M_GetMSHandle(_hHandleOfCharacter,3dData)));
		xScaleY = MTH_M_xAbs(fn_x3dDataGetShadowScaleY(M_GetMSHandle(_hHandleOfCharacter,3dData)));

		stStartPicking.xZ = MTH_M_xAdd(stStartPicking.xZ, MTH_M_xConstFloatToReal(0.3f));
		MTH3D_M_vSetVectorElements(&stVertexAB, MTH_C_ZERO, MTH_C_ZERO, MTH_M_xConstFloatToReal(-30.0f));

		g_ulSpoMask = 0;

		hHandleOfFather = HIE_fn_hGetSuperObjectFather(_hHandleOfCharacter);
		if (HIE_fn_ulGetSuperObjectType(hHandleOfFather) & HIE_C_ulActor)
		{
			if ( (fn_ulStandardGameGetCustomBitsSO(hHandleOfFather) & GAM_C_CustBitShadowOnMe) &&
				(fn_bf1StandardGameGetIsActive(M_GetMSHandle(hHandleOfFather,StandardGame))) )
			{
				if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,hHandleOfFather,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL))
				{
					bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
				}
			}
		}
		else
		{
			SECT_M_ForEachCharListInSector(_hSprObjSector,hCharacterList,i)
			{
				hCurrentPerso = SECT_GetCharacterInList(hCharacterList);
				if (hCurrentPerso != _hHandleOfCharacter)
				{
					if ( (fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & GAM_C_CustBitShadowOnMe) &&
						(fn_bf1StandardGameGetIsActive(M_GetMSHandle(hCurrentPerso,StandardGame))) )
					{
						if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,hCurrentPerso,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL))
						{
							bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
						}
					}
				}
			}

			g_ulSpoMask = HIE_C_Flag_ulNoShadowOnMe;

			if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,_hSprObjSector,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL))
			{
				bFound |= (MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace));
			}

			g_ulSpoMask = 0;

			SECT_M_ForEachActivityNodeInActivityInteractionList(_hSprObjSector,hInteractionElement,i)
			{
				struct MTH3D_tdstVector_				stMin, stMax;
				struct HIE_tdstSuperObject_*		hSector;
				struct SECT_tdstSector_*	hSectorObject;

				hSector = SECT_GetSectorInActivityList(hInteractionElement);
				hSectorObject = (struct SECT_tdstSector_*) HIE_fn_hGetSuperObjectObject(hSector);

				SECT_fn_vGetMinPointInBorder(hSectorObject, &stMin);
				SECT_fn_vGetMaxPointInBorder(hSectorObject, &stMax);
				if (INT_fn_bDetectIntersectSegmentWithBox (&stStartPicking, &stVertexAB, &stMin, &stMax, 0))
				{
					SECT_M_ForEachCharListInSector(hSector,hCharacterList,j)
					{
						hCurrentPerso = SECT_GetCharacterInList(hCharacterList);
						if ((fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & GAM_C_CustBitShadowOnMe) &&
							(fn_bf1StandardGameGetIsActive(M_GetMSHandle(hCurrentPerso,StandardGame))))
						{
							if( HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,hCurrentPerso,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL) )
							{
								bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
							}
						}
					}
				}
			}

			g_ulSpoMask = HIE_C_Flag_ulNoShadowOnMe;
			SECT_M_ForEachCollisionNodeInCollisionInteractionList(_hSprObjSector,hCollisionElement,i)
			{
				struct HIE_tdstSuperObject_* hSector;
				hSector = SECT_GetSectorInCollisionList(hCollisionElement);
				if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking, &stVertexAB, hSector, &stPickedPoint, &stGlobalNormalOfPickedFace, &hTest, NULL))
				{
					bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
				}
			}
		}

		if (bFound && MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace) )
		{
			struct MTH3D_tdstVector_		stPointOfShadowRectangle;
			struct MTH3D_tdstVector_		stCharacterRotation;
			struct MTH3D_tdstVector_		stDblPicked;
			struct ACP_tdst2DUVValues_		stUV;
			struct GEO_tdstElementIndexedTriangles_	*p_stElement;
			MTH_tdxReal				xAX, xBX, xAY, xBY;
			MTH_tdxReal xInvGlobalNormalxZ = MTH_M_xInv(stGlobalNormalOfPickedFace.xZ);

			MAT_fn_vGetRotationVectors(hGlobalMatrixOfCharacter ,&stCharacterRotation, &stPointOfShadowRectangle,&stPointOfShadowRectangle) ;

			stCharacterRotation.xZ = MTH_C_ZERO;
			if (MTH_M_bLess(MTH_M_xAbs(stCharacterRotation.xX), MTH_M_xConstFloatToReal(0.1f)) &&
				MTH_M_bLess(MTH_M_xAbs(stCharacterRotation.xY), MTH_M_xConstFloatToReal(0.1f)))
			{
				stCharacterRotation.xX = MTH_M_xConstFloatToReal(0.70710677f);
				stCharacterRotation.xY = MTH_M_xConstFloatToReal(0.70710677f);
			}
			MTH3D_M_vNormalizeVector(&stCharacterRotation, &stCharacterRotation);

			xCoefAltitude = MTH_M_xInv(MTH_M_xAdd(MTH_C_ONE, MTH_M_xMul(MTH_M_xConstFloatToReal(0.3f), MTH_M_xSub(stStartPicking.xZ, stPickedPoint.xZ))));
			xScaleX = MTH_M_xMul(xScaleX, xCoefAltitude);
			xScaleY = MTH_M_xMul(xScaleY, xCoefAltitude);

			xAX = MTH_M_xMul(stCharacterRotation.xX, xScaleX);
			xBX = MTH_M_xMul(stCharacterRotation.xX, xScaleY);
			xAY = MTH_M_xMul(stCharacterRotation.xY, xScaleX);
			xBY = MTH_M_xMul(stCharacterRotation.xY, xScaleY);

			if (((g_cSinusEffectState == 1) && ((HIE_fn_lGetSuperObjectDrawMask(hTest) & GLI_C_lHasNotSinusEffect) == 0)) ||
				((g_cSinusEffectState == 2) && ((HIE_fn_lGetSuperObjectDrawMask(hTest) & GLI_C_lHasNotSinusEffect) != 0)) ||
				(g_cSinusEffectState == 3))
			{
				stPickedPoint.xZ = MTH_M_xAdd(stPickedPoint.xZ, stSinEffectAmp.xZ);
				if ((stStartPicking.xZ - stPickedPoint.xZ) < MTH_M_xConstFloatToReal(0.3f))
					stPickedPoint.xZ = MTH_M_xSub(stStartPicking.xZ, MTH_M_xConstFloatToReal(0.3f));
			}
			stPickedPoint.xZ = MTH_M_xAdd(stPickedPoint.xZ, MTH_M_xConstFloatToReal(0.06f));

			stPointOfShadowRectangle.xX = MTH_M_xAdd(stPickedPoint.xX, MTH_M_xSub(xAX, xBY));
			stPointOfShadowRectangle.xY = MTH_M_xAdd(stPickedPoint.xY, MTH_M_xAdd(xAY, xBX));
			stPointOfShadowRectangle.xZ = SHW_fn_vComputeZofShadowPoint(&stPickedPoint, &stGlobalNormalOfPickedFace, xInvGlobalNormalxZ, stPointOfShadowRectangle.xX, stPointOfShadowRectangle.xY);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 0);
			stUV.xU = MTH_C_ZERO;
			stUV.xV = MTH_C_ZERO;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 0, &stUV);

			MTH3D_M_vMulScalarVector(&stDblPicked,MTH_M_xConstFloatToReal(2.0f),&stPickedPoint);
			stPointOfShadowRectangle.xX = MTH_M_xSub(stDblPicked.xX,stPointOfShadowRectangle.xX);
			stPointOfShadowRectangle.xY = MTH_M_xSub(stDblPicked.xY,stPointOfShadowRectangle.xY);
			stPointOfShadowRectangle.xZ = MTH_M_xSub(stDblPicked.xZ,stPointOfShadowRectangle.xZ);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 2);
			stUV.xU = MTH_C_ONE;
			stUV.xV = MTH_C_ONE;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 2, &stUV);

			stPointOfShadowRectangle.xX = MTH_M_xAdd(stPickedPoint.xX, MTH_M_xAdd(xAX, xBY));
			stPointOfShadowRectangle.xY = MTH_M_xAdd(stPickedPoint.xY, MTH_M_xSub(xAY, xBX));
			stPointOfShadowRectangle.xZ = SHW_fn_vComputeZofShadowPoint(&stPickedPoint, &stGlobalNormalOfPickedFace, xInvGlobalNormalxZ, stPointOfShadowRectangle.xX, stPointOfShadowRectangle.xY);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 1);
			stUV.xU = MTH_C_ONE;
			stUV.xV = MTH_C_ZERO;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 1, &stUV);

			stPointOfShadowRectangle.xX = MTH_M_xSub(stDblPicked.xX, stPointOfShadowRectangle.xX);
			stPointOfShadowRectangle.xY = MTH_M_xSub(stDblPicked.xY, stPointOfShadowRectangle.xY);
			stPointOfShadowRectangle.xZ = MTH_M_xSub(stDblPicked.xZ, stPointOfShadowRectangle.xZ);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 3);
			stUV.xU = MTH_C_ZERO;
			stUV.xV = MTH_C_ONE;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 3, &stUV);

			GEO_vSetFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 0, 0, 3, 1);
			GEO_vSetIndexedUVOfFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 0, 0, 3, 1);
			GEO_vSetFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 1, 1, 3, 2);
			GEO_vSetIndexedUVOfFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 1, 1, 3, 2);

			hHandleOfGeometricShadowObject->xNbPoints = 4;
			p_stElement = (struct GEO_tdstElementIndexedTriangles_ *)(hHandleOfGeometricShadowObject->d_stListOfElements[0]);
			p_stElement->xNbFaces = 2;

			SHW_fn_vSentToViewPort(_p_stVpt, _hHandleOfCharacter, _hSprObjSector, _lSectorDrawmask, hHandleOfGeometricShadowObject);
			g_xIndexOfShadow++;
		}
	}
	SHW_g_bCurrentlyDrawingShadow = FALSE;
}
