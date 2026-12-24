#ifndef SND_SNDCCLASSINFO_HPP
#define SND_SNDCCLASSINFO_HPP

#include "SND/sndvar.hpp"

namespace usnd
{
class CRTTIClass;

class CClassInfo
{
public:
    typedef CRTTIClass *(*tdfnCreate)(void);
    typedef CRTTIClass *(*tdfnRead)(CSrcFlow &ro_Flow);

    SND_M_UsndNewDelete
    CClassInfo(const sstring &ro_Name, unsigned int uiObjectSize, unsigned int uiVersion, const CClassInfo *po_Base, tdfnCreate fn_poCreate, tdfnRead fn_poRead);
    ~CClassInfo();
    bool f_bIs(const sstring &ro_Name) const;
    bool f_bIsKindOf(const sstring &ro_Name) const;
    CRTTIClass *f_poCreateObj(void) const;
    sstring           m_oName;
    unsigned int      m_uiObjectSize;
    unsigned int      m_uiVersion;
    tdfnCreate        m_fnpoCreate;
    tdfnRead          m_fnpoRead;
    const CClassInfo *m_poBase;
};

class CClassFactory
{
public:
    CClassFactory(void);
    ~CClassFactory();
    static CClassFactory &fs_roGetInst(void);
    CRTTIClass *f_poCreateObj(const sstring &ro_Name);
    sstring m_oUnknown0;

    struct tdoClasses : public smap<sstring, CClassInfo *, less<sstring> >
    {
    };
    tdoClasses m_oClasses;
};
}

#endif
