#include "SND/sndclink.hpp"

char CBoolRefParam::f_bGetValue(void)
{
    switch (uiRefType)
    {
    case 1:
        return *m_uValue.p_iValue ? 1 : 0;
    case 2:
        return m_uValue.poVar->f_oGetValue();
    }
    return 0;
}
