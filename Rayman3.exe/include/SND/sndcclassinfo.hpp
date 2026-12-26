#ifndef SND_SNDCCLASSINFO_HPP
#define SND_SNDCCLASSINFO_HPP

#include "SND/sstaticmap.hpp"
#include "SND/sndvar.hpp"

namespace usnd
{
class CRTTIClass;
class CClassInfo;

typedef CStaticMap<const char *, const CClassInfo *, CStringIsLess> CClassInfoMap;

class CClassInfo
{
public:
    typedef CRTTIClass *(*tdfnCreate)(void);
    typedef CRTTIClass *(*tdfnRead)(CSrcFlow &ro_Flow);

    CClassInfo(const char *cz_Name, unsigned int uiObjectSize, unsigned int uiVersion, const CClassInfo *po_Base, tdfnCreate fn_poCreate, tdfnRead fn_poRead);
    ~CClassInfo();
    bool f_bIs(const CClassInfo &ro_Info) const;
    bool f_bIs(const char *cz_Name) const;
    bool f_bIsKindOf(const CClassInfo &ro_Info) const;
    bool f_bIsKindOf(const char *cz_Name) const;
    CRTTIClass *f_poCreateObj(void) const;
    unsigned int             m_uiObjectSize;
    CClassInfoMap::sTreeNode m_oNode;
    const char              *m_czName;
    unsigned int             m_uiVersion;
    tdfnCreate               m_fnpoCreate;
    tdfnRead                 m_fnpoRead;
    const CClassInfo        *m_poBase;
};

class CResInitMgr
{
public:
    CResInitMgr(void);
    ~CResInitMgr(void) {}
    static CResInitMgr &fs_roGetInst(void);
    bool f_bInit(void);
    bool m_bUnknown0;
};

class CClassFactory
{
public:
    CClassFactory(void);
    static CClassFactory &fs_roGetInst(void);
    CRTTIClass *f_poCreateObj(const char *cz_ClassName) const;
    const CClassInfo *FUN_0040feb0(const char *cz_ClassName) const;
    void f_vRegisterClass(CClassInfo &ro_Info);
    CClassInfoMap m_oClasses;
};
}

#endif
