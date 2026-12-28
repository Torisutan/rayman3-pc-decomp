#include "SND/sndclink.hpp"

using namespace usnd;

CClassInfo usnd::CActorResData::ms_oClassInfo("CActorResData", sizeof(CActorResData), 2, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CActorResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CActorResData::fs_poCreateObj(void)
{
    return new CActorResData;
}

const CClassInfo &usnd::CActorResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

CResType &usnd::CActorResData::fv_roGetResType(void)
{
    return CActorResType::fs_roGetInst();
}

usnd::CActorResData::CActorResData(void) : m_b3D(true), m_oRolloff(CRolloffParam::ms_DefaultParams), m_poVarAccess(NULL)
{
    FUN_0041e7f0(&CGlobalVarAccess::fs_roGetInst());
}

usnd::CActorResData::~CActorResData()
{
    FUN_0041eb50();
}

CResObj *usnd::CActorResData::fv_poCreateResObj(void)
{
    CActorResObj *po_Obj = new CActorResObj(*this);

    if (ms_poResObjCreationNotifTarget)
        ms_poResObjCreationNotifTarget->fv_vUnknown8(*this, po_Obj);
    for (CProgramSet::iterator it = m_oPrograms.begin(); it != m_oPrograms.end(); it++)
    {
        CResObj *po_Program = (*it)->fv_poCreateResObj();
        CActorProgramContext &ro_Context = po_Obj->m_oProgramContext;

        ro_Context.fv_vAddRunningObj(*po_Program, 0, 0, true, po_Obj);
        ro_Context.f_vSetRunningObjResident(po_Program);
    }
    return po_Obj;
}

void usnd::CActorResData::FUN_0041e7f0(CVarAccess *po_VarAccess)
{
    m_poVarAccess = po_VarAccess;
}

void usnd::CActorResData::FUN_0041e8a0(const CUUID &ro_Id)
{
    m_oPrograms.insert(CIdObjPtr<CProgramResData>(ro_Id));
}

void usnd::CActorResData::FUN_0041ea10(CVarData *po_Data, const char *cz_Name)
{
    m_oVars.insert(CVarDataMap::V(cz_Name, po_Data));
}

CVarData *usnd::CActorResData::f_poUnknownGetVar(const char *cz_Name)
{
    CVarDataMap::iterator it = m_oVars.find(cz_Name);

    if (it == m_oVars.end())
        return NULL;
    return (*it).second;
}

void usnd::CActorResData::FUN_0041eb50(void)
{
    for (CVarDataMap::iterator it = m_oVars.begin(); it != m_oVars.end(); it++)
        delete (*it).second;
    m_oVars.clear();
}

void usnd::CActorResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int uiNb;
    unsigned int ui;

    CResData::fv_vReadFromFlow(ro_Flow);
    if (m_uiVersion > 1)
    {
        sstring o_Unknown;

        ReadFromFlow(ro_Flow, o_Unknown);
        m_oUnknown14 = o_Unknown.c_str();
    }
    ReadFromFlow(ro_Flow, uiNb);
    for (ui = 0; ui < uiNb; ui++)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        FUN_0041e8a0(o_Id);
    }
    ReadFromFlow(ro_Flow, uiNb);
    for (ui = 0; ui < uiNb; ui++)
    {
        sstring   o_Name;
        CVarData *po_Data;

        ReadFromFlow(ro_Flow, o_Name);
        po_Data = CVarFactory::fs_roGetInst().f_poReadVarDataFromFlow(ro_Flow);
        FUN_0041ea10(po_Data, o_Name.c_str());
    }
    m_oRolloff.f_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_b3D);
}

void usnd::CActorResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oUnknown14.c_str());
    WriteToFlow(ro_Flow, m_oPrograms.size());
    for (CProgramSet::iterator it = m_oPrograms.begin(); it != m_oPrograms.end(); it++)
        (*it).f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_oVars.size());
    for (CVarDataMap::iterator itVar = m_oVars.begin(); itVar != m_oVars.end(); itVar++)
    {
        CVarData *po_Data = (*itVar).second;
        unsigned int uiSize = (*itVar).first.size();

        WriteToFlow(ro_Flow, uiSize);
        if (uiSize)
            ro_Flow.fv_uiWrite((*itVar).first.c_str(), uiSize, 1);
        po_Data->f_vWriteToFlow(ro_Flow);
    }
    m_oRolloff.f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_b3D);
}

void usnd::CActorResData::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
    unsigned int uiNbIds = 0;
    unsigned int uiNbObjs = 0;

    for (CProgramSet::iterator it = m_oPrograms.begin(); it != m_oPrograms.end(); it++)
    {
        CRefIdObj *po_Obj = *it;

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
                *po_Ids = (*it).f_roGetId();
                po_Ids++;
            }
            uiNbIds++;
        }
    }
    rui_NbObjs = uiNbObjs;
    rui_NbIds = uiNbIds;
}
