#ifndef __MTH_MTH_DBLE_H__
#define __MTH_MTH_DBLE_H__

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
