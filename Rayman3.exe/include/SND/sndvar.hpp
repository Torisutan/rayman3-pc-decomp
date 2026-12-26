#ifndef SND_SNDVAR_HPP
#define SND_SNDVAR_HPP

#include <string.h>
#include "SND/sstring.hpp"
#include "SND/sndcflowcontext.hpp"
#include "SND/sndflow.hpp"

namespace usnd
{
class CSndVarType;
class CVar;

inline unsigned int SwapUnsigned(unsigned int ui)
{
    return ((ui & 0xFF0000) | (ui >> 16)) >> 8 | ((ui & 0xFF00) | (ui << 16)) << 8;
}

inline int SwapSigned(int i)
{
    i = ((i & 0xFF0000) | (i >> 16)) >> 8 | ((i & 0xFF00) | (i << 16)) << 8;
    return i;
}

inline float SwapFloat(float f)
{
    float f2 = f;
    int  *p = (int *)&f2;
    int   i = *p;

    *(int *)&f2 = ((i & 0xFF0000) | (i >> 16)) >> 8 | ((i & 0xFF00) | (i << 16)) << 8;
    return *(float *)p;
}

inline void WriteToFlow(CDestFlow &ro_Flow, unsigned int uiValue)
{
    if (CFlowContextManager::fs_roGetInst().f_eGetWritingMode() == 1)
    {
        unsigned int ui = uiValue;
        uiValue = ((ui & 0xFF0000) | (ui >> 16)) >> 8 | ((ui & 0xFF00) | (ui << 16)) << 8;
    }
    ro_Flow.fv_uiWrite(&uiValue, 4, 1);
}

inline void WriteToFlow(CDestFlow &ro_Flow, int iValue)
{
    if (CFlowContextManager::fs_roGetInst().f_eGetWritingMode() == 1)
        iValue = SwapSigned(iValue);
    ro_Flow.fv_uiWrite(&iValue, 4, 1);
}

inline void WriteToFlow(CDestFlow &ro_Flow, float fValue)
{
    if (CFlowContextManager::fs_roGetInst().f_eGetWritingMode() == 1)
        fValue = SwapFloat(fValue);
    ro_Flow.fv_uiWrite(&fValue, 4, 1);
}

inline void WriteToFlow(CDestFlow &ro_Flow, unsigned short uwValue)
{
    if (CFlowContextManager::fs_roGetInst().f_eGetWritingMode() == 1)
        uwValue = (unsigned short)((uwValue >> 8) | (uwValue << 8));
    ro_Flow.fv_uiWrite(&uwValue, 2, 1);
}

inline void WriteToFlow(CDestFlow &ro_Flow, char cValue)
{
    ro_Flow.fv_uiWrite(&cValue, 1, 1);
}

inline void WriteToFlow(CDestFlow &ro_Flow, bool bValue)
{
    WriteToFlow(ro_Flow, (unsigned int)bValue);
}

inline void WriteToFlow(CDestFlow &ro_Flow, const sstring &ro_String)
{
    unsigned int uiSize = ro_String.size();

    WriteToFlow(ro_Flow, uiSize);
    if (uiSize)
        ro_Flow.fv_uiWrite(ro_String.c_str(), uiSize, 1);
}

inline void WriteToFlow(CDestFlow &ro_Flow, const char *czString)
{
    unsigned int uiSize = 0;

    if (czString)
        uiSize = strlen(czString);
    WriteToFlow(ro_Flow, uiSize);
    if (uiSize)
        ro_Flow.fv_uiWrite(czString, uiSize, 1);
}

class CSrcFlowHelper
{
public:
    static void fs_vRead(CSrcFlow &ro_Flow, sstring &ro_String);
};

inline void SwapBytes(unsigned int *p_uiValue)
{
    *p_uiValue = ((*p_uiValue & 0xFF) << 24) + ((*p_uiValue & 0xFF00) << 8) + ((*p_uiValue >> 8) & 0xFF00) + (*p_uiValue >> 24);
}

template <class T> inline void ReadFromFlow(CSrcFlow &ro_Flow, T &ro_Value)
{
    ro_Flow.fv_uiRead(&ro_Value, 4, 1);
    if (CFlowContextManager::fs_roGetInst().f_bGetSwapWhenReading())
        SwapBytes((unsigned int *)&ro_Value);
}

inline void ReadFromFlow(CSrcFlow &ro_Flow, char &rc_Value)
{
    ro_Flow.fv_uiRead(&rc_Value, 1, 1);
}

inline void ReadFromFlow(CSrcFlow &ro_Flow, bool &rb_Value)
{
    unsigned int uiValue;

    ReadFromFlow(ro_Flow, uiValue);
    rb_Value = uiValue != 0;
    if (CFlowContextManager::fs_roGetInst().f_bGetSwapWhenReading())
        SwapBytes((unsigned int *)&rb_Value);
}

inline void ReadFromFlow(CSrcFlow &ro_Flow, sstring &ro_String)
{
    CSrcFlowHelper::fs_vRead(ro_Flow, ro_String);
}

class CVarData
{
public:
    SND_M_UsndNewDelete
    CVarData(const CSndVarType *po_Type);
    virtual ~CVarData();
    virtual void f_vReadFromFlow(CSrcFlow &ro_Flow);
    void f_vWriteToFlow(CDestFlow &ro_Flow) const;
    const CSndVarType *m_poType;
};

template <class T> class TTypedVarData : public CVarData
{
public:
    TTypedVarData(const CSndVarType *po_Type) : CVarData(po_Type) {}
    T f_oGetValue(void) const { return m_oValue; }
    void f_vSetValue(T oValue) { m_oValue = oValue; }
    T m_oValue;
};

class CVarNotifTarget
{
public:
    virtual void fv_vVarChanged(CVar &ro_Var) = 0;
    virtual void fv_vVarDestroyed(CVar &ro_Var) = 0;
    virtual void fv_vVarAccessed(CVar &ro_Var) = 0;
};

struct CVarNotifTargets : public sset<CVarNotifTarget *, less<CVarNotifTarget *> >
{
};

class CVar
{
public:
    SND_M_UsndNewDelete
    CVar(const char *sz_Name);
    virtual ~CVar();
    const CSndVarType *f_poGetType(void) const { return m_poType; }
    void f_vValueChanged(void);
    void f_vValueAccessed(void);
    void f_vAddNotifTarget(CVarNotifTarget &ro_Target);
    void f_vRemoveNotifTarget(CVarNotifTarget &ro_Target);
    const CSndVarType *m_poType;
    CVarNotifTargets   m_oTargets;
    sstring            m_oName;
};

template <class T> class TTypedVar : public CVar
{
public:
    TTypedVar(const char *sz_Name) : CVar(sz_Name) {}
    void f_vSetValue(T oValue) { m_oValue = oValue; f_vValueChanged(); }
    const T &f_oGetValue(void) { f_vValueAccessed(); return m_oValue; }
    T m_oValue;
};

class CResObj;

class CObjectVar : public CVar
{
public:
    CObjectVar(const char *sz_Name);
    CResObj *f_poGetValue(void);
    void f_vSetValue(CResObj *poValue);
    CResObj *m_poValue;
};

class CSndVarType
{
public:
    enum tdeType
    {
        eBaseType = 0,
        eObjVar = 3,
        eResIdVar = 4,
        eEnumVar = 5
    };
    CSndVarType(tdeType eType, const char *sz_Name);
    tdeType f_eGetType(void) const;
    virtual CVarData *fv_poCreateVarData(void) const = 0;
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const;
    virtual void fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const = 0;
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const = 0;
    virtual void fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow) const;
    tdeType m_eType;
    const char *m_szName;
};

