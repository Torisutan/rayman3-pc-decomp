#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "acp_base.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "LDR/Specif/u_string.h"

struct COL_tdstCollisionCase_ {
    float xCollisionTime;
    struct MTH3D_tdstVector_ stCollisionNormal;
    struct MTH3D_tdstVector_ stCollisionPoint;
    struct GMT_tdstGameMaterial_* hDynamicMaterial;
    struct GMT_tdstGameMaterial_* hStaticMaterial;
    void* p_vParameter1;
    int sParameter2;
    short xDynamicGeomEntity;
    short xStaticGeomEntity;
    struct MTH3D_tdstVector_ stTranslation;
    struct MTH3D_tdstVector_ stMovement;
    struct MTH3D_tdstVector_ stEndPosition;
    float xSphereRadius;
    float m_xSlide1;
    float m_xRebound1;
    float m_xSlide2;
    float m_xRebound2;
};

#define C_wDoubleEdge   2

#define M_bIsVectorsEqualWithEpsilon( VectA, VectB, Eps ) \
        ( MTH_M_bEqualWithEpsilon( MTH3D_M_xGetXofVector( VectA ), MTH3D_M_xGetXofVector( VectB ), Eps ) && \
          MTH_M_bEqualWithEpsilon( MTH3D_M_xGetYofVector( VectA ), MTH3D_M_xGetYofVector( VectB ), Eps ) && \
          MTH_M_bEqualWithEpsilon( MTH3D_M_xGetZofVector( VectA ), MTH3D_M_xGetZofVector( VectB ), Eps ) )

struct COL_tdstCollisionCase_ COL_g_stCollisionCase[COL_C_xMaxNumberOfCollisions];

struct COL_tdstCollisionCase_* COL_g_stCollisionCaseReal = COL_g_stCollisionCase;
int COL_g_lNbElementsInTable = COL_C_xMaxNumberOfCollisions;
int g_NbCollidedEdges = 0;
struct COL_tdstGVForCollision_* g_pstGV = NULL;
struct {
    struct MTH3D_tdstVector_ A;
    struct MTH3D_tdstVector_ B;
    int Ind;
} g_aCollidedEdges[50];

void COL_fn_vResetNbCollidedEdges(void)
{
    g_NbCollidedEdges = 0;
}

int COL_fn_iNbCollidedEdges(void)
{
    return g_NbCollidedEdges;
}

void COL_fn_vGetCollidedEgde(int Ind, struct MTH3D_tdstVector_* _pV1, struct MTH3D_tdstVector_* _pV2, int* i)
{
{
    MTH3D_M_vCopyVector(_pV1, &g_aCollidedEdges[Ind].A);
    MTH3D_M_vCopyVector(_pV2, &g_aCollidedEdges[Ind].B);
    *i = g_aCollidedEdges[Ind].Ind;
}
}

void FUN_0055A210(int Ind)
{
    int i;

    for (i = 0; i < g_NbCollidedEdges; i++)
    {
        if (g_aCollidedEdges[i].Ind >= Ind)
            g_aCollidedEdges[i].Ind++;
    }
}

int FUN_0055A240(int Ind)
{
    if (g_NbCollidedEdges < 50)
    {
        MTH3D_M_vCopyVector(&g_aCollidedEdges[g_NbCollidedEdges].A, g_pstGV->p_stVertex1);
        MTH3D_M_vAddVector(&g_aCollidedEdges[g_NbCollidedEdges].B, g_pstGV->p_stVertex1, &g_pstGV->stEdgeVector);
        g_aCollidedEdges[g_NbCollidedEdges].Ind = Ind;
        return g_NbCollidedEdges++;
    }
    return 0;
}

void COL_fn_vAddInStaticCollisionTable (MTH_tdxReal _xT,
                                        struct MTH3D_tdstVector_ *_p_stTranslation,
                                        struct MTH3D_tdstVector_ *_p_stHit,
                                        struct MTH3D_tdstVector_ *_p_stNormal,
                                        struct GMT_tdstGameMaterial_* _hDynMat,
                                        struct GMT_tdstGameMaterial_* _hStatMat,
                                        ACP_tdxIndex _xDynamicGeomEntity,
                                        ACP_tdxIndex _xStaticGeomEntity,
                                        void *_p_vParameter1,
                                        short _sParameter2,
                                        struct MTH3D_tdstVector_ *_p_stMovement,
                                        MTH_tdxReal      _xSphereRadius,
                                        struct MTH3D_tdstVector_ * _p_stEndPosition)
{
    long            i;
    struct COL_tdstCollisionCase_ * p_stCollisionCase;

	struct GMT_tdstCollideMaterial_* hCollideMaterial;

	hCollideMaterial = GMT_fn_hGetCollideMaterial (_hDynMat);

	if ( (hCollideMaterial!=GMT_C_InvalidCollideMaterial) && (GMT_fn_hGetCollideMaterialIdentifier(hCollideMaterial)&(1<<3)) )
	{

		hCollideMaterial = GMT_fn_hGetCollideMaterial (_hStatMat);
		if ( (hCollideMaterial==GMT_C_InvalidCollideMaterial) || ((GMT_fn_hGetCollideMaterialIdentifier(hCollideMaterial)&4)!=4) )

			return;
	}

