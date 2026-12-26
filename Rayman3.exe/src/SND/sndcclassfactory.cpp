#include "SND/sndcclassinfo.hpp"

using namespace usnd;

usnd::CClassFactory::CClassFactory(void)
{
}

CClassFactory &usnd::CClassFactory::fs_roGetInst(void)
{
    static CClassFactory o_Inst;

    return o_Inst;
}

CRTTIClass *usnd::CClassFactory::f_poCreateObj(const char *cz_ClassName) const
{
    const CClassInfo *po_Info = FUN_0040feb0(cz_ClassName);

    if (!po_Info)
        return 0;
    return po_Info->f_poCreateObj();
}

const CClassInfo *usnd::CClassFactory::FUN_0040feb0(const char *cz_ClassName) const
{
    CClassInfoMap::const_iterator it = m_oClasses.find(cz_ClassName);

    if (it == m_oClasses.end())
        return 0;
    return *it;
}

void usnd::CClassFactory::f_vRegisterClass(CClassInfo &ro_Info)
{
    m_oClasses.insert(ro_Info.m_oNode);
}
