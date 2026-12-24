#ifndef SND_SNDCRANDOMRESDATA_HPP
#define SND_SNDCRANDOMRESDATA_HPP

#include <new>
#include "SND/sndrestype.hpp"

namespace usnd
{
class CRandomResData : public CResData
{
public:
    class CRandomElement
    {
    public:
        CRandomElement(float fProbability, const CUUID &ro_Id);
        float               m_fProbability;
        CIdObjPtr<CResData> m_oResData;
    };

    CRandomResData(void);
    virtual ~CRandomResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static CClassInfo ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    unsigned int    m_uiNbElements;
    float           m_fUnknown1C;
    float           m_fVolume;
    CRandomElement *m_poElements;
    CResData       *m_poLast;
};

class CRandomResType : public CResType
{
public:
    CRandomResType(void);
    static CRandomResType &fs_roGetInst(void);
};
}

#endif
