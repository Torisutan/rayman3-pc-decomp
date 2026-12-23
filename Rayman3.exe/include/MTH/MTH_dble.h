#ifndef __MTH_MTH_DBLE_H__
#define __MTH_MTH_DBLE_H__

#define MTH_C_180ByPi           (float)  5.729577951308233E1
#define MTH_C_2                 (float)  2.0
#define MTH_C_3                 (float)  3.0
#define MTH_C_4                 (float)  4.0
#define MTH_C_5                 (float)  5.0
#define MTH_C_Inv2              (float)  0.5
#define MTH_M_bGreaterZero(x) (MTH_M_bGreaterZeroAsm(x))
#define MTH_M_bLessZero(x) (MTH_M_bLessZeroAsm(x))
#define MTH_M_xCos( X )                                \
                (float) cos((double) (X) )
#define MTH_M_xDiv MTH_M_xDivOpt
#define MTH_M_xSin( X )                                \
                (float) sin((double) (X) )
#define MTH_M_xSqr(a) (MTH_M_xSqrOpt(a))
#define MTH_M_xSqrAddSqr(a, b)                  \
                ((a)*(a) + (b)*(b))

__inline float MTH_M_xMax(float _xA, float _xB)
{
    float _xResult;
    _xResult = (_xA > _xB) ? _xA : _xB;
    return _xResult;
}

__inline float MTH_M_xMin(float _xA, float _xB)
{
    float _xResult;
    _xResult = (_xA < _xB) ? _xA : _xB;
    return _xResult;
}

#endif
