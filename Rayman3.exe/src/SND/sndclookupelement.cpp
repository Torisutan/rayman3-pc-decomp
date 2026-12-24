#include "SND/sndresdata.hpp"

using namespace usnd;

CLookupElement usnd::CLookupElement::ms_NULL;

void usnd::CLookupElement::f_vReset(void)
{
    m_oId = DAT_005d07fc;
    m_poObj = NULL;
    m_iNbReferences = -1;
}
