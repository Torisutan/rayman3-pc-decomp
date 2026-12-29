#ifndef SND_SNDRESDATA_HPP
#define SND_SNDRESDATA_HPP

#include "SND/sndcclassinfo.hpp"
#include "SND/slist.hpp"
#include "SND/smap.hpp"

namespace usnd
{

struct CUUID
{
    static CUUID ms_NULL;
    CUUID(void);
    CUUID(const CUUID &ro_Id);
    CUUID(const char *cz_Id) { f_bSetIdFromString(cz_Id); }
    CUUID(unsigned int uiHighWord, unsigned int uiLowWord) : m_uiHighWord(uiHighWord), m_uiLowWord(uiLowWord) {}
    CUUID &operator=(const CUUID &ro_Id)
    {
        m_uiHighWord = ro_Id.m_uiHighWord;
        m_uiLowWord = ro_Id.m_uiLowWord;
        return *this;
    }
    bool operator==(const CUUID &ro_Id) const { return ro_Id.m_uiHighWord == m_uiHighWord && ro_Id.m_uiLowWord == m_uiLowWord; }
    bool operator<(const CUUID &ro_Id) const
    {
        if (ro_Id.m_uiHighWord == m_uiHighWord)
            return m_uiLowWord < ro_Id.m_uiLowWord;
        return m_uiHighWord < ro_Id.m_uiHighWord;
    }
    void f_vGenerate(void);

    bool f_bSetIdFromString(const char *cz_Id);
    void f_vReadFromFlow(CSrcFlow &ro_Flow);
    void f_vWriteToFlow(CDestFlow &ro_Flow) const;
    unsigned int m_uiHighWord;
    unsigned int m_uiLowWord;
};

class CRTTIClass
{
public:
    SND_M_UsndNewDelete
    CRTTIClass(void);
    virtual ~CRTTIClass();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
};

class CIdObj : public CRTTIClass
{
public:
    CIdObj(void);
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vSetId(const CUUID &ro_Id);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    CUUID m_oId;
};

class CRefIdObj : public CIdObj
{
public:
    CRefIdObj(void);
    virtual ~CRefIdObj();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vSetId(const CUUID &ro_Id);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    bool m_bUnknownC;
};

class CInterface
{
public:
    CInterface(void) {}
    virtual void fv_vRelease(void) = 0;
    virtual void fv_vAddRef(void) = 0;
};

class CResObj;
class CResType;
class CUnknownResTarget;

class CResData : public CRefIdObj
{
public:
    CResData(void);
    virtual ~CResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual CResType &fv_roGetResType(void) = 0;
    virtual CResObj *fv_poCreateResObj(void) = 0;
    virtual void fv_vUpdateData(unsigned int uiUnknown, CSrcFlow &ro_Flow);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CUnknownResTarget *ms_poResObjCreationNotifTarget;
    unsigned int m_uiVersion;
    sstring      m_oUnknown14;
};

class CResObj
{
public:
    SND_M_UsndNewDelete
    CResObj(CResData &ro_ResData, CResType &ro_ResType);
    virtual ~CResObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param) = 0;
    CResData &f_roGetResData(void);
    CResType &m_roResType;
    CResData &m_roResData;
};

class CLookupElement;

class CIdObjPtrMgr
{
public:

    class CLookupTable
    {
    public:
        SND_M_UsndNewDelete
        CLookupTable(unsigned int uiNbElements);
        ~CLookupTable();
        CLookupElement *FUN_00416770(void);
        bool FUN_004167b0(void);
        bool FUN_004167c0(void);
        void FUN_004167e0(CLookupElement &ro_Element);
        CLookupElement *m_po_Elements;
        unsigned int    m_uiNbElements;
        unsigned int    m_uiNbUsed;
    };

    typedef spair<CLookupTable *, CLookupElement *> tdoPlace;
    struct tdoTables : public sset<CLookupTable *, less<CLookupTable *> >
    {
    };
    struct tdoElements : public smap<CUUID, tdoPlace, less<CUUID> >
    {

        void f_vAdd(const CUUID &ro_Id, CLookupTable *po_Table, CLookupElement *po_Element) { insert(V(ro_Id, tdoPlace(po_Table, po_Element))); }
    };

