#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CPCWavResData::ms_oClassInfo("CPCWavResData", sizeof(CPCWavResData), 3, &CWavResData::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CPCWavResData::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CPCWavResData::fs_poCreateObj(void)
{
    return new CPCWavResData;
}

usnd::CPCWavResData::CPCWavResData(void) : m_iUnknown44(0), m_iUnknown48(0)
{
}

const CClassInfo &usnd::CPCWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CPCWavResData::~CPCWavResData()
{
    if (!(m_oWaveFile.f_roGetId() == CUUID::ms_NULL))
    {
        delete (CWaveFileIdObj *)m_oWaveFile;
        m_oWaveFile = NULL;
    }
}

CResObj *usnd::CPCWavResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj;
    CWaveFileIdObj *po_File = m_oWaveFile;

    if (!po_File)
        po_Obj = new CUnknownWav7(*this);
    else if (!(po_File->m_ucUnknown2C & 2))
    {
        m_iUnknown44++;
        po_Obj = new CUnknownWav8(*this);
    }
    else
        po_Obj = new CPCStreamWavResObj(*this);
    if (ms_poResObjCreationNotifTarget)
        ms_poResObjCreationNotifTarget->fv_vUnknown8(*this, po_Obj);
    return po_Obj;
}

void usnd::CPCWavResData::FUN_0041d340(CResObj *po_Obj)
{
    m_iUnknown44--;
}

void usnd::CPCWavResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWavResData::fv_vReadFromFlow(ro_Flow);
    if (!CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        m_oWaveFile.f_vSetId(m_oWaveFileId);
}

void usnd::CPCWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWavResData::fv_vWriteToFlow(ro_Flow);
}
