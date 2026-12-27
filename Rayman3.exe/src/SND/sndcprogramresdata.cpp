#include "SND/sndrestype.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

CClassInfo usnd::CProgramResData::ms_oClassInfo("CProgramResData", sizeof(CProgramResData), 9, &CResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CProgramResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CProgramResData::fs_poCreateObj(void)
{
    return new CProgramResData;
}

const CClassInfo &usnd::CProgramResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

CResType &usnd::CProgramResData::fv_roGetResType(void)
{
    return CProgramResType::fs_roGetInst();
}

CResObj *usnd::CProgramResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj = new CProgramResObj(*this);

    if (ms_poResObjCreationNotifTarget)
        ms_poResObjCreationNotifTarget->fv_vUnknown8(*this, po_Obj);
    return po_Obj;
}

usnd::CProgramResData::CProgramResData(void) : m_bUnknown18(false), m_p_uwObjectVars(0), m_p_ucData(0), m_uiFlags(0)
{
}

usnd::CProgramResData::~CProgramResData()
{
    FUN_004208b0();
}

void usnd::CProgramResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int uiVersion;
    unsigned int uiHdrSize;
    unsigned int uiSize;
    unsigned int uiNb;

    CResData::fv_vReadFromFlow(ro_Flow);
    uiVersion = m_uiVersion;
    m_oUnknown14 = "";
    m_bUnknown18 = false;
    if (uiVersion < 6)
        return;
    ReadFromFlow(ro_Flow, uiHdrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstHdrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiSectionNb);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiInitStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrStackSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiHdlrNb);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiLocalFnNb);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiProgVarSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstVarPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiConstVarSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrCodePos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiDestrCodeSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiInitCodePos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiInitCodeSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiMainSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiFnDescrPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiFnDescrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiPrivCodePos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiPrivCodeSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiVarDescrPos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiVarDescrSize);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiPreDestrCodePos);
    ReadFromFlow(ro_Flow, m_oHdr.m_uiPreDestrCodeSize);
    if (uiVersion < 8)
        m_uiFlags = 0;
    else
        ReadFromFlow(ro_Flow, m_uiFlags);
    if (uiVersion >= 9)
        ReadFromFlow(ro_Flow, m_oHdr.m_uiObjectVarNb);
    uiSize = FUN_004206f0();
    FUN_00420710();
    if (!uiSize)
    {
        m_bUnknown18 = false;
        return;
    }
    for (unsigned int ui = 0; ui < uiSize; ui++)
        ro_Flow.fv_uiRead(&m_p_ucData[ui], 1, 1);
    m_bUnknown18 = true;
    if (uiVersion >= 9)
        ro_Flow.fv_uiRead(m_p_uwObjectVars, sizeof(unsigned short), m_oHdr.m_uiObjectVarNb);
    ReadFromFlow(ro_Flow, uiNb);
    for (unsigned int uiObj = 0; uiObj < uiNb; uiObj++)
    {
        CUUID o_Id;

        ReadFromFlow(ro_Flow, o_Id);
        FUN_00420760(o_Id);
    }
    m_oHdr.f_vInitHandlers(m_p_ucData);
}

void usnd::CProgramResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    unsigned int uiSize = m_oHdr.m_uiConstHdrSize + m_oHdr.m_uiSectionNb * 8;

    CResData::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, uiSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstHdrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiSectionNb);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiInitStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrStackSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiHdlrNb);
    WriteToFlow(ro_Flow, m_oHdr.m_uiLocalFnNb);
    WriteToFlow(ro_Flow, m_oHdr.m_uiProgVarSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstVarPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiConstVarSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrCodePos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiDestrCodeSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiInitCodePos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiInitCodeSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiMainSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiFnDescrPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiFnDescrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiPrivCodePos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiPrivCodeSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiVarDescrPos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiVarDescrSize);
    WriteToFlow(ro_Flow, m_oHdr.m_uiPreDestrCodePos);
    WriteToFlow(ro_Flow, m_oHdr.m_uiPreDestrCodeSize);
    uiSize = FUN_004206f0();
    if (uiSize)
    {
        WriteToFlow(ro_Flow, m_uiFlags);
        WriteToFlow(ro_Flow, m_oHdr.m_uiObjectVarNb);
        for (unsigned int ui = 0; ui < uiSize; ui++)
        {
            unsigned char c = m_p_ucData[ui];

            ro_Flow.fv_uiWrite(&c, 1, 1);
        }

        unsigned short *p_uwObjectVar = m_p_uwObjectVars;

        for (unsigned int uiVar = 0; uiVar < m_oHdr.m_uiObjectVarNb; uiVar++)
        {
            WriteToFlow(ro_Flow, *p_uwObjectVar);
            p_uwObjectVar++;
        }
        WriteToFlow(ro_Flow, m_oUnknown118.size());

        slist< CIdObjPtr<CResData> >::iterator it;

        for (it = m_oUnknown118.begin(); it != m_oUnknown118.end(); ++it)
            (*it).f_vWriteToFlow(ro_Flow);
    }
}

unsigned int usnd::CProgramResData::FUN_004206f0(void) const
{
    if (m_oHdr.m_uiFnDescrPos == -1)
        return 0;
    return m_oHdr.m_uiFnDescrPos + m_oHdr.m_uiFnDescrSize;
}

void usnd::CProgramResData::FUN_00420710(void)
{
    unsigned int uiSize;

    FUN_004208b0();
    uiSize = FUN_004206f0();
    if (uiSize)
        m_p_ucData = (unsigned char *)usnd_malloc(uiSize);
    if (m_oHdr.m_uiObjectVarNb)
        m_p_uwObjectVars = (unsigned short *)usnd_malloc(m_oHdr.m_uiObjectVarNb * sizeof(unsigned short));
}

unsigned char *usnd::CProgramResData::f_pcGetDataPtr(void)
{
    return m_p_ucData;
}

void usnd::CProgramResData::FUN_00420760(const CUUID &ro_Id)
{
    m_oUnknown118.push_back(CIdObjPtr<CResData>(ro_Id));
}

void usnd::CProgramResData::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
    unsigned int uiNbIds = 0;
    unsigned int uiNbObjs = 0;

    for (slist< CIdObjPtr<CResData> >::iterator it = m_oUnknown118.begin(); it != m_oUnknown118.end(); it++)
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

void usnd::CProgramResData::FUN_004208b0(void)
{
    if (m_p_ucData)
    {
        usnd_free(m_p_ucData);
        m_p_ucData = NULL;
    }
    if (m_p_uwObjectVars)
    {
        usnd_free(m_p_uwObjectVars);
        m_p_uwObjectVars = NULL;
    }
}
