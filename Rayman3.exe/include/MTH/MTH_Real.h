#ifndef __MTH_MTH_REAL_H__
#define __MTH_MTH_REAL_H__

__inline int MTH_M_xRealToLong(float _xValue);

__inline int MTH_M_xRealToLong(float _xValue)
{
    int _lResult;
    _lResult = (long)(_xValue);
    return _lResult;
}

typedef float MTH_tdxReal;

#define MTH_C_ZERO              (float)  0.0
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

#include <math.h>
#define MTH_M_xATan(X) (float)atan(X)
#define MTH_M_xACos(X) (float)acos((double)(X))

#endif
