#ifndef SND_SNDCBOOLREFPARAM_HPP
#define SND_SNDCBOOLREFPARAM_HPP

#include "SND/sndvar.hpp"

using namespace usnd;

class CBoolRefParam
{
public:
    CBoolRefParam(void);
    CBoolRefParam(int *p_iValue);
    bool f_bGetValue(void);
    void f_vSetValue(bool bValue);
    int uiRefType;
    union
    {
        int             *p_iValue;
        TTypedVar<bool> *poVar;
    } m_uValue;
    int m_uiValue;
};

#endif
