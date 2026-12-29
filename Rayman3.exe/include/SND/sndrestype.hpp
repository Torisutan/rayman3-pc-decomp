#ifndef SND_SNDRESTYPE_HPP
#define SND_SNDRESTYPE_HPP

#include "SND/smap.hpp"
#include "SND/sndresdata.hpp"
#include "SND/slist.hpp"
#include "SND/sndcprogramhdr.hpp"
#include "SND/sndcrolloffparam.hpp"
#include "SND/sndvar.hpp"

namespace usnd
{

class CCmdDescr
{
public:
    CCmdDescr(unsigned int uiId, const char *sz_Declaration, bool bUnknown);
    CCmdDescr(const CCmdDescr &ro_Command);
    unsigned int f_uiGetId(void) const { return m_uiId; }
    bool f_bGetUnknown8(void) const { return m_bUnknown8; }
    unsigned int m_uiId;
    const char  *m_szDeclaration;
    bool         m_bUnknown8;
};

class CCmdInterface;

typedef slist<const CCmdDescr *> CCmdDescrList;
typedef smap<unsigned int, CCmdDescr, less<unsigned int> > CCmdDescrMap;
typedef smap<const char *, const CCmdInterface *, CStringIsLess> CCmdInterfacePtrMap;

class CCmdInterface
{
public:
    CCmdInterface(const char *sz_Name);
    void f_vAddCommand(unsigned int uiId, const char *sz_Declaration, bool bUnknown);
    void FUN_00420b90(const CCmdDescr &ro_Command);
    void f_vInsertInterface(const CCmdInterface &ro_Interface);
    void FUN_00420c40(CCmdDescrList &ro_List) const;
    void FUN_00420cc0(CCmdDescrList &ro_List) const;
    mutable CCmdDescrMap        m_oCommands;
    mutable CCmdInterfacePtrMap m_oInterfaces;
    mutable CCmdInterfacePtrMap m_oSubInterfaces;
    const char                 *m_czInterfaceName;
};

typedef smap<const char *, CCmdInterface, CStringIsLess> CStdInterfaceMap;

class CStdCmdInterfaces
{
public:
    CStdCmdInterfaces(void);
    ~CStdCmdInterfaces();
    static CStdCmdInterfaces &fs_roGetInst(void);
    CCmdInterface *f_poGetInterface(const char *sz_Name);
    void FUN_00421920(const CCmdInterface &ro_Interface);
    CStdInterfaceMap m_oInterfaces;
};

class CResType
{
public:
    CResType(const char *cz_ResDataClassName, const char *cz_Name);
    ~CResType() {}
    bool          m_b2D;
    bool          m_b3D;
    bool          m_bPlayable;
    CCmdInterface m_oInterface;
    const char   *m_czResDataClassName;
    CCmdDescrMap  m_oCommands;
};

class CEventResType : public CResType
{
public:
    CEventResType(void);
    static CEventResType &fs_roGetInst(void);
};

class CActorResType : public CResType
{
public:
    CActorResType(void);
    static CActorResType &fs_roGetInst(void);
};

class CProgramResType : public CResType
{
public:
    CProgramResType(void);
    static CProgramResType &fs_roGetInst(void);
};

class CWavResType : public CResType
{
public:
    CWavResType(void);
    static CWavResType &fs_roGetInst(void);
};

class CEventResObj : public CResObj
{
public:
    CEventResObj(CResData &ro_ResData);
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param) {}
};

class CProgramResData;

typedef sset<CIdObjPtr<CProgramResData>, less<CIdObjPtr<CProgramResData> > > CProgramSet;

struct CVarDataMap : public smap<sstring, CVarData *, less<sstring> >
{
};

class CActorResData : public CResData
{
public:
    CActorResData(void);
    virtual ~CActorResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    void FUN_0041e8a0(const CUUID &ro_Id);
    void FUN_0041ea10(CVarData *po_Data, const char *cz_Name);
    CVarData *f_poUnknownGetVar(const char *cz_Name);
    void FUN_0041eb50(void);
    void FUN_0041e7f0(CVarAccess *po_VarAccess);
    bool          m_b3D;
    CProgramSet   m_oPrograms;
    CVarDataMap   m_oVars;
    CRolloffParam m_oRolloff;
    CVarAccess   *m_poVarAccess;
};

class CProgramResData : public CResData
{
public:
    CProgramResData(void);
    virtual ~CProgramResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    unsigned char *f_pcGetDataPtr(void);
    unsigned int FUN_004206f0(void) const;
    void FUN_00420710(void);
    void FUN_004208b0(void);
    void FUN_00420760(const CUUID &ro_Id);
    bool                    m_bUnknown18;
    unsigned short         *m_p_uwObjectVars;
    CProgramHdr             m_oHdr;
    slist< CIdObjPtr<CResData> > m_oUnknown118;
    unsigned char          *m_p_ucData;
    unsigned int            m_uiFlags;
};

class CUnknownResTarget
{
public:
    virtual void fv_vUnknown0(void) = 0;
    virtual void fv_vUnknown4(void) = 0;
    virtual void fv_vUnknown8(CResData &ro_ResData, CResObj *po_ResObj) = 0;
};
}

#endif
