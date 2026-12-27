#ifndef __MTH_MTH3D_H__
#define __MTH_MTH3D_H__

#include "Erm/CpaError.h"
#include "MTH/MTH_Real.h"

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

#define MTH3D_M_vSetVectorElements(_d, _x, _y, _z) { (_d)->xX = (_x); (_d)->xY = (_y); (_d)->xZ = (_z); }

#include "MTH/MTH_Real.h"

#define MTH3D_M_vCopyVector( VectDest, VectA) \
    { ((unsigned long *) (VectDest))[0] = ((unsigned long *) (VectA))[0]; \
      ((unsigned long *) (VectDest))[1] = ((unsigned long *) (VectA))[1]; \
      ((unsigned long *) (VectDest))[2] = ((unsigned long *) (VectA))[2]; \
    }

#define MTH3D_M_vNullVector( VectDest)    { (VectDest)->xZ=(VectDest)->xY=(VectDest)->xX=MTH_C_ZERO; }

__inline void MTH3D_M_vAddVectorASM(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    __asm
    {
        mov eax,VectA
        mov ebx,VectB
        mov ecx,VectDest
        fld  dword ptr [eax]
        fadd dword ptr [ebx]
        fld  dword ptr [eax+4]
        fadd dword ptr [ebx+4]
        fld  dword ptr [eax+8]
        fadd dword ptr [ebx+8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}

__inline void MTH3D_M_vSubVectorASM(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    __asm
    {
        mov eax,VectA
        mov ebx,VectB
        mov ecx,VectDest
        fld  dword ptr [eax]
        fsub dword ptr [ebx]
        fld  dword ptr [eax+4]
        fsub dword ptr [ebx+4]
        fld  dword ptr [eax+8]
        fsub dword ptr [ebx+8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}

#define MTH3D_M_vAddVector( VectDest, VectA, VectB)    MTH3D_M_vAddVectorASM( VectDest, VectA, VectB)
#define MTH3D_M_vSubVector( VectDest, VectA, VectB)    MTH3D_M_vSubVectorASM( VectDest, VectA, VectB)

__inline void MTH3D_M_vCrossProductVectorWithoutBufferASM(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    __asm
    {
        mov eax,VectA
        mov ebx,VectB
        mov edx,VectDest
        fld  dword ptr [eax+4]
        fmul dword ptr [ebx+8]
        fld  dword ptr [eax+8]
        fmul dword ptr [ebx]
        fld  dword ptr [eax]
        fmul dword ptr [ebx+4]
        fld  dword ptr [eax+8]
        fmul dword ptr [ebx+4]
        fld  dword ptr [eax]
        fmul dword ptr [ebx+8]
        fld  dword ptr [eax+4]
        fmul dword ptr [ebx]
        fxch st(2)
        fsubp st(5),st
        fsubp st(3),st
        fsubp st(1),st
        fxch st(2)
        fstp  dword ptr [edx]
        fstp  dword ptr [edx+4]
        fstp  dword ptr [edx+8]
    }
}

#define MTH3D_M_vCrossProductVectorWithoutBuffer( VectDest, VectA, VectB)    MTH3D_M_vCrossProductVectorWithoutBufferASM( VectDest, VectA, VectB)
#define MTH3D_M_vCrossProductVector( VectDest, VectA, VectB)    MTH3D_M_vCrossProductVectorWithoutBufferASM( VectDest, VectA, VectB)

__inline void MTH3D_M_vLinearInterpolVectorASM(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB, MTH_tdxReal t)
{
    __asm
    {
        mov ebx,VectB
        mov eax,VectA
        mov ecx,VectDest
        fld  dword ptr [ebx]
        fsub dword ptr [eax]
        fld  dword ptr [ebx+4]
        fsub dword ptr [eax+4]
        fld  dword ptr [ebx+8]
        fsub dword ptr [eax+8]
        fxch st(2)
        fmul dword ptr [t]
        fld  dword ptr [eax+4]
        fxch st(2)
        fmul dword ptr [t]
        fld  dword ptr [eax]
        fxch st(4)
        fmul dword ptr [t]
        fxch st(2)
        faddp st(4),st
        faddp st(2),st
        fld  dword ptr [eax+8]
        faddp st(1),st
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}

#define MTH3D_M_vLinearInterpolVector( VectDest, VectA, VectB, t)    MTH3D_M_vLinearInterpolVectorASM( VectDest, VectA, VectB, t)

#define MTH3D_M_vMulScalarVector( VectDest, a, VectA) \
                { register MTH_tdxReal xTempMTH3D_M_vMulScalarVectorC=(a); \
                (VectDest)->xX = MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xX); \
                (VectDest)->xY = MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xY); \
                (VectDest)->xZ = MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xZ); }

#define MTH3D_M_xDotProductVector( VectA, VectB) \
        MTH_M_xAdd( \
                MTH_M_xAdd( \
                MTH_M_xMul((VectA)->xX, (VectB)->xX), \
                MTH_M_xMul((VectA)->xY, (VectB)->xY) \
                ), \
                MTH_M_xMul((VectA)->xZ, (VectB)->xZ) )

#define MTH3D_M_xGetXofVector( VectA )          (VectA)->xX
#define MTH3D_M_xGetYofVector( VectA )          (VectA)->xY
#define MTH3D_M_xGetZofVector( VectA )          (VectA)->xZ
#define MTH3D_M_vSetXofVector( VectDest, Vx)    { (VectDest)->xX = (Vx); }
#define MTH3D_M_vSetYofVector( VectDest, Vy)    { (VectDest)->xY = (Vy); }
#define MTH3D_M_vSetZofVector( VectDest, Vz)    { (VectDest)->xZ = (Vz); }

__inline void MTH3D_M_vScaleVectorASM(struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
    __asm
    {
        mov eax,VectA
        mov ebx,VectB
        mov ecx,VectDest
        fld  dword ptr [eax]
        fmul dword ptr [ebx]
        fld  dword ptr [eax+4]
        fmul dword ptr [ebx+4]
        fld  dword ptr [eax+8]
        fmul dword ptr [ebx+8]
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}
#define MTH3D_M_vScaleVector( VectDest, VectA, VectB)    MTH3D_M_vScaleVectorASM( VectDest, VectA, VectB)

__inline void MTH3D_M_vMulMatrixVectorWithoutBufferASM( struct MTH3D_tdstVector_ *VectDest, struct MTH3D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    __asm
    {
        mov ebx,VectA
        mov eax,MatA
        mov ecx,VectDest

        fld  dword ptr [ebx]
        fmul dword ptr [eax]
        fld     dword ptr [ebx]
        fmul dword ptr [eax+4]
        fld     dword ptr [ebx]
        fmul dword ptr [eax+8]

        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+12]
        fld     dword ptr [ebx+4]
        fmul dword ptr [eax+16]
        fld     dword ptr [ebx+4]
        fmul dword ptr [eax+20]

        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st

        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+24]
        fld     dword ptr [ebx+8]
        fmul dword ptr [eax+28]
        fld     dword ptr [ebx+8]
        fmul dword ptr [eax+32]

        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st

        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}
#define MTH3D_M_vMulMatrixVectorWithoutBuffer( VectDest, MatA, VectA)    MTH3D_M_vMulMatrixVectorWithoutBufferASM( VectDest, MatA, VectA)
#define MTH3D_M_vMulMatrixVector( VectDest, MatA, VectA)    MTH3D_M_vMulMatrixVectorWithoutBufferASM( VectDest, MatA, VectA)

#define MTH3D_M_xQuickInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrtLow( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_vQuickNormalizeVector(VectDest, VectA)                                  \
         { \
            register MTH_tdxReal inv_norm= MTH3D_M_xQuickInvNormVector( VectA);         \
            MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                     \
         }

#define MTH3D_M_vCopyMatrix( MatDest, MatA)                             \
     {  MTH3D_M_vCopyVector(&((MatDest)->stCol_0),&((MatA)->stCol_0) ); \
        MTH3D_M_vCopyVector(&((MatDest)->stCol_1),&((MatA)->stCol_1) ); \
        MTH3D_M_vCopyVector(&((MatDest)->stCol_2),&((MatA)->stCol_2) ); \
     }

__inline void MTH3D_M_vMulMatrixMatrixWithoutBufferASM(struct MTH3D_tdstMatrix_ *MatDest,struct MTH3D_tdstMatrix_ *MatA,struct MTH3D_tdstMatrix_ *MatB)
{
    __asm
    {
        mov ebx,MatB
        mov eax,MatA
        mov ecx,MatDest
        fld  dword ptr [ebx]
        fmul dword ptr [eax]
        fld  dword ptr [ebx]
        fmul dword ptr [eax+4]
        fld  dword ptr [ebx]
        fmul dword ptr [eax+8]
        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+12]
        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+16]
        fld  dword ptr [ebx+4]
        fmul dword ptr [eax+20]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+24]
        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+28]
        fld  dword ptr [ebx+8]
        fmul dword ptr [eax+32]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fxch st(1)
        fld  dword ptr [ebx+12]
        fxch st(3)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
        fmul dword ptr [eax]
        fld  dword ptr [ebx+12]
        fmul dword ptr [eax+4]
        fld  dword ptr [ebx+12]
        fmul dword ptr [eax+8]
        fld  dword ptr [ebx+16]
        fmul dword ptr [eax+12]
        fld  dword ptr [ebx+16]
        fmul dword ptr [eax+16]
        fld  dword ptr [ebx+16]
        fmul dword ptr [eax+20]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fld  dword ptr [ebx+20]
        fmul dword ptr [eax+24]
        fld  dword ptr [ebx+20]
        fmul dword ptr [eax+28]
        fld  dword ptr [ebx+20]
        fmul dword ptr [eax+32]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fxch st(2)
        fld  dword ptr [ebx+24]
        fmul dword ptr [eax]
        fxch st(2)
        fstp dword ptr [ecx+16]
        fstp dword ptr [ecx+12]
        fld  dword ptr [ebx+24]
        fmul dword ptr [eax+4]
        fld  dword ptr [ebx+24]
        fmul dword ptr [eax+8]
        fld  dword ptr [ebx+28]
        fmul dword ptr [eax+12]
        fld  dword ptr [ebx+28]
        fmul dword ptr [eax+16]
        fld  dword ptr [ebx+28]
        fmul dword ptr [eax+20]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(1),st
        fxch st(3)
        fld  dword ptr [ebx+32]
        fmul dword ptr [eax+24]
        fld  dword ptr [ebx+32]
        fmul dword ptr [eax+28]
        fld  dword ptr [ebx+32]
        fmul dword ptr [eax+32]
        fxch st(2)
        faddp st(5),st
        faddp st(3),st
        faddp st(4),st
        fstp dword ptr [ecx+20]
        fstp dword ptr [ecx+28]
        fstp dword ptr [ecx+24]
        fstp dword ptr [ecx+32]
    }
}

