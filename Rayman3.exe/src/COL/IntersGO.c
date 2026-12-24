#include "COL.h"

#include "MTH.h"
#include "PIC.h"

#include "GEO.h"

#include "GMT.h"
#include <stddef.h>

void GEO_vGetGameMaterialOfIndexedTriangles( ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, struct GMT_tdstGameMaterial_* *p_hMaterial);

#define MTH3D_M_xVectorGap(VectA, VectB)                                                \
                        (MTH_M_xSqrt( MTH3D_M_xVectorGapSqr(VectA, VectB) ))

void INT_fn_vViewAndAddFaceElementInList ( ACP_tdxIndex xNbMaxElements,
                                           ACP_tdxIndex *p_xNbElements,
                                           GLI_tdstDataOfElement *d_stDataOfElement,
                                           struct MTH3D_tdstVector_ *p_stVertexA,
                                           ACP_tdxBool bBack,
                                           struct MTH3D_tdstVector_ *p_stHit,
                                           ACP_tdxIndex xElements,
                                           ACP_tdxIndex xDataElementIndex )
{
  ACP_tdxIndex xFaceIndex;
  MTH_tdxReal xDistance;

  if ( !(bBack) )
  {
    xDistance = MTH3D_M_xVectorGap ( p_stHit, p_stVertexA );

    xFaceIndex = *p_xNbElements;
    while ( ( 0 < xFaceIndex ) && ( xDistance < d_stDataOfElement[xFaceIndex-1].xDistance ) )
    {
      if ( xFaceIndex < xNbMaxElements )
      {

        memcpy ( &(d_stDataOfElement[xFaceIndex]), &(d_stDataOfElement[xFaceIndex-1]), sizeof ( GLI_tdstDataOfElement ) );
      }
      xFaceIndex--;
    }

    if ( xFaceIndex < xNbMaxElements )
    {

      MTH3D_M_vCopyVector ( &(d_stDataOfElement[xFaceIndex].stHit), p_stHit );
      d_stDataOfElement[xFaceIndex].xDistance = xDistance;
      d_stDataOfElement[xFaceIndex].xElements = xElements;
      d_stDataOfElement[xFaceIndex].xIndexOfFace = xDataElementIndex;
      if ( (*p_xNbElements) < xNbMaxElements )
        (*p_xNbElements)++;
    }
  }
}

