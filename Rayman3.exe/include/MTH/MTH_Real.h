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

static __inline unsigned char __fastcall MTH_M_bDifferentZeroAsm( float A)
{
    __asm
    {
        mov ecx,A
        mov al,1
        and ecx,0x7FFFFFFF
        cmp ecx,1
        sbb al,0
    }
}

static __inline unsigned char __fastcall MTH_M_bGreaterZeroAsm( float A)
{
    __asm
    {
        mov ecx,A
        mov al,0
        sub ecx,1
        cmp ecx,0x7fffffff
        adc al,0
    }
}

static __inline unsigned char __fastcall MTH_M_bLessEqualZeroAsm( float A)
{
    __asm
    {
        mov ecx,A
        mov al,1
        sub ecx,1
        cmp ecx,0x7fffffff
        sbb al,0
    }
}

static __inline unsigned char __fastcall MTH_M_bLessZeroAsm( float A)
{
    __asm
    {
        mov al,1
        cmp A,0x80000001
        sbb al,0
    }
}

static __inline unsigned char __fastcall MTH_M_bGreaterEqualZeroAsm( float A)
{
    __asm
    {
        mov al,0
        cmp A,0x80000001
        adc al,0
    }
}

#pragma warning( default : 4035 )

#define MTH_M_bEqualZero(a) (MTH_M_bEqualZeroAsm(a))
#define MTH_M_bDifferentZero(a) (MTH_M_bDifferentZeroAsm(a))
#define MTH_M_bGreaterZero(a) (MTH_M_bGreaterZeroAsm(a))
#define MTH_M_bLessEqualZero(a) (MTH_M_bLessEqualZeroAsm(a))
#define MTH_M_bLessZero(a) (MTH_M_bLessZeroAsm(a))
#define MTH_M_bGreaterEqualZero(a) (MTH_M_bGreaterEqualZeroAsm(a))

__inline MTH_tdxReal MTH_M_xSign( MTH_tdxReal x)
{
    register long*  px=(long*)&x;
    long            xSign;
    if (((*px)&0x7FFFFFFF)==0) return MTH_C_ZERO;
    else
        {
            xSign=*px;
            xSign&=0x80000000;
            xSign|=0x3f800000;
            return  MTH_M_xInterpretLongAsFloat(xSign) ;
        }
}

__inline MTH_tdxReal MTH_M_xAbs( MTH_tdxReal x)
{
    register long*  px=(long*)&x;
    long            xAbs;
    xAbs=(*px)&0x7FFFFFFF;
    return MTH_M_xInterpretLongAsFloat(xAbs);
}

__inline MTH_tdxReal MTH_M_xNegAbs( MTH_tdxReal x)
{
    register long*  px=(long*)&x;
    long            xNegAbs;
    xNegAbs=(*px)|0x80000000;
    return MTH_M_xInterpretLongAsFloat(xNegAbs);
}

#include <math.h>
#define MTH_M_xATan(X) (float)atan(X)
#define MTH_M_xACos( X )                       \
                (float) acos((double) (X) )

__inline MTH_tdxReal MTH_M_xSqrOpt( MTH_tdxReal xA )
{
    return (xA*xA);
}

#define MTH_M_xConstFloatToReal(_x) ((MTH_tdxReal)(_x))
#define MTH_M_xDoubleToFloat( X )           (float) (X)
#define MTH_M_xDoubleToReal             MTH_M_xDoubleToFloat
#define MTH_M_xFloatToDouble( X )           (double) (X)
#define MTH_M_xFloatToFixed16_16( X )       (long)( (X) * 65536.0F )
#define MTH_M_xFloatToFloat( X )            (X)
#define MTH_M_xFloatToLong( X )             (long) ( X )
#define MTH_M_xFloatToReal              MTH_M_xFloatToFloat
#define MTH_M_xLongToFloat( X )             (float) (X)
#define MTH_M_xLongToReal               MTH_M_xLongToFloat
#define MTH_M_xRealToDouble             MTH_M_xFloatToDouble
#define MTH_M_xRealToFixed16_16         MTH_M_xFloatToFixed16_16
#define MTH_M_xRealToLong               MTH_M_xFloatToLong

#endif