#define MTH3D_M_vMulMatrixMatrixASM(Mat_Dest, Mat_A, Mat_B)             \
    {       if (Mat_Dest==Mat_A)                                        \
            {                                                           \
              struct MTH3D_tdstMatrix_ Mtemp;                                   \
                                                                        \
              MTH3D_M_vMulMatrixMatrixWithoutBuffer(                    \
                                        &Mtemp, Mat_A, Mat_B);          \
              MTH3D_M_vCopyMatrix( Mat_Dest, &Mtemp);                   \
            }                                                           \
            else                                                        \
            {                                                           \
             MTH3D_M_vMulMatrixMatrixWithoutBuffer(Mat_Dest,            \
                                              Mat_A,  Mat_B);           \
             }                                                          \
    }
#define MTH3D_M_vMulMatrixMatrixWithoutBuffer(MatDest, MatA, MatB)    MTH3D_M_vMulMatrixMatrixWithoutBufferASM(MatDest, MatA, MatB)
#define MTH3D_M_vMulMatrixMatrix(MatDest, MatA, MatB)    MTH3D_M_vMulMatrixMatrixASM(MatDest, MatA, MatB)

#define MTH3D_M_bEqualVector( VectA, VectB)                                     \
                (                                                               \
                (MTH_M_bEqual((VectA)->xX, (VectB)->xX)) &&                     \
				(MTH_M_bEqual((VectA)->xY, (VectB)->xY)) &&                     \
				(MTH_M_bEqual((VectA)->xZ, (VectB)->xZ))                        \
        )
