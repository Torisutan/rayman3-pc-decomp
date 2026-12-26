#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CClassInfo usnd::CPCWaveFileIdObj::ms_oClassInfo("CPCWaveFileIdObj", sizeof(CPCWaveFileIdObj), 3, &CWaveFileIdObj::ms_oClassInfo, fs_poCreateObj, 0);

const CClassInfo &usnd::CPCWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    return ms_oClassInfo;
}

CRTTIClass *usnd::CPCWaveFileIdObj::fs_poCreateObj(void)
{
    return new CPCWaveFileIdObj;
}

usnd::CPCWaveFileIdObj::CPCWaveFileIdObj(void) : m_poSample(NULL)
{
    m_poEdiWaveFile = new CUnknownWav9;
}

const CClassInfo &usnd::CPCWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

usnd::CPCWaveFileIdObj::~CPCWaveFileIdObj()
{
    if (m_poSample)
    {
        delete m_poSample;
        m_poSample = NULL;
    }
}

void usnd::CPCWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vReadFromFlow(ro_Flow);
    if (!(m_ucUnknown2C & 2) && !CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        FUN_0041d590();
}

void usnd::CPCWaveFileIdObj::FUN_0041d590(void)
{
    if (!m_poSample)
    {
        CEdiWaveFile *po_File = f_poGetEdiWaveFile();
        const WAVEFORMATEX *p_stFormat = po_File->m_p_stFormat;
        CSrcFlow *po_Flow = new CMemSrcFlow(po_File->m_pvData, po_File->m_uiSize);
        CBaseSource *po_Source = NULL;
        CUnknownWav4 *po_Sample = NULL;

        if (p_stFormat->wFormatTag == sUnknownWav0::ms_iUnknown1)
        {
            sUnknownWav0 st_Format(sUnknownWav0::ms_iUnknown1, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
            unsigned int uiNbSamples = po_File->m_uiSize / st_Format.m_uwNbBlockBytes;

            po_Source = new CUnknownSmp5(st_Format, po_Flow, uiNbSamples, 0);
            po_Sample = new CUnknownWav4(uiNbSamples, st_Format, false);
        }
        else if (p_stFormat->wFormatTag == sUnknownWav0::ms_iUnknown2)
        {
            sUnknownWav0 st_Format(sUnknownWav0::ms_iUnknown1, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
            unsigned int uiNbSamples = po_File->m_p_stMpegInfo->m_uiNbSamples;
            unsigned int uiSize = po_File->m_p_stMpegInfo->m_uiOffset;

            po_Source = new CUnknownSmp6(st_Format, po_Flow, uiNbSamples, uiSize, -1);
            po_Sample = new CUnknownWav4(uiNbSamples, st_Format, false);
        }
        else if (p_stFormat->wFormatTag == sUnknownWav0::ms_iUnknown6)
        {
            sUnknownWav0 st_Format(sUnknownWav0::ms_iUnknown1, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->nBlockAlign);
            unsigned int uiNbSamples = po_File->m_p_stMpegInfo->m_uiNbSamples;

            po_Source = new CUnknownSmp7(st_Format, po_Flow, uiNbSamples, 0, po_File->m_p_stMpegInfo->m_uiOffset);
            po_Sample = new CUnknownWav4(uiNbSamples, st_Format, false);
        }
        po_Sample->fv_vConnectIn(po_Source, 0, 0);
        po_Sample->fv_bUnknown48();
        m_poSample = po_Sample;
        po_File->fv_vUnloadWaveData();
        if (po_Source)
            delete po_Source;
    }
}

C2DRenderer *usnd::CPCWaveFileIdObj::FUN_0041d790(void)
{
    if (m_ucUnknown2C & 2)
        return NULL;
    if (!m_poSample)
        FUN_0041d590();
    return m_poSample;
}

void usnd::CPCWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vWriteToFlow(ro_Flow);
}