class CBaseVarType : public CSndVarType
{
public:
    enum tdeBaseType
    {
        eInt = 0,
        eFloat = 1,
        eString = 2,
        eBool = 3,
        eChar = 4
    };
    CBaseVarType(tdeBaseType eBaseType, const char *sz_Name) : CSndVarType(CSndVarType::eBaseType, sz_Name), m_eBaseType(eBaseType) {}
    tdeBaseType f_eGetBaseType(void) const { return m_eBaseType; }
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow) const;
    tdeBaseType m_eBaseType;
};

template <class T> inline void SetVarData(CVarData &ro_Data, const T &ro_Value) { ((TTypedVarData<T> &)ro_Data).f_vSetValue(ro_Value); }

template <class T> class TBaseVarType : public CBaseVarType
{
public:
    TBaseVarType(tdeBaseType eBaseType, const char *sz_Name) : CBaseVarType(eBaseType, sz_Name) {}
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
    {
        CBaseVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);

        T oValue = ((const TTypedVarData<T> &)ro_Data).f_oGetValue();
        WriteToFlow(ro_Flow, oValue);
    }
    virtual void fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const
    {
        T oValue;

        ReadFromFlow(ro_Flow, oValue);
        SetVarData(ro_Data, oValue);
    }
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const
    {
        TTypedVar<T> *po_Var = new TTypedVar<T>(sz_Name);

        po_Var->m_poType = this;
        if (po_Data)
            po_Var->f_vSetValue(((const TTypedVarData<T> *)po_Data)->f_oGetValue());
        return po_Var;
    }
    virtual void fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
    {
        T oValue = ((TTypedVar<T> &)ro_Var).f_oGetValue();

        WriteToFlow(ro_Flow, oValue);
    }
};

