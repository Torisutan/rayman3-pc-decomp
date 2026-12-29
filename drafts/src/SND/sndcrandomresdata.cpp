#include "SND/sndcrandomresdata.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

CClassInfo usnd::CRandomResData::ms_oClassInfo("CRandomResData", sizeof(CRandomResData), 1, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CRandomResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CRandomResData::fs_poCreateObj(void)
{
    return new CRandomResData;
}

usnd::CRandomResData::CRandomElement::CRandomElement(float fProbability, const CUUID &ro_Id) : m_fProbability(fProbability), m_oResData(ro_Id)
{
}

usnd::CRandomResData::CRandomResData(void) : m_fVolume(0), m_poElements(0), m_poLast(0)
{
}

const CClassInfo &usnd::CRandomResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CRandomResData::~CRandomResData()
{
    if (m_poElements)
    {
        CRandomElement *po_Element = m_poElements;

        for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
        {
            po_Element->~CRandomElement();
            po_Element++;
        }
        usnd_free(m_poElements);
    }
}

CResObj *usnd::CRandomResData::fv_poCreateResObj(void)
{
    int             iRandom = usnd_uiRand(1000);
    CRandomElement *po_Element = m_poElements;
    CResData       *po_ResData = 0;

    for (unsigned int ui = 0; ui < m_uiNbElements; po_Element++, ui++)
    {
        iRandom += (int)(po_Element->m_fProbability * -1000.0);
        if (iRandom < 0)
        {
            if (m_poLast != (CResData *)po_Element->m_oResData)
                po_ResData = po_Element->m_oResData;
            else if (ui < m_uiNbElements - 1)
                po_ResData = (po_Element + 1)->m_oResData;
            else
                po_ResData = m_poElements->m_oResData;
            break;
        }
    }
    m_poLast = po_ResData;
    if (!po_ResData)
        return 0;

    CResObj *po_Obj = po_ResData->fv_poCreateResObj();

    if (!po_Obj)
        return 0;
    po_Obj->fv_vExecCmd(6, &m_fVolume);
    if (ms_poResObjCreationNotifTarget)
        ms_poResObjCreationNotifTarget->fv_vUnknown8(*this, po_Obj);
    return po_Obj;
}

CResType &usnd::CRandomResData::fv_roGetResType(void)
{
    return CRandomResType::fs_roGetInst();
}

void usnd::CRandomResData::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
    CRandomElement *po_Element = m_poElements;
    unsigned int uiNbIds = 0;
    unsigned int uiNbObjs = 0;

    for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
    {
        CRefIdObj *po_Obj = po_Element->m_oResData;

        if (po_Obj)
        {
            if (uiNbObjs < rui_NbObjs)
                *ppo_Objs++ = po_Obj;
            uiNbObjs++;
        }
        else
        {
            if (uiNbIds < rui_NbIds)
            {
                *po_Ids = po_Element->m_oResData.f_roGetId();
                po_Ids++;
            }
            uiNbIds++;
        }
    }
    rui_NbObjs = uiNbObjs;
    rui_NbIds = uiNbIds;
}

void usnd::CRandomResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CResData::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_fVolume);
    ReadFromFlow(ro_Flow, m_fUnknown1C);
    ReadFromFlow(ro_Flow, m_uiNbElements);
    m_poElements = (CRandomElement *)usnd_malloc(m_uiNbElements * sizeof(CRandomElement));

    CRandomElement *po_Element = m_poElements;

    for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
    {
        CUUID o_Id;
        float fValue;

        ReadFromFlow(ro_Flow, fValue);
        o_Id.f_vReadFromFlow(ro_Flow);
        po_Element = new (po_Element) CRandomElement(fValue, o_Id);
        po_Element++;
    }
}

void usnd::CRandomResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_fVolume);
    WriteToFlow(ro_Flow, m_fUnknown1C);
    WriteToFlow(ro_Flow, m_uiNbElements);

    CRandomElement *po_Element = m_poElements;

    for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
    {
        WriteToFlow(ro_Flow, po_Element->m_fProbability);
        po_Element->m_oResData.f_vWriteToFlow(ro_Flow);
        po_Element++;
    }
}

usnd::CRandomResType::CRandomResType(void) : CResType("CRandomResData", "Random")
{
}

CRandomResType &usnd::CRandomResType::fs_roGetInst(void)
{
    static CRandomResType o_Inst;

    return o_Inst;
}
