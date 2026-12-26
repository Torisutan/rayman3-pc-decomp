#include "SND/sndresdata.hpp"

using namespace usnd;

usnd::CIdObjPtrMgr::CLookupTable::CLookupTable(unsigned int uiNbElements) : m_po_Elements(NULL), m_uiNbUsed(0)
{
    m_po_Elements = (CLookupElement *)usnd_malloc(uiNbElements * sizeof(CLookupElement));
    CLookupElement *po_Element = m_po_Elements;

    for (unsigned int ui = 0; ui < uiNbElements; ui++, po_Element++)
        po_Element->f_vReset();
    m_uiNbElements = uiNbElements;
}

usnd::CIdObjPtrMgr::CLookupTable::~CLookupTable()
{
    if (m_po_Elements)
        usnd_free(m_po_Elements);
}

CLookupElement *usnd::CIdObjPtrMgr::CLookupTable::FUN_00416770(void)
{
    if (!FUN_004167c0())
    {
        CLookupElement *po_Element = m_po_Elements;

        for (unsigned int ui = 0; ui < m_uiNbElements; ui++, po_Element++)
        {
            if (po_Element->m_iNbReferences == -1)
            {
                m_uiNbUsed++;
                po_Element->m_iNbReferences = 0;
                return po_Element;
            }
        }
    }
    return NULL;
}

bool usnd::CIdObjPtrMgr::CLookupTable::FUN_004167b0(void)
{
    return m_uiNbUsed == 0;
}

bool usnd::CIdObjPtrMgr::CLookupTable::FUN_004167c0(void)
{
    return m_uiNbUsed == m_uiNbElements;
}

void usnd::CIdObjPtrMgr::CLookupTable::FUN_004167e0(CLookupElement &ro_Element)
{
    m_uiNbUsed--;
    ro_Element.f_vReset();
}

usnd::CIdObjPtrMgr::CIdObjPtrMgr(void) : m_bUnknown18(true)
{
}

usnd::CIdObjPtrMgr::~CIdObjPtrMgr()
{
    for (tdoTables::iterator o_It = m_oTables.begin(); o_It != m_oTables.end(); o_It++)
        delete *o_It;
}

CIdObjPtrMgr &usnd::CIdObjPtrMgr::fs_roGetInst(void)
{
    static CIdObjPtrMgr o_Inst;

    return o_Inst;
}

void usnd::CIdObjPtrMgr::f_vAddIdObj(CIdObj &ro_Obj)
{
    if (m_bUnknown18)
        f_roFindOrCreateLUTElement(ro_Obj.m_oId).m_poObj = &ro_Obj;
}

void usnd::CIdObjPtrMgr::f_vRemoveIdObj(CIdObj &ro_Obj)
{
    if (m_bUnknown18)
    {
        tdoElements::iterator o_It;

        o_It = m_oElements.find(ro_Obj.m_oId);

        CLookupTable *po_Table = (*o_It).second.first;
        CLookupElement *po_Element = (*o_It).second.second;

        po_Element->m_poObj = NULL;
        if (po_Element->m_iNbReferences == 0)
        {
            po_Table->FUN_004167e0(*po_Element);
            if (po_Table->FUN_004167b0())
            {
                m_oTables.erase(po_Table);
                delete po_Table;
            }
            m_oElements.erase(o_It);
        }
    }
}

CIdObj *usnd::CIdObjPtrMgr::f_poGetIdObj(const CUUID &ro_Id)
{
    tdoElements::iterator o_It = m_oElements.find(ro_Id);

    if (o_It == m_oElements.end())
        return NULL;
    return (*o_It).second.second->m_poObj;
}

void usnd::CIdObjPtrMgr::f_vRemoveElement(CLookupElement &ro_Element)
{
    tdoElements::iterator o_It = m_oElements.find(ro_Element.m_oId);
    CLookupTable         *po_Table = (*o_It).second.first;

    po_Table->FUN_004167e0(*(*o_It).second.second);
    if (po_Table->FUN_004167b0())
    {
        m_oTables.erase(po_Table);
        delete po_Table;
    }
    m_oElements.erase(o_It);
}

CLookupElement &usnd::CIdObjPtrMgr::f_roFindOrCreateLUTElement(const CUUID &ro_Id)
{
    tdoElements::iterator o_It;
    CLookupElement       *po_Element;
    CLookupTable         *po_Table;

    if (ro_Id == CUUID::ms_NULL)
        return CLookupElement::ms_NULL;
    o_It = m_oElements.find(ro_Id);
    if (o_It != m_oElements.end())
        po_Element = (*o_It).second.second;
    else
    {
    po_Table = NULL;
    for (tdoTables::iterator o_ItTable = m_oTables.begin(); o_ItTable != m_oTables.end(); o_ItTable++)
    {
        if (!(*o_ItTable)->FUN_004167c0())
        {
            po_Table = *o_ItTable;
            break;
        }
    }
    if (!po_Table)
    {
        po_Table = new CLookupTable(64);
        m_oTables.insert(po_Table);
    }
    po_Element = po_Table->FUN_00416770();
    po_Element->f_vSetId(ro_Id);
    m_oElements.f_vAdd(ro_Id, po_Table, po_Element);
    }
    return *po_Element;
}

CLookupElement &usnd::CIdObjPtrMgr::f_roAddIdObjReference(const CUUID &ro_Id)
{
    CLookupElement &ro_Element = f_roFindOrCreateLUTElement(ro_Id);

    if (!(ro_Element.m_oId == CUUID::ms_NULL))
        ro_Element.m_iNbReferences++;
    return ro_Element;
}

unsigned int usnd::CIdObjPtrMgr::f_uiGetPendingReferences(CUUID *po_Ids, unsigned int uiNbMaxIds)
{
    unsigned int          uiNbIds = 0;
    tdoElements::iterator it;

    for (it = m_oElements.begin(); it != m_oElements.end(); it++)
    {
        CLookupElement *po_Element = (*it).second.second;

        if (po_Element->m_iNbReferences > 0 && !po_Element->m_poObj)
        {
            if (uiNbIds < uiNbMaxIds)
            {
                po_Ids[uiNbIds].m_uiHighWord = po_Element->m_oId.m_uiHighWord;
                po_Ids[uiNbIds].m_uiLowWord = po_Element->m_oId.m_uiLowWord;
            }
            uiNbIds++;
        }
    }
    return uiNbIds;
}