class CBoolVarType : public TBaseVarType<bool>
{
public:
    CBoolVarType(void);
    static CBoolVarType &fs_roGetInst(void);
    virtual CVarData *fv_poCreateVarData(void) const;
};

class CIntVarType : public TBaseVarType<int>
{
public:
    CIntVarType(void);
    static CIntVarType &fs_roGetInst(void);
    virtual CVarData *fv_poCreateVarData(void) const;
};

class CFloatVarType : public TBaseVarType<float>
{
public:
    CFloatVarType(void);
    static CFloatVarType &fs_roGetInst(void);
    virtual CVarData *fv_poCreateVarData(void) const;
};

class CCharVarType : public TBaseVarType<char>
{
public:
    CCharVarType(void);
    static CCharVarType &fs_roGetInst(void);
    virtual CVarData *fv_poCreateVarData(void) const;
};

class CStringVarType : public TBaseVarType<sstring>
{
public:
    CStringVarType(void);
    static CStringVarType &fs_roGetInst(void);
    virtual CVarData *fv_poCreateVarData(void) const;
};

class CVarAccess
{
public:
    virtual CVar *fv_poGetVar(const char *sz_Name) = 0;
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CSndVarType &ro_Type, const CVarData *po_Data) = 0;
};

struct CStringIsLess
{
    bool operator()(const char *sz_Left, const char *sz_Right) const { return strcmp(sz_Left, sz_Right) < 0; }
};

typedef smap<const char *, CVar *, CStringIsLess> CVarPtrMap;

struct CGlobalVarMap : public CVarPtrMap
{
};

class CGlobalVarAccess : public CVarAccess
{
public:
    CGlobalVarAccess(void);
    ~CGlobalVarAccess();
    virtual CVar *fv_poGetVar(const char *sz_Name);
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CSndVarType &ro_Type, const CVarData *po_Data);
    static CGlobalVarAccess &fs_roGetInst(void);
    unsigned char FUN_00411b20(const char *sz_Name);
    CGlobalVarMap m_oVars;
};

class CVarFactory
{
public:
    ~CVarFactory() {}
    static CVarFactory &fs_roGetInst(void);
    const CSndVarType *f_poReadVarTypeFromFlow(CSrcFlow &ro_Flow);
    CVarData *f_poReadVarDataFromFlow(CSrcFlow &ro_Flow);
};
}

#endif