#define MTH3D_M_bIsNullVector( VectA )          ( MTH_M_bEqualZero((VectA)->xX) && MTH_M_bEqualZero((VectA)->xY) && MTH_M_bEqualZero((VectA)->xZ) )
#define MTH3D_M_vAddScalarVector( VectDest, a, VectA)   \
  {                                                     \
    (VectDest)->xX = MTH_M_xAdd((VectA)->xX, (a));      \
    (VectDest)->xY = MTH_M_xAdd((VectA)->xY, (a));      \
    (VectDest)->xZ = MTH_M_xAdd((VectA)->xZ, (a));      \
  }
#define MTH3D_M_vDivScalarVector( VectDest, VectA ,a)		MTH3D_M_vDivScalarVectorASM( VectDest, VectA, a)
#define MTH3D_M_vFillVector( VectDest, a) { (VectDest)->xX=(a); (VectDest)->xY=(a); (VectDest)->xZ=(a); }
#define MTH3D_M_vGetVectorElements( Vx, Vy, Vz, VectA)                  \
        {   *Vx = (VectA)->xX;                                          \
            *Vy = (VectA)->xY;                                          \
            *Vz = (VectA)->xZ; }
#define MTH3D_M_vMulAddVector( VectDest, x,VectA, VectB )		MTH3D_M_vMulAddVectorASM( VectDest, x,VectA, VectB)
#define MTH3D_M_vNegVector( VectDest, VectA)		MTH3D_M_vNegVectorASM( VectDest, VectA)
#define MTH3D_M_vNormalizeVector(VectDest, VectA)                                  \
         { \
            register MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA);              \
            MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                     \
         }
