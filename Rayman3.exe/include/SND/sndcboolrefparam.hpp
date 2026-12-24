#ifndef SND_SNDCBOOLREFPARAM_HPP
#define SND_SNDCBOOLREFPARAM_HPP

#include "SND/sndvar.hpp"

using namespace usnd;

class CBoolRefParam
{
public:
    CBoolRefParam(void);
    CBoolRefParam(int *p_iValue);
    char f_bGetValue(void);
    void f_vSetValue(char bValue);
    int uiRefType;
    union
    {
        int             *p_iValue;
        TTypedVar<char> *poVar;
    } m_uValue;
    int m_uiValue;
};

#endif
