#ifndef __MTH_MTH_REAL_H__
#define __MTH_MTH_REAL_H__

__inline int MTH_M_xRealToLong(float _xValue);

typedef float MTH_tdxReal;

#define MTH_C_Pi                (float)  3.141592653589793
#define MTH_C_2Pi               (float)  6.283185307179586
#define MTH_C_PiBy2             (float)  1.570796326794896
#define MTH_C_ONE               (float)  1.0
#define MTH_C_ZERO              (float)  0.0
#define MTH_C_MinusONE          (float) -1.0
#define MTH_M_bGreater( A, B)           \
                ( (A)>(B) )
#define MTH_M_bLess( A, B)                      \
                ( (A)<(B) )
#define MTH_M_bGreaterEqual( A, B)      \
                ( (A)>=(B) )
#define MTH_M_bLessEqual( A, B)         \
                ( (A)<=(B) )
#define MTH_M_bEqual( A, B)                     \
                ( (A)==(B) )
#define MTH_M_bDifferent( A, B )        \
                ( (A)!=(B) )
#define MTH_M_xAdd( A, B) \
                ((A) + (B))
#define MTH_M_xSub( A, B) \
                ((A) - (B))
#define MTH_M_xMul( A, B) \
                ((A) * (B))

#define MTH_M_xInterpretLongAsFloat(a) (*((float*)&(a)))

__inline float MTH_M_xNegOpt(float xA)
{
    unsigned long xNeg;
    unsigned long* pA = (unsigned long*)&xA;

    xNeg = (*pA) + 0x80000000;

    return MTH_M_xInterpretLongAsFloat(xNeg);
}

#define MTH_M_xNeg(a) (MTH_M_xNegOpt(a))

#pragma warning( disable : 4035 )
static __inline unsigned char __fastcall MTH_M_bEqualZeroAsm( float A)
{
    __asm
    {
        mov ecx,A
        mov al,0
        and ecx,0x7FFFFFFF
        cmp ecx,1
        adc al,0
    }
}
#pragma warning( default : 4035 )

#define MTH_M_bEqualZero(a) (MTH_M_bEqualZeroAsm(a))

#include <math.h>
#define MTH_M_xATan(X) (float)atan(X)

__inline MTH_tdxReal MTH_M_xACosOpt( MTH_tdxReal xA )
{
    return (float) acos((double) (xA));
}
#define MTH_M_xACos(a) (MTH_M_xACosOpt(a))

#define MTH_M_xConstFloatToReal(_x) ((MTH_tdxReal)(_x))
#define MTH_M_xDoubleToFloat( X )           (float) (X)
#define MTH_M_xDoubleToReal             MTH_M_xDoubleToFloat
#define MTH_M_xFloatToFloat( X )            (X)
#define MTH_M_xFloatToReal              MTH_M_xFloatToFloat
#define MTH_M_xLongToFloat( X )             (float) (X)
#define MTH_M_xLongToReal               MTH_M_xLongToFloat

__inline int MTH_M_xRealToLong(float _xValue)
{
    int _lResult;
    _lResult = (long)(_xValue);
    return _lResult;
}

#endif
