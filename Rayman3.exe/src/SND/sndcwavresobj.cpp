#include <math.h>
#include "SND/sndcwavresdata.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CWavResObj::CWavResObj(CWavResData &ro_ResData)
    : CResObj(ro_ResData, CWavResType::fs_roGetInst()), m_pvHandle(NULL), m_poSample(NULL), m_uwNbVolumes(1), m_uwNbPitches(1), m_uwUsedSlots(0x101)
{
    unsigned int i;

    m_a3_fVolume[0] = 0.0f;
    m_a3_fPitch[0] = 1.0f;
    for (i = 1; i < 3; i++)
    {
        m_a3_fVolume[i] = 0.0f;
        m_a3_fPitch[i] = 1.0f;
    }
    m_o2DParams.m_fPitch = 1.0f;
    m_o2DParams.m_fSpace = 1.0f;
    m_o2DParams.m_fPan = 0.5f;
    m_o2DParams.m_fVol = 0.0f;
}

usnd::CWavResObj::~CWavResObj()
{
    if (m_pvHandle)
    {
        m_poSample->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
}

void usnd::CWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    switch (uiCmd)
    {
    case 0:
        fv_vPlay();
        break;
    case 1:
        if ((ro_ResData.m_ucUnknown3C & 4) && m_pvHandle)
        {
            m_poSample->fv_vUnknown18(m_pvHandle);
            m_poSample->fv_vUnknownC(m_pvHandle);
            m_pvHandle = NULL;
        }
        break;
    case 2:
        if (m_pvHandle)
        {
            if (!(ro_ResData.m_ucUnknown3C & 4))
                m_poSample->fv_vUnknown18(m_pvHandle);
            else
                m_poSample->fv_vUnknown1C(m_pvHandle);
        }
        break;
    case 3:
        if (m_pvHandle)
            m_poSample->fv_vUnknown20(m_pvHandle);
        break;
    case 4:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(fv_bIsPlaying());
        break;
    case 6:
    {
        float fValue = *(float *)pv_Param;

        FUN_0041c090(0, fValue);
        break;
    }
    case 7:
        *(float *)pv_Param = FUN_0041c0b0(0);
        break;
    case 8:
        *(unsigned int *)pv_Param = FUN_0041c100();
        break;
    case 9:
        FUN_0041c150(*(unsigned int *)pv_Param);
        break;
    case 10:
        FUN_0041c090(((sUnknownWav1 *)pv_Param)->m_uiSlot, ((sUnknownWav1 *)pv_Param)->m_fValue);
        break;
    case 12:
    {
        float fValue = *(float *)pv_Param;

        FUN_0041c0c0(0, fValue);
        break;
    }
    case 13:
        *(float *)pv_Param = FUN_0041c0f0(0);
        break;
    case 14:
        *(unsigned int *)pv_Param = FUN_0041c1a0();
        break;
    case 15:
        FUN_0041c1f0(*(unsigned int *)pv_Param);
        break;
    case 16:
        FUN_0041c0c0(((sUnknownWav1 *)pv_Param)->m_uiSlot, ((sUnknownWav1 *)pv_Param)->m_fValue);
        break;
    case 18:
    {
        float fValue = *(float *)pv_Param;

        m_o2DParams.m_fPan = fValue;
        if (m_pvHandle && (ro_ResData.m_ucUnknown3C & 0x10))
            m_poSample->fv_vUnknown38(fValue, m_pvHandle);
        break;
    }
    case 19:
        *(float *)pv_Param = m_o2DParams.m_fPan;
        break;
    case 20:
    {
        float fValue = *(float *)pv_Param;

        m_o2DParams.m_fSpace = fValue;
        if (m_pvHandle)
            m_poSample->fv_vUnknown40(fValue, m_pvHandle);
        break;
    }
    case 21:
        *(float *)pv_Param = m_o2DParams.m_fSpace;
        break;
    case 22:
        f_vSet2DParams(*(C2DParams *)pv_Param);
        break;
    case 31:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(false);
        break;
    case 30:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(((ro_ResData.m_ucUnknown3C & 8) || (ro_ResData.m_ucUnknown3C & 0x10)) ? 1 : 0);
        break;
    }
}

void usnd::CWavResObj::fv_vPlay(void)
{
    if (m_pvHandle)
        m_poSample->fv_bUnknown14(m_pvHandle);
}

bool usnd::CWavResObj::fv_bIsPlaying(void)
{
    if (!m_pvHandle)
        return false;
    return m_poSample->fv_bUnknown24(m_pvHandle);
}

void usnd::CWavResObj::fv_vSetVol(float f_Volume)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    m_o2DParams.m_fVol = f_Volume;
    if (m_pvHandle)
    {
        CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;

        m_poSample->fv_vUnknown28((float)exp((po_File->m_fUnknown10 + ro_ResData.m_fUnknown18 + f_Volume) * 0.15), m_pvHandle);
    }
}