#define MTH3D_M_vSetBaseIVector( VectDest )     { (VectDest)->xX = MTH_C_ONE; (VectDest)->xZ = (VectDest)->xY = MTH_C_ZERO; }
#define MTH3D_M_vSetBaseJVector( VectDest )     { (VectDest)->xX = MTH_C_ZERO; (VectDest)->xY = MTH_C_ONE; (VectDest)->xZ = MTH_C_ZERO; }
#define MTH3D_M_vSetBaseKVector( VectDest )     { (VectDest)->xY = (VectDest)->xX = MTH_C_ZERO; (VectDest)->xZ = MTH_C_ONE; }
#define MTH3D_M_vSetVectorsInMatrix( MatDest, VectA, VectB, VectC)              \
  {          (MatDest)->stCol_0.xX=(VectA)->xX;                                 \
             (MatDest)->stCol_0.xY=(VectA)->xY;                                 \
             (MatDest)->stCol_0.xZ=(VectA)->xZ;                                 \
             (MatDest)->stCol_1.xX=(VectB)->xX;                                 \
             (MatDest)->stCol_1.xY=(VectB)->xY;                                 \
             (MatDest)->stCol_1.xZ=(VectB)->xZ;                                 \
             (MatDest)->stCol_2.xX=(VectC)->xX;                                 \
             (MatDest)->stCol_2.xY=(VectC)->xY;                                 \
             (MatDest)->stCol_2.xZ=(VectC)->xZ; }
#define MTH3D_M_vSubScalarVector( VectDest, a, VectA)   \
  {                                                     \
    (VectDest)->xX = MTH_M_xSub((VectA)->xX, (a));      \
    (VectDest)->xY = MTH_M_xSub((VectA)->xY, (a));      \
    (VectDest)->xZ = MTH_M_xSub((VectA)->xZ, (a));      \
  }
#define MTH3D_M_xDetXYVector( VectA, VectB )    MTH_M_xMulSubMul( (VectA)->xX, (VectB)->xY, (VectA)->xY, (VectB)->xX)
#define MTH3D_M_xDetYZVector( VectA, VectB )    MTH_M_xMulSubMul( (VectA)->xY, (VectB)->xZ, (VectA)->xZ, (VectB)->xY)
#define MTH3D_M_xDetZXVector( VectA, VectB )    MTH_M_xMulSubMul( (VectA)->xZ, (VectB)->xX, (VectA)->xX, (VectB)->xZ)
#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xNorm1Vector( VectA )     MTH_M_xAdd3( MTH_M_xAbs((VectA)->xX) , MTH_M_xAbs((VectA)->xY) , MTH_M_xAbs((VectA)->xZ) )
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xQuickNormVector( VectA )                                            \
                        MTH_M_xSqrtLow( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
                        MTH_M_xSqr((VectA)->xY)                                 \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )
#define MTH3D_M_xVectorGap(VectA, VectB)                                                \
                        (MTH_M_xSqrt( MTH3D_M_xVectorGapSqr(VectA, VectB) ))
#define MTH3D_M_xVectorGapSqr(VectA, VectB)                                     \
                        (MTH_M_xSqrAddSqrAddSqr(                                \
             MTH_M_xSub( (VectA)->xX, (VectB)->xX),                             \
             MTH_M_xSub( (VectA)->xY, (VectB)->xY),                             \
             MTH_M_xSub( (VectA)->xZ, (VectB)->xZ) ) )

__inline void MTH3D_M_vMulAddVectorASM(struct MTH3D_tdstVector_ *VectDest,MTH_tdxReal x,struct MTH3D_tdstVector_ *VectA,struct MTH3D_tdstVector_ *VectB)
{
	__asm
	{
		mov eax,VectA
		mov ebx,VectB
		mov ecx,VectDest

		fld  dword ptr [eax]
		fmul dword ptr [x]
		fld  dword ptr [eax+4]
		fmul dword ptr [x]
		fxch st(1)
		fld  dword ptr [eax+8]
		fmul dword ptr [x]
		fxch st(1)
		fadd dword ptr [ebx]
		fxch st(2)
		fadd dword ptr [ebx+4]
		fxch st(1)
		fadd dword ptr [ebx+8]
		fxch st(2)
		fstp dword ptr [ecx]
		fstp dword ptr [ecx+4]
		fstp dword ptr [ecx+8]
	}
}

#endif
