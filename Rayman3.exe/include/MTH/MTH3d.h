#ifndef __MTH_MTH3D_H__
#define __MTH_MTH3D_H__

#include "AI/AIGame/ConvFild.h"

struct MTH3D_tdstVector_ {
    float xX;
    float xY;
    float xZ;
};

struct MTH3D_tdstMatrix_ {
    struct MTH3D_tdstVector_ stCol_0;
    struct MTH3D_tdstVector_ stCol_1;
    struct MTH3D_tdstVector_ stCol_2;
};

#define MTH3D_M_vCopyVector(_d, _s) { *(int*)&(_d)->xX = *(int*)&(_s)->xX; *(int*)&(_d)->xY = *(int*)&(_s)->xY; *(int*)&(_d)->xZ = *(int*)&(_s)->xZ; }
#define MTH3D_M_vAddVector(p_stDst, p_stA, p_stB) { (p_stDst)->xX = (p_stA)->xX + (p_stB)->xX; (p_stDst)->xY = (p_stA)->xY + (p_stB)->xY; (p_stDst)->xZ = (p_stA)->xZ + (p_stB)->xZ; }
#define MTH3D_M_vMulScalarVector(p_stDst, xScalar, p_stSrc) { (p_stDst)->xX = (xScalar) * (p_stSrc)->xX; (p_stDst)->xY = (xScalar) * (p_stSrc)->xY; (p_stDst)->xZ = (xScalar) * (p_stSrc)->xZ; }
#define MTH3D_M_vSetVectorElements(_d, _x, _y, _z) { (_d)->xX = (_x); (_d)->xY = (_y); (_d)->xZ = (_z); }

__inline void MTH3D_M_vSubVector(struct MTH3D_tdstVector_* VectDest, struct MTH3D_tdstVector_* VectA, struct MTH3D_tdstVector_* VectB)
{
    VectDest->xX = VectA->xX - VectB->xX; VectDest->xY = VectA->xY - VectB->xY; VectDest->xZ = VectA->xZ - VectB->xZ;
}

#endif
