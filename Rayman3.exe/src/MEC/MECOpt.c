#include <string.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"

__inline unsigned char MEC_fn_bMaterialIsSolid(struct GMT_tdstGameMaterial_* hMaterial)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & 0x1F88) != 0.0f);
}

__inline float MTH_M_xAbs(float _xA)
{
    float _xResult;
    _xResult = (float)fabs((double)(_xA));
    return _xResult;
}

__inline unsigned char MEC_fn_bObstacleNotDeleted(struct DNM_stMecObstacle* p_stObstacle) { return p_stObstacle->m_xCollidedEntity != 99; }

static __inline void MEC_vCopyVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _s) { MTH3D_M_vCopyVector((_d), (_s)); }

static __inline void MEC_vSubVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, struct MTH3D_tdstVector_* _b) { MTH3D_M_vSubVector(_d, _a, _b); }

static __inline void MEC_vAddVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, struct MTH3D_tdstVector_* _b) { MTH3D_M_vAddVector(_d, _a, _b); }

static __inline void MEC_vDivScalarVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, float _s) { (_d)->xX = (_a)->xX / _s; (_d)->xY = (_a)->xY / _s; (_d)->xZ = (_a)->xZ / _s; }

static __inline float MEC_M_xLimitSpeed(float _xMove, float _xMax)
{
    float xScratch;
    union { float f; unsigned int i; } uSign;
    unsigned int ulBits;
    float xSign;

    xScratch = _xMove;
    ulBits = *(unsigned int*)&xScratch;
    if ((ulBits & 0x7FFFFFFF) == 0)
    {
        xSign = 0.0f;
        return _xMax * xSign;
    }
    uSign.i = ulBits;
    uSign.i &= 0x80000000;
    uSign.i |= 0x3F800000;
    xSign = uSign.f;
    return _xMax * xSign;
}

#define MTH3D_AddVector(a, b, c) { \
    (a)->xX = (b)->xX + (c)->xX; \
    (a)->xY = (b)->xY + (c)->xY; \
    (a)->xZ = (b)->xZ + (c)->xZ; \
}

static __inline float MEC_M_xDotProduct(float _xAX, float _xAY, float _xAZ, float _xBX, float _xBY, float _xBZ)
{
    _xBX = _xAX * _xBX + _xAY * _xBY + _xAZ * _xBZ;
    return _xBX;
}

static __inline float MEC_M_xSqr3(float _xX, float _xY, float _xZ)
{
    _xY = _xX * _xX + _xY * _xY + _xZ * _xZ;
    return _xY;
}

__inline void MEC_vSetTranslationVector(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stTrans)
{
    if (_hMatrix->eType == MAT_eTransform_Identity) _hMatrix->eType = MAT_eTransform_Translation;
    MTH3D_M_vCopyVector(((struct MTH3D_tdstVector_*)&_hMatrix->stTransformMatrix.stCol_3), _p_stTrans);
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

__inline float MEC_M_xSqrt(float _xA)
{
    float _xResult;
    _xResult = (float)sqrt((double)(_xA));
    return _xResult;
}

void __cdecl MEC_fn_vAddStream (
	struct DNM_stDynamics *p_stDynamic,
	MTH_tdxReal xDT,
	ACP_tdxBool bSlide
)
{
	struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stCurrentPosition;
	struct MTH3D_tdstVector_ stTranslation;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

	MEC_fn_vComputeStream ( &stTranslation, p_stDynamic, xDT, bSlide);

	p_stCurrentPosition = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vAddVector ( p_stCurrentPosition, p_stCurrentPosition, &stTranslation );
	(void)hPreviousMatrix;
}

void MEC_fn_vImposeRotation(struct DNM_stDynamics* p_stDynamic)
{
    MAT_fn_vSetRotationMatrix(&p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix,
                              &p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix);
}

void __cdecl MEC_fn_vAdditionnalTranslation ( struct DNM_stDynamics *p_stDynamic )
{
	struct MAT_tdstTransformation_* hCurrentMatrix;
	struct MTH3D_tdstVector_ *p_stTranslation;
	struct MTH3D_tdstVector_* p_stAdditionnalTranslation;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	p_stAdditionnalTranslation = DNM_M_pDynamicsGetAddTranslation (p_stDynamic);

	p_stTranslation = POS_fn_p_stGetTranslationVector ( hCurrentMatrix );
	MTH3D_M_vAddVector ( p_stTranslation, p_stTranslation, p_stAdditionnalTranslation);
}
