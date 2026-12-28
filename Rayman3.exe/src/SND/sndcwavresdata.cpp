#include "SND/sndcwavresdata.hpp"
#include "SND/sndclanguagemng.hpp"

using namespace usnd;

CClassInfo usnd::CWavResData::ms_oClassInfo("CWavResData", sizeof(CWavResData), 3, &CResData::ms_oClassInfo, 0, 0);

const CClassInfo &usnd::CWavResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

usnd::CWavResData::CWavResData(void)
    : m_fUnknown18(0.0f), m_fUnknown1C(1.0f), m_fUnknown38(0.5f)
{
    m_ucUnknown3C = 0x1C;
}

const CClassInfo &usnd::CWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CWavResData::~CWavResData()
{
}

void usnd::CWavResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CResData::fv_vReadFromFlow(ro_Flow);
    if (m_uiVersion > 1)
    {
        sstring o_Unknown;

        ReadFromFlow(ro_Flow, o_Unknown);
        m_oUnknown14 = o_Unknown.c_str();
    }
    ReadFromFlow(ro_Flow, m_fUnknown18);
    ReadFromFlow(ro_Flow, m_fUnknown38);
    ReadFromFlow(ro_Flow, m_fUnknown1C);
    if (m_uiVersion < 3)
    {
        bool bValue;

        ReadFromFlow(ro_Flow, bValue);
        FUN_00427e10(1, bValue);
        if (m_uiVersion < 2)
        {
            ReadFromFlow(ro_Flow, bValue);
            ReadFromFlow(ro_Flow, bValue);
            ReadFromFlow(ro_Flow, bValue);
            ReadFromFlow(ro_Flow, bValue);
            ReadFromFlow(ro_Flow, bValue);
        }
        else if (m_uiVersion < 3)
        {
            ReadFromFlow(ro_Flow, bValue);
            f_vSetUnknownFlags(bValue);
            ReadFromFlow(ro_Flow, bValue);
            FUN_00427e10(4, bValue);
        }
        FUN_00427e10(0x10, true);
        FUN_00427e10(0x20, false);
    }
    else
        ro_Flow.fv_uiRead(&m_ucUnknown3C, 1, 1);
    ReadFromFlow(ro_Flow, m_oWaveFileId);
    if (m_uiVersion < 3)
    {
        bool bValue;

        ReadFromFlow(ro_Flow, bValue);
        FUN_00427e10(2, bValue);
    }
    if (!f_bGetFlag(2))
        return;

    unsigned int uiNb;

    m_oWaveFileIds.clear();
    ReadFromFlow(ro_Flow, uiNb);
    for (unsigned int i = 0; i < uiNb; i++)
    {
        unsigned int uiLanguage;
        CUUID o_Id;

        ReadFromFlow(ro_Flow, uiLanguage);
        ReadFromFlow(ro_Flow, o_Id);
        m_oWaveFileIds.insert(smap<unsigned int, CUUID, less<unsigned int> >::V(uiLanguage, o_Id));
    }

    unsigned int uiCurrentLanguage = CLanguageMng::fs_roGetInst().f_uiGetCurrentLanguage();
    smap<unsigned int, CUUID, less<unsigned int> >::iterator it = m_oWaveFileIds.find(uiCurrentLanguage);

    if (it == m_oWaveFileIds.end())
        it = m_oWaveFileIds.begin();
    m_oWaveFileId = (*it).second;
}

void usnd::CWavResData::FUN_00427e10(unsigned int uiFlag, bool bValue)
{
    m_ucUnknown3C = (m_ucUnknown3C & ~uiFlag) | (bValue ? uiFlag : 0);
}

CResType &usnd::CWavResData::fv_roGetResType(void)
{
    return CWavResType::fs_roGetInst();
}

void usnd::CWavResData::fv_vGetReferencedObjects(CRefIdObj **ppo_Objs, unsigned int &rui_NbObjs, CUUID *po_Ids, unsigned int &rui_NbIds)
{
    if (m_oWaveFile.f_roGetId() == CUUID::ms_NULL)
    {
        rui_NbIds = 0;
        rui_NbObjs = 0;
        return;
    }

    CRefIdObj *po_Obj = m_oWaveFile;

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
            po_Ids[0] = m_oWaveFile.f_roGetId();
        rui_NbIds = 1;
        rui_NbObjs = 0;
    }
}

void usnd::CWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oUnknown14.c_str());
    WriteToFlow(ro_Flow, m_fUnknown18);
    WriteToFlow(ro_Flow, m_fUnknown38);
    WriteToFlow(ro_Flow, m_fUnknown1C);
    WriteToFlow(ro_Flow, (char)m_ucUnknown3C);
    WriteToFlow(ro_Flow, m_oWaveFileId);
    if (f_bGetFlag(2))
    {
        WriteToFlow(ro_Flow, m_oWaveFileIds.size());
        for (smap<unsigned int, CUUID, less<unsigned int> >::iterator it = m_oWaveFileIds.begin(); it != m_oWaveFileIds.end(); it++)
        {
            unsigned int uiLanguage = (*it).first;
            CUUID o_Id = (*it).second;

            WriteToFlow(ro_Flow, uiLanguage);
            WriteToFlow(ro_Flow, o_Id);
        }
    }
}