    if (_xStaticGeomEntity == COL_C_xHighEdgeEntity ||
        _xStaticGeomEntity == COL_C_xLowEdgeEntity)
    {

		p_stCollisionCase = COL_g_stCollisionCaseReal;

		for (i = 0 ; i < COL_g_lNbElementsInTable ; i ++)
        {

            {

                if (p_stCollisionCase -> xStaticGeomEntity == _xStaticGeomEntity &&
                    p_stCollisionCase -> p_vParameter1 == _p_vParameter1 &&
                    MTH_M_bEqualWithEpsilon (p_stCollisionCase -> xCollisionTime , _xT , MTH_M_xConstFloatToReal(0.001f)) &&
                    M_bIsVectorsEqualWithEpsilon (& p_stCollisionCase -> stCollisionPoint  , _p_stHit    , MTH_M_xConstFloatToReal(0.005f)) &&
                    M_bIsVectorsEqualWithEpsilon (& p_stCollisionCase -> stCollisionNormal , _p_stNormal , MTH_M_xConstFloatToReal(0.005f)))
				{

					p_stCollisionCase -> sParameter2 |= C_wDoubleEdge;
					return;
				}
            }

            p_stCollisionCase ++;
        }
    }

	p_stCollisionCase = COL_g_stCollisionCaseReal;

	for (i = 0 ; i < COL_g_lNbElementsInTable ; i ++)
    {
		if(MTH_M_bEqualWithEpsilon(_xT, p_stCollisionCase->xCollisionTime, MTH_C_EpsilonPlus))
		{

			if(_p_stNormal->xX < p_stCollisionCase->stCollisionNormal.xX)
			{
				int iNumberOfElementToCopy  = 0;
				struct COL_tdstCollisionCase_ * p   = p_stCollisionCase;
				struct COL_tdstCollisionCase_ * end = COL_g_stCollisionCaseReal +  COL_g_lNbElementsInTable ;

				while (p ++ < end) iNumberOfElementToCopy ++;

				if (p == (COL_g_stCollisionCase + (COL_C_xMaxNumberOfCollisions+1))) iNumberOfElementToCopy --;

				if (iNumberOfElementToCopy )
				{
					memmove (p_stCollisionCase + 1 , p_stCollisionCase , iNumberOfElementToCopy * sizeof (COL_g_stCollisionCase [0]));
					FUN_0055A210(i);
				}

				break;
			}
		}
		else
		{
			if (_xT < p_stCollisionCase -> xCollisionTime)
			{
				int iNumberOfElementToCopy  = 0;
				struct COL_tdstCollisionCase_ * p   = p_stCollisionCase;
				struct COL_tdstCollisionCase_ * end = COL_g_stCollisionCaseReal +  COL_g_lNbElementsInTable ;

				while (p ++ < end) iNumberOfElementToCopy ++;
				if (p == (COL_g_stCollisionCase + (COL_C_xMaxNumberOfCollisions + 1))) iNumberOfElementToCopy --;

				if (iNumberOfElementToCopy)
				{
					memmove (p_stCollisionCase + 1 , p_stCollisionCase , iNumberOfElementToCopy * sizeof (COL_g_stCollisionCase [0]));
					FUN_0055A210(i);
				}
				break;
			}

		}
        p_stCollisionCase ++;
    }
	if (i == COL_g_lMaxNumberOfCollisions)  return;

    p_stCollisionCase -> xCollisionTime = _xT;
    MTH3D_M_vCopyVector (& p_stCollisionCase -> stTranslation     , _p_stTranslation);
    MTH3D_M_vCopyVector (& p_stCollisionCase -> stCollisionPoint  , _p_stHit);
    MTH3D_M_vCopyVector (& p_stCollisionCase -> stCollisionNormal , _p_stNormal);
    MTH3D_M_vCopyVector (& p_stCollisionCase -> stMovement        , _p_stMovement);
    MTH3D_M_vCopyVector (& p_stCollisionCase -> stEndPosition     , _p_stEndPosition);
    p_stCollisionCase -> hDynamicMaterial   = _hDynMat;
    p_stCollisionCase -> hStaticMaterial    = _hStatMat;
    p_stCollisionCase -> xDynamicGeomEntity = _xDynamicGeomEntity;
    p_stCollisionCase -> xStaticGeomEntity  = _xStaticGeomEntity;
    p_stCollisionCase -> xSphereRadius      = _xSphereRadius;
    p_stCollisionCase -> p_vParameter1      = _p_vParameter1;
    p_stCollisionCase -> sParameter2        = _sParameter2;

	if (COL_g_lNbElementsInTable == COL_g_lMaxNumberOfCollisions)
		return;
	else
		COL_g_lNbElementsInTable++;

    if (_xStaticGeomEntity == COL_C_xHighEdgeEntity ||
        _xStaticGeomEntity == COL_C_xLowEdgeEntity)
        FUN_0055A240(p_stCollisionCase - COL_g_stCollisionCaseReal);
}
