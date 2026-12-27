#include "SND/sndcswitchresdata.hpp"
#include "SND/sndthread.hpp"

using namespace usnd;

CClassInfo usnd::CSwitchResData::ms_oClassInfo("CSwitchResData", sizeof(CSwitchResData), 1, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CSwitchResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CSwitchResData::fs_poCreateObj(void)
{
    return new CSwitchResData;
}

usnd::CSwitchResData::CSwitchElement::CSwitchElement(unsigned int uiValue, const CUUID &ro_Id) : m_pTarget(ro_Id), m_uiValue(uiValue)
{
}

usnd::CSwitchResData::CSwitchResData(void) : m_uiDefault(0), m_fVolume(0), m_poElements(0)
{
}

const CClassInfo &usnd::CSwitchResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CSwitchResData::~CSwitchResData()
{
    if (m_poElements)
    {
        CSwitchElement *po_Element = m_poElements;

        for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
        {
            po_Element->~CSwitchElement();
            po_Element++;
        }
        usnd_free(m_poElements);
    }
}

CResObj *usnd::CSwitchResData::fv_poCreateResObj(void)
{
    return 0;
}

CResObj *usnd::CSwitchResData::f_poCreateResObjForValue(unsigned int uiValue)
{
    CResData       *po_ResData = 0;
    CSwitchElement *po_Element = m_poElements;

    for (unsigned int ui = 0; ui < m_uiNbElements; po_Element++, ui++)
    {
        if (po_Element->m_uiValue == uiValue)
        {
            po_ResData = po_Element->m_pTarget;
            break;
        }
    }
    if (!po_ResData)
        po_ResData = m_poElements[m_uiDefault].m_pTarget;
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

CResType &usnd::CSwitchResData::fv_roGetResType(void)
{
    return CSwitchResType::fs_roGetInst();
}

void usnd::CSwitchResData::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
    CSwitchElement *po_Element = m_poElements;
    unsigned int uiNbIds = 0;
    unsigned int uiNbObjs = 0;

    for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
    {
        CRefIdObj *po_Obj = po_Element->m_pTarget;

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
                *po_Ids = po_Element->m_pTarget.f_roGetId();
                po_Ids++;
            }
            uiNbIds++;
        }
    }
    rui_NbObjs = uiNbObjs;
    rui_NbIds = uiNbIds;
}

void usnd::CSwitchResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CResData::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_fVolume);
    ReadFromFlow(ro_Flow, m_uiUnknown1C);
    ReadFromFlow(ro_Flow, m_uiDefault);
    ReadFromFlow(ro_Flow, m_uiNbElements);
    m_poElements = (CSwitchElement *)usnd_malloc(m_uiNbElements * sizeof(CSwitchElement));

    CSwitchElement *po_Element = m_poElements;

    for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
    {
        CUUID o_Id;
        unsigned int uiValue;

        ReadFromFlow(ro_Flow, uiValue);
        o_Id.f_vReadFromFlow(ro_Flow);
        po_Element = new (po_Element) CSwitchElement(uiValue, o_Id);
        po_Element++;
    }
}

void usnd::CSwitchResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_fVolume);
    WriteToFlow(ro_Flow, m_uiUnknown1C);
    WriteToFlow(ro_Flow, m_uiDefault);
    WriteToFlow(ro_Flow, m_uiNbElements);

    CSwitchElement *po_Element = m_poElements;

    for (unsigned int ui = 0; ui < m_uiNbElements; ui++)
    {
        WriteToFlow(ro_Flow, po_Element->m_uiValue);
        po_Element->m_pTarget.f_vWriteToFlow(ro_Flow);
        po_Element++;
    }
}

usnd::CSwitchResType::CSwitchResType(void) : CResType("CSwitchResData", "SwitchRes")
{
    CCmdInterface *po_Interface;

    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oInterface.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oInterface.f_vInsertInterface(*po_Interface);
    m_b2D = true;
    m_b3D = false;
    m_bPlayable = true;
}

CSwitchResType &usnd::CSwitchResType::fs_roGetInst(void)
{
    static CSwitchResType o_Inst;

    return o_Inst;
}