    CIdObjPtrMgr(void);
    ~CIdObjPtrMgr();
    static CIdObjPtrMgr &fs_roGetInst(void);
    void f_vAddIdObj(CIdObj &ro_Obj);
    void f_vRemoveIdObj(CIdObj &ro_Obj);
    CIdObj *f_poGetIdObj(const CUUID &ro_Id);
    unsigned int f_uiGetPendingReferences(CUUID *po_Ids, unsigned int uiNbMaxIds);
    CLookupElement &f_roFindOrCreateLUTElement(const CUUID &ro_Id);
    CLookupElement &f_roAddIdObjReference(const CUUID &ro_Id);
    void f_vRemoveElement(CLookupElement &ro_Element);
    tdoTables   m_oTables;
    tdoElements m_oElements;
    bool        m_bUnknown18;
};

class CLookupElement
{
public:
    void FUN_0041e1f0(void)
    {
        if (!(m_oId == CUUID::ms_NULL) && --m_iNbReferences == 0 && m_poObj == NULL)
            CIdObjPtrMgr::fs_roGetInst().f_vRemoveElement(*this);
    }

    void f_vAddReference(void)
    {
        if (!(m_oId == CUUID::ms_NULL))
            ++m_iNbReferences;
    }
    CLookupElement(void) { f_vReset(); }
    CLookupElement(const CUUID &ro_Id, CIdObj *po_Obj, int iNbReferences);
    void f_vReset(void);
    void f_vSetId(const CUUID &ro_Id) { m_oId = ro_Id; }
    static CLookupElement ms_NULL;
    int          m_iNbReferences;
    CUUID        m_oId;
    CIdObj      *m_poObj;
};

template <class T> class CIdObjPtr
{
public:
    CIdObjPtr(T *po_Obj = NULL) : m_poElement(&CLookupElement::ms_NULL)
    {
        if (po_Obj)
            m_poElement = &CIdObjPtrMgr::fs_roGetInst().f_roFindOrCreateLUTElement(po_Obj->m_oId);
    }
    explicit CIdObjPtr(const CUUID &ro_Id) : m_poElement(&CIdObjPtrMgr::fs_roGetInst().f_roAddIdObjReference(ro_Id)) {}
    CIdObjPtr(const CIdObjPtr &ro_Ptr) : m_poElement(ro_Ptr.m_poElement) { m_poElement->f_vAddReference(); }
    ~CIdObjPtr() { m_poElement->FUN_0041e1f0(); }
    operator T *(void) const { return m_poElement ? (T *)m_poElement->m_poObj : NULL; }
    T *operator->(void) const { return (T *)m_poElement->m_poObj; }
    CIdObjPtr &operator=(const T *po_Obj)
    {
        m_poElement->FUN_0041e1f0();
        m_poElement = po_Obj ? &CIdObjPtrMgr::fs_roGetInst().f_roAddIdObjReference(po_Obj->m_oId) : &CLookupElement::ms_NULL;
        return *this;
    }
    bool operator<(const CIdObjPtr &ro_Ptr) const { return m_poElement < ro_Ptr.m_poElement; }
    const CUUID &f_roGetId(void) const { return m_poElement->m_oId; }
    void f_vSetId(const CUUID &ro_Id)
    {
        if (!(ro_Id == m_poElement->m_oId))
        {
            m_poElement->FUN_0041e1f0();
            m_poElement = &CIdObjPtrMgr::fs_roGetInst().f_roAddIdObjReference(ro_Id);
        }
    }
    void f_vReadFromFlow(CSrcFlow &ro_Flow)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        f_vSetId(o_Id);
    }
    void f_vWriteToFlow(CDestFlow &ro_Flow) const { f_roGetId().f_vWriteToFlow(ro_Flow); }
    CLookupElement *m_poElement;
};

enum tdeEventType
{
    EPLAYEVENT = 0,
    ESTOPEVENT = 1,
    EPITCHEVENT = 2,
    EVOLUMEEVENT = 3,
    EEXTRAEVENT = 4,
    ESTOPALLEVENT = 5,
    ESTOPANDGO = 6
};

class CEventResData : public CResData
{
public:
    CEventResData(void);
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    float        m_fCoeffA;
    float        m_fCoeffB;
    float        m_fCoeffC;
    float        m_fCoeffD;
    tdeEventType m_eEventType;
    CIdObjPtr<CResData> m_oTargetRes;
};
}

#endif
