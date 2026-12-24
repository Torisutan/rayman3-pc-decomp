#ifndef SND_SNDCOBJECTVARTYPES_HPP
#define SND_SNDCOBJECTVARTYPES_HPP

#include "SND/sndvar.hpp"
#include "SND/sndrestype.hpp"

namespace usnd
{
inline void ReadFromFlow(CSrcFlow &ro_Flow, CUUID &ro_Id)
{
    ro_Id.f_vReadFromFlow(ro_Flow);
}

inline void WriteToFlow(CDestFlow &ro_Flow, const CUUID &ro_Id)
{
    ro_Id.f_vWriteToFlow(ro_Flow);
}

class CObjectVarData : public CVarData
{
public:
    CObjectVarData(const CSndVarType *po_Type);
    CUUID m_oId;
};

class CObjectVarType : public CSndVarType
{
public:
    CObjectVarType(const sstring &ro_ObjectTypeName);
    virtual CVarData *fv_poCreateVarData(void) const;
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const;
    virtual void fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const;
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const;
    virtual void fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow) const;
    sstring m_oObjectTypeName;
};

struct CObjectVarTypeMap : public smap<sstring, CObjectVarType, less<sstring> >
{
};

class CObjectVarTypes
{
public:
    CObjectVarTypes(void);
    ~CObjectVarTypes();
    static CObjectVarTypes &fs_roGetInst(void);
    const CObjectVarType &f_roGetObjectVarType(const sstring &ro_Name);
    CObjectVarTypeMap m_oTypes;
};
}

#endif