ACP_tdxBool INT_fn_bIntersectSegmentWithFaceOfCollideObject ( struct MTH3D_tdstVector_ *p_stVertexA,
                                                                struct MTH3D_tdstVector_ *p_stVertexB,
                                                                struct MTH3D_tdstVector_ *p_stVectAB,
                                                                struct COL_tdstCollideObject_ *p_stGeomObj,
                                                                ACP_tdxIndex xNbMaxElements,
                                                                ACP_tdxIndex *p_xNbElements,
                                                                GLI_tdstDataOfElement *d_stDataOfElement )
{
	ACP_tdxIndex                      xElementIndex;
	COL_tdxFaceIndex                  * p_xListIndex;
	struct COL_tdstElementIndexedTriangles_   * p_stElementIndexedTriangles;
	struct GEO_tdstElementSpheres_            * p_stElementSpheres;
	struct GEO_tdstElementAlignedBoxes_       * p_stElementAlignedBoxes;
	ACP_tdxIndex                      xDataElementIndex;
	ACP_tdxIndex                      xNodeIndex;
	ACP_tdxIndex                      xIndex;
	struct MTH3D_tdstVector_                  *p_stVertex1;
	struct MTH3D_tdstVector_                  *p_stVertex2;
	struct MTH3D_tdstVector_                  *p_stVertex3;
	struct MTH3D_tdstVector_                  *p_stNormal;
	MTH_tdxReal xDPlan;
	struct GEO_tdstIndexedSphere_             *p_stIndexedSphere;
	struct GEO_tdstIndexedAlignedBox_         *p_stIndexedAlignedBox;
	struct MTH3D_tdstVector_                  *p_stCenter;
	struct MTH3D_tdstVector_                  *p_stMinPoint;
	struct MTH3D_tdstVector_                  *p_stMaxPoint;
	struct MTH3D_tdstVector_                  stNormal;

	ACP_tdxBool bBack = FALSE;
	MTH_tdxReal xT;
	struct MTH3D_tdstVector_ stHit;

	ACP_tdxIndex					xNumberOfSelectedNodes;
	struct COL_tdstOctreeNode_*				aDEF_pstSelectedNode[COL_C_xMaxSelectedNodes];
	MTH_tdxReal						aDEF_xSelectedT[COL_C_xMaxSelectedNodes];
	ACP_tdxIndex					xNbElements;
	struct GMT_tdstGameMaterial_*		hMaterial = NULL;
	struct GMT_tdstCollideMaterial_*	hCM = NULL;

	*p_xNbElements = 0;

	if ( p_stGeomObj->p_stOctree == NULL )
	{

		for ( xElementIndex = 0 ; xElementIndex < p_stGeomObj->xNbElements ; xElementIndex++ )
		{
			switch ( p_stGeomObj->d_xListOfElementsTypes[xElementIndex] )
			{
			case GEO_C_xElementIndexedTriangles :
				if ( g_xMask != 0 )
				{
					GEO_vGetGameMaterialOfIndexedTriangles( p_stGeomObj, xElementIndex, &hMaterial );
					if ( hMaterial != NULL )
					{
						hCM = GMT_fn_hGetCollideMaterial( hMaterial );
						if (hCM != GMT_C_InvalidCollideMaterial)
						{

							if ((GMT_fn_hGetCollideMaterialIdentifier( hCM ) & g_xMask ) == 0x0000 )
								break;
						}
						else
							break;
					}
					else
						break;
				}

				p_stElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

				for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementIndexedTriangles->xNbFaces ; xDataElementIndex++ )
				{

					p_stVertex1 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[0];
					p_stVertex2 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[1];
					p_stVertex3 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[2];

					p_stNormal = p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex;

					xDPlan = MTH_M_xNeg ( MTH3D_M_xDotProductVector ( p_stNormal, p_stVertex1 ) );

					if
						(
						INT_fn_bIntersectSegmentWithTriangle ( p_stVertexA, p_stVectAB,
						p_stVertex1, p_stVertex2, p_stVertex3,
						p_stNormal, xDPlan, &xT, &stHit )
						)
					{
						INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
							p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
					}
				}
				break;

			case GEO_C_xElementSpheres :
				p_stElementSpheres = (struct GEO_tdstElementSpheres_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

				for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementSpheres->xNbSpheres ; xDataElementIndex++ )
				{

					p_stIndexedSphere = p_stElementSpheres->d_stListOfSpheres + xDataElementIndex;

					p_stCenter = p_stGeomObj->d_stListOfPoints + p_stIndexedSphere->xCenterPoint;

					if
						(
						INT_fn_bIntersectSegmentWithSphere ( p_stVertexA, p_stVectAB,
						p_stCenter, p_stIndexedSphere->xRadius,
						&xT, &stHit, &stNormal )
						)
					{
						INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
							p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
					}
				}
				break;

			case GEO_C_xElementAlignedBoxes :
				p_stElementAlignedBoxes = (struct GEO_tdstElementAlignedBoxes_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

				for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementAlignedBoxes->xNbAlignedBoxes ; xDataElementIndex++ )
				{

					p_stIndexedAlignedBox = p_stElementAlignedBoxes->d_stListOfAlignedBoxes + xDataElementIndex;

					p_stMinPoint = p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMinPoint;
					p_stMaxPoint = p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMaxPoint;

					if
						(
						INT_fn_bIntersectSegmentWithBox ( p_stVertexA, p_stVertexB, p_stVectAB,
						p_stMinPoint, p_stMaxPoint,
						&xT, &stHit, &stNormal )
						)
					{
						INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
							p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
					}
				}
				break;

			default :
				break;
			}
		}
	}
	else
	{
		COL_fn_vExploreOctreeWithSegment ( p_stGeomObj->p_stOctree, p_stVertexA, p_stVectAB,
			aDEF_pstSelectedNode, aDEF_xSelectedT, &xNumberOfSelectedNodes );

		COL_g_lFacesTagCounter++;

		for ( xNodeIndex = 0 ; xNodeIndex < xNumberOfSelectedNodes ; xNodeIndex++ )
		{
			xNbElements  = *((COL_tdxFaceIndexDouble*)aDEF_pstSelectedNode[xNodeIndex]->d_xFaceIndexList);
			p_xListIndex = (COL_tdxFaceIndex*)(((COL_tdxFaceIndexDouble*)aDEF_pstSelectedNode[xNodeIndex]->d_xFaceIndexList)+1);

			for ( xIndex = 0 ; xIndex < xNbElements ; xIndex++ )
			{
				if ((*p_xListIndex) < COL_C_MaxIndex)
					xElementIndex = (ACP_tdxIndex) (*(p_xListIndex ++));
				else
				{
					ACP_tdxIndex xData;

					xData = (ACP_tdxIndex)(*(p_xListIndex ++));
					xData <<= 8;
					xData += (ACP_tdxIndex)(*(p_xListIndex ++));
					xData &= ~COL_C_OverflowIndex;
					xElementIndex = xData;
				}

				if ((*p_xListIndex) < COL_C_MaxIndex)
					xDataElementIndex = (ACP_tdxIndex) (*(p_xListIndex ++));
				else
				{
					ACP_tdxIndex xData;

					xData = (ACP_tdxIndex)(*(p_xListIndex ++));
					xData <<= 8;
					xData += (ACP_tdxIndex)(*(p_xListIndex ++));
					xData &= ~COL_C_OverflowIndex;
					xDataElementIndex = xData;
				}

				if
					(
					COL_g_d_lTaggedFacesTable[(p_stGeomObj->p_stOctree)->d_xElementBasesTable[xElementIndex] + xDataElementIndex]
					!= COL_g_lFacesTagCounter
					)
				{
					switch ( p_stGeomObj->d_xListOfElementsTypes[xElementIndex] )
					{
					case GEO_C_xElementIndexedTriangles :
						if (g_xMask != 0)
						{
							GEO_vGetGameMaterialOfIndexedTriangles( p_stGeomObj, xElementIndex, &hMaterial );
							if ( hMaterial != NULL)
							{
								hCM = GMT_fn_hGetCollideMaterial( hMaterial );
								if (hCM != GMT_C_InvalidCollideMaterial)
								{

									if ((GMT_fn_hGetCollideMaterialIdentifier( hCM ) & g_xMask ) == 0x0000 )
										break;
								}
								else
									break;
							}
							else
								break;
						}
						p_stElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

						p_stVertex1 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[0];
						p_stVertex2 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[1];
						p_stVertex3 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[2];

						p_stNormal = p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex;

						xDPlan = MTH_M_xNeg ( MTH3D_M_xDotProductVector ( p_stNormal, p_stVertex1 ) );

						if
							(
							INT_fn_bIntersectSegmentWithTriangle ( p_stVertexA, p_stVectAB,
							p_stVertex1, p_stVertex2, p_stVertex3,
							p_stNormal, xDPlan, &xT, &stHit )
							)
						{
							INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
								p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
						}
						break;

					case GEO_C_xElementSpheres :
						p_stElementSpheres = (struct GEO_tdstElementSpheres_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

						p_stIndexedSphere = p_stElementSpheres->d_stListOfSpheres + xDataElementIndex;

						p_stCenter = p_stGeomObj->d_stListOfPoints + p_stIndexedSphere->xCenterPoint;

						if
							(
							INT_fn_bIntersectSegmentWithSphere ( p_stVertexA, p_stVectAB,
							p_stCenter, p_stIndexedSphere->xRadius,
							&xT, &stHit, &stNormal )
							)
						{
							INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
								p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
						}
						break;

					case GEO_C_xElementAlignedBoxes :
						p_stElementAlignedBoxes = (struct GEO_tdstElementAlignedBoxes_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

						p_stIndexedAlignedBox = p_stElementAlignedBoxes->d_stListOfAlignedBoxes + xDataElementIndex;

						p_stMinPoint = p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMinPoint;
						p_stMaxPoint = p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMaxPoint;

						if
							(
							INT_fn_bIntersectSegmentWithBox ( p_stVertexA, p_stVertexB, p_stVectAB,
							p_stMinPoint, p_stMaxPoint,
							&xT, &stHit, &stNormal )
							)
						{
							INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
								p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
						}
						break;

					default :
						break;
					}

					COL_g_d_lTaggedFacesTable[(p_stGeomObj->p_stOctree)->d_xElementBasesTable[xElementIndex] + xDataElementIndex]
						= COL_g_lFacesTagCounter;
				}
			}
		}
	}

	return (*p_xNbElements) > 0;
}

ACP_tdxBool INT_fn_bIntersectSegmentWithFaceOfGeometricObject ( struct MTH3D_tdstVector_ *p_stVertexA,
                                                                struct MTH3D_tdstVector_ *p_stVertexB,
                                                                struct MTH3D_tdstVector_ *p_stVectAB,
                                                                struct GEO_tdstGeometricObject_ *p_stGeomObj,
                                                                ACP_tdxIndex xNbMaxElements,
                                                                ACP_tdxIndex *p_xNbElements,
                                                                GLI_tdstDataOfElement *d_stDataOfElement )
{
	ACP_tdxIndex                      xElementIndex;
	struct GEO_tdstElementIndexedTriangles_   * p_stElementIndexedTriangles;
	struct GEO_tdstElementSpheres_            * p_stElementSpheres;
	struct GEO_tdstElementAlignedBoxes_       * p_stElementAlignedBoxes;
	ACP_tdxIndex                      xDataElementIndex;
	struct MTH3D_tdstVector_                  *p_stVertex1;
	struct MTH3D_tdstVector_                  *p_stVertex2;
	struct MTH3D_tdstVector_                  *p_stVertex3;
	struct MTH3D_tdstVector_                  *p_stNormal;
	MTH_tdxReal xDPlan;
	struct GEO_tdstIndexedSphere_             *p_stIndexedSphere;
	struct GEO_tdstIndexedAlignedBox_         *p_stIndexedAlignedBox;
	struct MTH3D_tdstVector_                  *p_stCenter;
	struct MTH3D_tdstVector_                  *p_stMinPoint;
	struct MTH3D_tdstVector_                  *p_stMaxPoint;
	struct MTH3D_tdstVector_                  stNormal;

	ACP_tdxBool bBack = FALSE;
	MTH_tdxReal xT;
	struct MTH3D_tdstVector_ stHit;

	*p_xNbElements = 0;

		for ( xElementIndex = 0 ; xElementIndex < p_stGeomObj->xNbElements ; xElementIndex++ )
		{
			switch ( p_stGeomObj->d_xListOfElementsTypes[xElementIndex] )
			{
			case GEO_C_xElementIndexedTriangles :

				p_stElementIndexedTriangles = (struct GEO_tdstElementIndexedTriangles_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

				for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementIndexedTriangles->xNbFaces ; xDataElementIndex++ )
				{

					p_stVertex1 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[0];
					p_stVertex2 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[1];
					p_stVertex3 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[2];

					p_stNormal = p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex;

					xDPlan = MTH_M_xNeg ( MTH3D_M_xDotProductVector ( p_stNormal, p_stVertex1 ) );

					if
						(
						INT_fn_bIntersectSegmentWithTriangle ( p_stVertexA, p_stVectAB,
						p_stVertex1, p_stVertex2, p_stVertex3,
						p_stNormal, xDPlan, &xT, &stHit )
						)
					{
						INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
							p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
					}
				}
				break;

			case GEO_C_xElementSpheres :
				p_stElementSpheres = (struct GEO_tdstElementSpheres_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

				for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementSpheres->xNbSpheres ; xDataElementIndex++ )
				{

					p_stIndexedSphere = p_stElementSpheres->d_stListOfSpheres + xDataElementIndex;

					p_stCenter = p_stGeomObj->d_stListOfPoints + p_stIndexedSphere->xCenterPoint;

					if
						(
						INT_fn_bIntersectSegmentWithSphere ( p_stVertexA, p_stVectAB,
						p_stCenter, p_stIndexedSphere->xRadius,
						&xT, &stHit, &stNormal )
						)
					{
						INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
							p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
					}
				}
				break;

			case GEO_C_xElementAlignedBoxes :
				p_stElementAlignedBoxes = (struct GEO_tdstElementAlignedBoxes_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

				for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementAlignedBoxes->xNbAlignedBoxes ; xDataElementIndex++ )
				{

					p_stIndexedAlignedBox = p_stElementAlignedBoxes->d_stListOfAlignedBoxes + xDataElementIndex;

					p_stMinPoint = p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMinPoint;
					p_stMaxPoint = p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMaxPoint;

					if
						(
						INT_fn_bIntersectSegmentWithBox ( p_stVertexA, p_stVertexB, p_stVectAB,
						p_stMinPoint, p_stMaxPoint,
						&xT, &stHit, &stNormal )
						)
					{
						INT_fn_vViewAndAddFaceElementInList ( xNbMaxElements, p_xNbElements, d_stDataOfElement,
							p_stVertexA, bBack, &stHit, xElementIndex, xDataElementIndex );
					}
				}
				break;

			default :
				break;
			}
		}

	return (*p_xNbElements) > 0;
}

ACP_tdxBool INT_fn_bGetInclusionPointInCollideObject ( struct MTH3D_tdstVector_ *p_stPoint,
                                                         struct COL_tdstCollideObject_ *p_stGeomObj )
{
  ACP_tdxIndex                    xElementIndex;
  ACP_tdxIndex                    xDataElementIndex;

  struct COL_tdstElementIndexedTriangles_ *p_stElementIndexedTriangles;
  struct GEO_tdstElementSpheres_          *p_stElementSpheres;
  struct GEO_tdstElementAlignedBoxes_     *p_stElementAlignedBoxes;

  struct GEO_tdstIndexedSphere_           *p_stIndexedSphere;
  struct GEO_tdstIndexedAlignedBox_       *p_stIndexedAlignedBox;

  struct MTH3D_tdstVector_                *p_stVertex1;
  struct MTH3D_tdstVector_                *p_stVertex2;
  struct MTH3D_tdstVector_                *p_stVertex3;
  struct MTH3D_tdstVector_                *p_stNormal;
  MTH_tdxReal                     xDPlan;

  MTH_tdxReal                     xT;
  struct MTH3D_tdstVector_                stHit;

  struct MTH3D_tdstVector_ stZNormal = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE };

  ACP_tdxIndex xNbIntersect;

  for ( xElementIndex = 0 ; xElementIndex < p_stGeomObj->xNbElements ; xElementIndex++ )
  {
    switch ( p_stGeomObj->d_xListOfElementsTypes[xElementIndex] )
    {
      case GEO_C_xElementIndexedTriangles :
        p_stElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

        xNbIntersect = 0;

        for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementIndexedTriangles->xNbFaces ; xDataElementIndex++ )
        {

          p_stVertex1 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[0];
          p_stVertex2 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[1];
          p_stVertex3 = p_stGeomObj->d_stListOfPoints + (p_stElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[2];

          p_stNormal = p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex;

          xDPlan = MTH_M_xNeg ( MTH3D_M_xDotProductVector ( p_stNormal, p_stVertex1 ) );

          if
            (
              INT_fn_bIntersectSegmentWithTriangle ( p_stPoint, &stZNormal,
                                                     p_stVertex1, p_stVertex2, p_stVertex3,
                                                     p_stNormal, xDPlan, &xT, &stHit )
            )
          {
            xNbIntersect ++;
          }
        }

        if ( (xNbIntersect % 2) != 0 )
        {
          return TRUE;
        }
      break;

      case GEO_C_xElementSpheres :
        p_stElementSpheres = (struct GEO_tdstElementSpheres_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

        for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementSpheres->xNbSpheres ; xDataElementIndex++ )
        {

          p_stIndexedSphere = p_stElementSpheres->d_stListOfSpheres + xDataElementIndex;

          if ( INT_fn_bGetInclusionPointInSphere ( p_stPoint, p_stGeomObj->d_stListOfPoints + p_stIndexedSphere->xCenterPoint,
                                                   p_stIndexedSphere->xRadius ) )
          {
            return TRUE;
          }
        }
      break;

      case GEO_C_xElementAlignedBoxes :
        p_stElementAlignedBoxes = (struct GEO_tdstElementAlignedBoxes_ *)(p_stGeomObj->d_stListOfElements[xElementIndex]);

        for ( xDataElementIndex = 0 ; xDataElementIndex < p_stElementAlignedBoxes->xNbAlignedBoxes ; xDataElementIndex++ )
        {

          p_stIndexedAlignedBox = p_stElementAlignedBoxes->d_stListOfAlignedBoxes + xDataElementIndex;

          if ( INT_fn_bGetInclusionPointInBox ( p_stPoint, p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMinPoint,
                                                p_stGeomObj->d_stListOfPoints + p_stIndexedAlignedBox->xMaxPoint ) )
          {
            return TRUE;
          }
        }
      break;

      default :
      break;
    }
  }

  return FALSE;
}
