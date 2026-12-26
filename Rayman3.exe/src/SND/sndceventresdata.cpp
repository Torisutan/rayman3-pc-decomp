#include "SND/sndrestype.hpp"

using namespace usnd;

CClassInfo usnd::CEventResData::ms_oClassInfo("CEventResData", sizeof(CEventResData), 2, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CEventResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CEventResData::fs_poCreateObj(void)
{
    return new CEventResData;
}

usnd::CEventResData::CEventResData(void) : m_fCoeffA(1.0f), m_fCoeffB(1.0f), m_fCoeffC(1.0f), m_fCoeffD(1.0f), m_eEventType(EPLAYEVENT)
{
}

const CClassInfo &usnd::CEventResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

CResObj *usnd::CEventResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj = new CEventResObj(*this);

    if (ms_poResObjCreationNotifTarget)
        ms_poResObjCreationNotifTarget->fv_vUnknown8(*this, po_Obj);
    return po_Obj;
}

CResType &usnd::CEventResData::fv_roGetResType(void)
{
    return CEventResType::fs_roGetInst();
}

void usnd::CEventResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int e_Type;

    CResData::fv_vReadFromFlow(ro_Flow);
    if (m_uiVersion > 1)
    {
        sstring o_Unknown;

        ReadFromFlow(ro_Flow, o_Unknown);
        m_oUnknown14 = o_Unknown.c_str();
    }
    ReadFromFlow(ro_Flow, e_Type);
    m_eEventType = (tdeEventType)e_Type;
    m_oTargetRes.f_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_fCoeffA);
    ReadFromFlow(ro_Flow, m_fCoeffB);
    ReadFromFlow(ro_Flow, m_fCoeffC);
    ReadFromFlow(ro_Flow, m_fCoeffD);
}

void usnd::CEventResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);

    const CClassInfo &ro_Info = fv_roGetClassInfo();

    if (ro_Info.m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oUnknown14.c_str());
    WriteToFlow(ro_Flow, (unsigned int)m_eEventType);
    m_oTargetRes.f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_fCoeffA);
    WriteToFlow(ro_Flow, m_fCoeffB);
    WriteToFlow(ro_Flow, m_fCoeffC);
    WriteToFlow(ro_Flow, m_fCoeffD);
}

void usnd::CEventResData::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
    if (m_oTargetRes.f_roGetId() == CUUID::ms_NULL)
    {
        rui_NbIds = 0;
        rui_NbObjs = 0;
        return;
    }

    CRefIdObj *po_Obj = m_oTargetRes;

    if (po_Obj)
    {
        if (rui_NbObjs > 0)
            ppo_Objs[0] = po_Obj;
        rui_NbObjs = 1;
        rui_NbIds = 0;
    }
    else
    {
        if (rui_NbIds > 0)
            po_Ids[0] = m_oTargetRes.f_roGetId();
        rui_NbIds = 1;
        rui_NbObjs = 0;
    }
}
