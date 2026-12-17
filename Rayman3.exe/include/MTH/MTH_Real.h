#ifndef __MTH_MTH_REAL_H__
#define __MTH_MTH_REAL_H__

__inline int MTH_M_xRealToLong(float _xValue);

__inline int MTH_M_xRealToLong(float _xValue)
{
    int _lResult;
    _lResult = (long)(_xValue);
    return _lResult;
}

#endif
