#include <stddef.h>
#include <string.h>
#include "MTH.h"
#include "AI.h"
#include "MAT.h"
#include "GAM.h"
#include "HDL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"

#include "MEC.h"

struct DNM_stAdvancedDynamics
{
	struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
	struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
};
struct DNM_stBaseDynamics
{
	struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
};
struct DNM_stComplexDynamics
{
	struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
	struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
	struct DNM_stDynamicsComplexBlock m_tdstDynamicsComplexBlock;
};

struct DNM_stMecBaseIdCard {
    int m_eIdentity;
    unsigned int ulFlags;
    float m_xGravity;
    float m_xSlide;
    float m_xRebound;
    float m_xSlopeLimit;
    float m_xInertiaX;
    float m_xInertiaY;
    float m_xInertiaZ;
    float m_xTiltIntensity;
    float m_xTiltInertia;
    float m_xTiltOrigin;
    struct MTH3D_tdstVector_ m_stMaxSpeed;
};

#define DNM_M_vCopyFlag(_pulFlags, _ulSrcFlags, _ulSrcMask, _ulDstMask) \
    { \
        unsigned int _ulValue; \
        if ((_ulSrcFlags & _ulSrcMask) ? 1 : 0) { _ulValue = (*(_pulFlags)) | (_ulDstMask); *(_pulFlags) = _ulValue; } \
        else { _ulValue = (*(_pulFlags)) & ~(_ulDstMask); *(_pulFlags) = _ulValue; } \
        *(_pulFlags) = _ulValue; \
    }

#define MTH3D_M_vDotProduct(_result, _ax, _ay, _az, _bx, _by, _bz) \
    _result = _ax * _bx + _ay * _by + _az * _bz;

void __cdecl DNM_fn_vDynamicsInitDefault(struct DNM_stDynamics *_p_stDynamic)
{
    struct DNM_stReport *p_stReport = NULL;
    unsigned long   ulEndFlags = 0;

    memset(&g_stReport, 0, sizeof(struct DNM_stMecReport));

    _p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = 0;
    _p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags &= (DNM_C_CollisionReport|DNM_C_Always|0xF);
    ulEndFlags = _p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags;

    if (DNM_M_bDynamicsIsCollisionReport(_p_stDynamic))
    {
        p_stReport = DNM_M_p_stDynamicsGetReport(_p_stDynamic);
        DNM_p_stReportDefaultInit(p_stReport);
    }

    if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic)) memset ( _p_stDynamic, 0, sizeof(struct DNM_stComplexDynamics) );
    else if (DNM_M_bDynamicsIsAdvancedSize(_p_stDynamic)) memset ( _p_stDynamic, 0, sizeof(struct DNM_stAdvancedDynamics) );
    else memset ( _p_stDynamic, 0, sizeof(struct DNM_stBaseDynamics) );

    _p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags = ulEndFlags;
    if (p_stReport)
        DNM_M_p_stDynamicsGetReport(_p_stDynamic) = p_stReport;

    DNM_M_vDynamicsSetInit(_p_stDynamic, TRUE);

    DNM_M_vDynamicsSetNbFrame(_p_stDynamic, 1);

    if (DNM_M_bDynamicsIsAdvancedSize(_p_stDynamic))
    {
        DNM_M_vDynamicsSetStreamFactor(_p_stDynamic, MTH_C_ONE);
    }

    if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic))
    {

        DNM_M_vDynamicsSetPlatformSO(_p_stDynamic, (void *)0);
    }

    memset(&g_stReport, 0, sizeof(struct DNM_stMecReport));
}

void DNM_fn_vInitBaseMechanic(struct DNM_stDynamics* p_stDynamic)
{
    DNM_fn_vDynamicsInitDefault(p_stDynamic);
}

void DNM_fn_vChangeIdCard(struct DNM_stDynamics* _p_stDynamics, DNM_tdxHandleToMecIdentityCard _hNewIdCard)
{
    struct DNM_stMecBaseIdCard* pIdCard = (struct DNM_stMecBaseIdCard*)_hNewIdCard;
    if (pIdCard->m_eIdentity == 1)
        DNM_fn_vInitDynamic(_p_stDynamics, _hNewIdCard);
    _p_stDynamics->m_tdstDynamicsBaseBlock.m_pCurrentIdCard = (int)_hNewIdCard;
}

void DNM_fn_vDynamicsCopyClone(struct DNM_stDynamics* _p_stDst, struct DNM_stDynamics* _p_stSrc)
{
    struct DNM_stReport* p_stReport = NULL;
    if ((_p_stDst->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4000) ? 1 : 0)
    {

        p_stReport = _p_stDst->m_tdstDynamicsBaseBlock.m_pstReport;
    }
    if ((_p_stSrc->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4) ? 1 : 0) { memcpy(_p_stDst, _p_stSrc, sizeof(struct DNM_stDynamics)); }
    else if ((_p_stSrc->m_tdstDynamicsBaseBlock.ulEndFlags & 0x2) ? 1 : 0) { memcpy(_p_stDst, _p_stSrc, sizeof(struct DNM_stDynamics) - sizeof(struct DNM_stDynamicsComplexBlock)); }
    else { memcpy(_p_stDst, _p_stSrc, sizeof(struct DNM_stDynamicsBaseBlock)); }
    if (p_stReport)
    {
        _p_stDst->m_tdstDynamicsBaseBlock.m_pstReport = p_stReport;
        if ((_p_stSrc->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4000) ? 1 : 0)
            memcpy(p_stReport, _p_stSrc->m_tdstDynamicsBaseBlock.m_pstReport, sizeof(struct DNM_stReport));
    }
}
