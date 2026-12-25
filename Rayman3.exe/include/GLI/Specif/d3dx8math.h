#ifndef __D3DX8MATH_H__
#define __D3DX8MATH_H__

typedef struct _D3DVECTOR
{
    float x;
    float y;
    float z;
} D3DVECTOR;

typedef struct D3DXVECTOR3 : public D3DVECTOR
{
public:
    D3DXVECTOR3() {}

    operator FLOAT* () { return (FLOAT *) &x; }
    operator CONST FLOAT* () const { return (CONST FLOAT *) &x; }
} D3DXVECTOR3, *LPD3DXVECTOR3;

typedef struct D3DXVECTOR4
{
public:
    D3DXVECTOR4() {}

    FLOAT x, y, z, w;
} D3DXVECTOR4, *LPD3DXVECTOR4;

__inline D3DXVECTOR3* D3DXVec3Subtract
    ( D3DXVECTOR3 *pOut, CONST D3DXVECTOR3 *pV1, CONST D3DXVECTOR3 *pV2 )
{
    pOut->x = pV1->x - pV2->x;
    pOut->y = pV1->y - pV2->y;
    pOut->z = pV1->z - pV2->z;
    return pOut;
}

#endif
