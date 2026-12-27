#ifndef __MTH_MTH_DBLE_H__
#define __MTH_MTH_DBLE_H__

#define MTH_C_180ByPi           (float)  5.729577951308233E1
#define MTH_C_2                 (float)  2.0
#define MTH_C_3                 (float)  3.0
#define MTH_C_4                 (float)  4.0
#define MTH_C_5                 (float)  5.0
#define MTH_C_EpsilonPlus       (float)  1.0E-4
#define MTH_C_InfinitMinus      (float) -3.402822E38
#define MTH_C_InfinitPlus       (float)  3.402822E38
#define MTH_C_Inv2              (float)  0.5
#define MTH_C_InvSqrt3          (float)  5.773502691896259E-1
#define MTH_C_Minus2            (float) -2.0
#define MTH_C_MinusInv2         (float) -0.5
#define MTH_C_PiBy180           (float)  1.745329251994329E-2
#define MTH_C_PiBy4             (float)  7.853981633974482E-1
#define MTH_M_bDifferentWithEpsilon( A, B, EPS )        \
                (MTH_M_bGreater( MTH_M_xAbs((A)-(B)), (EPS) ))
#define MTH_M_bEqualWithEpsilon( A, B, EPS)                     \
                (MTH_M_bLess( MTH_M_xAbs((A)-(B)), (EPS) ))
#define MTH_M_bGreaterZero(x) (MTH_M_bGreaterZeroAsm(x))
#define MTH_M_bInRange( x, a, b)        \
                ( MTH_M_bGreater((x),(a)) && MTH_M_bLess((x),(b)) )
#define MTH_M_bInRangeEqual( x, a, b)   \
                ( MTH_M_bGreaterEqual((x),(a)) && MTH_M_bLessEqual((x),(b)) )
#define MTH_M_bInUnitEqual( x ) \
                ( MTH_M_bGreaterEqual((x),MTH_C_ZERO) && MTH_M_bLessEqual((x),MTH_C_ONE))
#define MTH_M_bIsNull MTH_M_bEqualZero
#define MTH_M_bIsNullWithEpsilon(A, EPS)                        \
                (MTH_M_bLess( MTH_M_xAbs(A), (EPS) ))
#define MTH_M_bLessZero(x) (MTH_M_bLessZeroAsm(x))
#define MTH_M_xCos( X )                                \
                (float) cos((double) (X) )
#define MTH_M_xDegToRad( X )            \
                (float) ( ( X ) *( MTH_C_PiBy180 ) )
#define MTH_M_xDiv MTH_M_xDivOpt
#define MTH_M_xInv MTH_M_xInvOpt
#define MTH_M_xInvSqrt MTH_M_xInvSqrtOpt
#define MTH_M_xMax( A, B)                       \
                (( (A)>(B) ) ? (A) : (B))
#define MTH_M_xMin( A, B)                       \
                (( (A)<(B) ) ? (A) : (B))
#define MTH_M_xMul3(a, b, c)    \
                ((a)*(b)*(c))
#define MTH_M_xMul4(a, b, c, d)    \
                ((a)*(b)*(c)*(d))
#define MTH_M_xMulAddMulAddMul(a, b, c, d, e, f)        \
                ((a)*(b) + (c)*(d) + (e)*(f))
#define MTH_M_xMulSubMul(a, b, c, d)    \
        ((a)*(b) - (c)*(d))
#define MTH_M_xRadToDeg( X )            \
                (float) ( ( X ) *( MTH_C_180ByPi ) )
#define MTH_M_xSin( X )                                \
                (float) sin((double) (X) )
#define MTH_M_xSqr(a) (MTH_M_xSqrOpt(a))
#define MTH_M_xSqrAddSqr(a, b)                  \
                ((a)*(a) + (b)*(b))
#define MTH_M_xSqrAddSqrAddSqr(a, b, c)                         \
                (MTH_M_xSqr(a) + MTH_M_xSqr(b) + MTH_M_xSqr(c))
#define MTH_M_xSqrt MTH_M_xSqrtOpt
#define MTH_M_xTan( X )                                \
                (float) tan((double) (X) )
#define MTH_M_xTrinomeDelta( a, b, c)                                   \
     ( MTH_M_xSub ( MTH_M_xSqr ( (b) ),                                 \
                    MTH_M_xMul ( MTH_C_4, MTH_M_xMul ( (a), (c) ) ) )   \
     )

#endif
