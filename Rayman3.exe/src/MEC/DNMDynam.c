#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"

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

void DNM_fn_vInitBaseMechanic(struct DNM_stDynamics* p_stDynamic)
{
    DNM_fn_vDynamicsInitDefault(p_stDynamic);
}

void DNM_fn_vChangeIdCard(struct DNM_stDynamics* _p_stDynamics, void* _hNewIdCard)
{
    struct DNM_stMecBaseIdCard* pIdCard = (struct DNM_stMecBaseIdCard*)_hNewIdCard;
    if (pIdCard->m_eIdentity == 1)
        DNM_fn_vInitDynamic(_p_stDynamics, _hNewIdCard);
    _p_stDynamics->m_tdstDynamicsBaseBlock.m_pCurrentIdCard = (int)_hNewIdCard;
}
