#ifndef SND_SNDCSWITCHRESDATA_HPP
#define SND_SNDCSWITCHRESDATA_HPP

#include <new>
#include "SND/sndrestype.hpp"

namespace usnd
{
class CSwitchResData : public CResData
{
public:
    class CSwitchElement
    {
    public:
        CSwitchElement(unsigned int uiValue, const CUUID &ro_Id);
        CIdObjPtr<CResData> m_pTarget;
        unsigned int        m_uiValue;
    };

    CSwitchResData(void);
    virtual ~CSwitchResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    CResObj *f_poCreateResObjForValue(unsigned int uiValue);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    unsigned int    m_uiNbElements;
    unsigned int    m_uiUnknown1C;
    unsigned int    m_uiDefault;
    float           m_fVolume;
    CSwitchElement *m_poElements;
};

class CSwitchResType : public CResType
{
public:
    CSwitchResType(void);
    static CSwitchResType &fs_roGetInst(void);
};
}

#endif
