#ifndef SND_SNDCSWITCHRESDATA_HPP
#define SND_SNDCSWITCHRESDATA_HPP

#include "SND/sndrestype.hpp"

namespace usnd
{
class CSwitchResType : public CResType
{
public:
    CSwitchResType(void);
    static CSwitchResType &fs_roGetInst(void);
};

class CSwitchResData : public CResData
{
public:
    CResObj *f_poCreateResObjForValue(unsigned int uiValue);
    unsigned int m_uiUnknown18;
    unsigned int m_uiInfoType;
};

class CRandomResType : public CResType
{
public:
    CRandomResType(void);
    static CRandomResType &fs_roGetInst(void);
};

struct CRandomElement
{
    float                m_fChance;
    CIdObjPtr<CResData>  m_oResData;
};

class CRandomResData : public CResData
{
public:
    unsigned int    m_uiNbElements;
    unsigned int    m_uiUnknown1C;
    unsigned int    m_uiUnknown20;
    CRandomElement *m_poElements;
};
}

#endif