void usnd::CWavResObj::f_vSet2DParams(const C2DParams &ro_Params)
{
    m_o2DParams = ro_Params;
    if (((CWavResData &)f_roGetResData()).m_ucUnknown3C & 8)
        FUN_0041c090(1, ro_Params.m_fVol);
    else
        f_vUpdateVolume();
    FUN_0041c0c0(1, ro_Params.m_fPitch);
    if (m_pvHandle && (((CWavResData &)f_roGetResData()).m_ucUnknown3C & 0x10))
    {
        m_poSample->fv_vUnknown38(ro_Params.m_fPan, m_pvHandle);
        m_poSample->fv_vUnknown40(ro_Params.m_fSpace, m_pvHandle);
    }
}

void usnd::CWavResObj::FUN_0041c090(unsigned int uiSlot, float f_Volume)
{
    m_a3_fVolume[uiSlot] = f_Volume;
    f_vUpdateVolume();
}

float usnd::CWavResObj::FUN_0041c0b0(unsigned int uiSlot)
{
    return m_a3_fVolume[uiSlot];
}

void usnd::CWavResObj::FUN_0041c0c0(unsigned int uiSlot, float f_Pitch)
{
    if ((((CWavResData &)f_roGetResData()).m_ucUnknown3C & 0x20) || uiSlot != 1)
    {
        m_a3_fPitch[uiSlot] = f_Pitch;
        f_vUpdatePitch();
    }
}

float usnd::CWavResObj::FUN_0041c0f0(unsigned int uiSlot)
{
    return m_a3_fPitch[uiSlot];
}

unsigned int usnd::CWavResObj::FUN_0041c100(void)
{
    for (unsigned int i = 0; i < 3; i++)
    {
        if (!FUN_0041c330(i))
        {
            FUN_0041c2f0(i, true);
            m_a3_fVolume[i] = 0.0f;
            if (m_uwNbVolumes <= i)
                m_uwNbVolumes = i + 1;
            return i;
        }
    }
    return 0xFFFF;
}

void usnd::CWavResObj::FUN_0041c150(unsigned int uiSlot)
{
    FUN_0041c2f0(uiSlot, false);
    if (uiSlot == m_uwNbVolumes - 1)
        m_uwNbVolumes--;
    if (m_a3_fVolume[uiSlot] != 0.0f)
    {
        m_a3_fVolume[uiSlot] = 0.0f;
        f_vUpdateVolume();
    }
}

unsigned int usnd::CWavResObj::FUN_0041c1a0(void)
{
    for (unsigned int i = 0; i < 3; i++)
    {
        if (!FUN_0041c390(i))
        {
            FUN_0041c350(i, true);
            m_a3_fPitch[i] = 1.0f;
            if (m_uwNbPitches <= i)
                m_uwNbPitches = i + 1;
            return i;
        }
    }
    return 0xFFFF;
}

void usnd::CWavResObj::FUN_0041c1f0(unsigned int uiSlot)
{
    FUN_0041c350(uiSlot, false);
    if (uiSlot == m_uwNbPitches - 1)
        m_uwNbPitches--;
    if (m_a3_fPitch[uiSlot] != 1.0f)
    {
        m_a3_fPitch[uiSlot] = 1.0f;
        f_vUpdatePitch();
    }
}

void usnd::CWavResObj::f_vUpdateVolume(void)
{
    m_o2DParams.m_fVol = m_a3_fVolume[0];
    for (unsigned int i = 1; i < m_uwNbVolumes; i++)
    {
        if (FUN_0041c330(i))
            m_o2DParams.m_fVol += m_a3_fVolume[i];
    }
    fv_vSetVol(m_o2DParams.m_fVol);
}

void usnd::CWavResObj::f_vUpdatePitch(void)
{
    m_o2DParams.m_fPitch = m_a3_fPitch[0];
    for (unsigned int i = 1; i < m_uwNbPitches; i++)
    {
        if (FUN_0041c390(i))
            m_o2DParams.m_fPitch *= m_a3_fPitch[i];
    }
    if (m_pvHandle)
        m_poSample->fv_vUnknown30(m_o2DParams.m_fPitch, m_pvHandle);
}

void usnd::CWavResObj::FUN_0041c2f0(unsigned int uiSlot, bool bUsed)
{
    unsigned int uiMask = 1 << uiSlot;
    unsigned int uiOthers = ~uiMask;

    if (bUsed)
        m_uwUsedSlots = (m_uwUsedSlots & uiOthers) | uiMask;
    else
        m_uwUsedSlots &= uiOthers;
}

bool usnd::CWavResObj::FUN_0041c330(unsigned int uiSlot)
{
    return (m_uwUsedSlots & (unsigned short)(1 << uiSlot)) != 0;
}

void usnd::CWavResObj::FUN_0041c350(unsigned int uiSlot, bool bUsed)
{
    unsigned int uiMask = 0x100 << uiSlot;
    unsigned int uiOthers = ~uiMask;

    if (bUsed)
        m_uwUsedSlots = (m_uwUsedSlots & uiOthers) | uiMask;
    else
        m_uwUsedSlots &= uiOthers;
}

bool usnd::CWavResObj::FUN_0041c390(unsigned int uiSlot)
{
    return (m_uwUsedSlots & (0x100 << uiSlot)) != 0;
}
