#include <string.h>
#include "SND/sndcclassinfo.hpp"

using namespace usnd;

usnd::CClassInfo::CClassInfo(const char *cz_Name, unsigned int uiObjectSize, unsigned int uiVersion, const CClassInfo *po_Base, tdfnCreate fn_poCreate, tdfnRead fn_poRead)
    : m_uiObjectSize(uiObjectSize), m_oNode(cz_Name, this), m_czName(cz_Name), m_uiVersion(uiVersion), m_fnpoCreate(fn_poCreate), m_fnpoRead(fn_poRead), m_poBase(po_Base)
{
    CClassFactory::fs_roGetInst().f_vRegisterClass(*this);
}

usnd::CClassInfo::~CClassInfo()
{
}

bool usnd::CClassInfo::f_bIs(const CClassInfo &ro_Info) const
{
    return this == &ro_Info;
}

bool usnd::CClassInfo::f_bIs(const char *cz_Name) const
{
    return strcmp(m_czName, cz_Name) == 0;
}

bool usnd::CClassInfo::f_bIsKindOf(const CClassInfo &ro_Info) const
{
    for (const CClassInfo *po_Info = this; po_Info; po_Info = po_Info->m_poBase)
        if (po_Info == &ro_Info)
            return true;
    return false;
}

bool usnd::CClassInfo::f_bIsKindOf(const char *cz_Name) const
{
    if (f_bIs(cz_Name))
        return true;
    for (const CClassInfo *po_Info = m_poBase; po_Info; po_Info = po_Info->m_poBase)
        if (po_Info->f_bIs(cz_Name))
            return true;
    return false;
}

CRTTIClass *usnd::CClassInfo::f_poCreateObj(void) const
{
    return m_fnpoCreate();
}
