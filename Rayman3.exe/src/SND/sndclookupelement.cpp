#include "SND/sndresdata.hpp"

using namespace usnd;

CLookupElement usnd::CLookupElement::ms_NULL(CUUID::ms_NULL, NULL, 0);

usnd::CLookupElement::CLookupElement(const CUUID &ro_Id, CIdObj *po_Obj, int iNbReferences) : m_iNbReferences(iNbReferences), m_oId(ro_Id), m_poObj(po_Obj)
{
}

void usnd::CLookupElement::f_vReset(void)
{
    m_oId = CUUID::ms_NULL;
    m_poObj = NULL;
    m_iNbReferences = -1;
}
