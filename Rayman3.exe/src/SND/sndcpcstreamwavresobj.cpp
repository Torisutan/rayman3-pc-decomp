#include "SND/sndcwavresdata.hpp"
#include "SND/sndfilecache.hpp"

using namespace usnd;

CUnknownMutex  usnd::sUnknownWav17::ms_oMutex;
sUnknownWav17 *usnd::sUnknownWav17::ms_poFree = NULL;

static unsigned int DAT_005b9c14 = 600;
static unsigned int DAT_005b9c18 = 100;

void *usnd::sUnknownWav17::fs_pvAlloc(size_t ui_Size)
{
    sUnknownWav17 *po_Wait;

    ms_oMutex.f_vEnter();
    po_Wait = ms_poFree;
    if (po_Wait)
    {
        sUnknownWav17 *po_Next = po_Wait->m_poNext;

        if (po_Next)
            po_Next->m_poPrev = NULL;
        ms_poFree = po_Next;
        ms_oMutex.f_vLeave();
        return po_Wait;
    }
    po_Wait = (sUnknownWav17 *)usnd_malloc(sizeof(sUnknownWav17));
    ms_oMutex.f_vLeave();
    return po_Wait;
}

void usnd::sUnknownWav17::fs_vFree(void *pv_Ptr)
{
    sUnknownWav17 *po_Wait = (sUnknownWav17 *)pv_Ptr;

    ms_oMutex.f_vEnter();
    po_Wait->m_poPrev = NULL;
    po_Wait->m_poNext = ms_poFree;
    if (ms_poFree)
        ms_poFree->m_poPrev = po_Wait;
    ms_poFree = po_Wait;
    ms_oMutex.f_vLeave();
}

usnd::CPCStreamWavResObj::CPCStreamWavResObj(CPCWavResData &ro_ResData)
    : CWavResObj(ro_ResData), m_poMarkers(NULL), m_uiPos(0), m_poEndTarget(NULL), m_poFirstWait(NULL), m_poMarkerSource(NULL), m_poAhead(NULL), m_poSource(NULL)
{
    CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;
    CEdiWaveFile   *po_Edi = po_File->f_poGetEdiWaveFile();
    CSrcFlow       *po_Flow;

    m_poMarkers = &po_File->m_poEdiWaveFile->m_oMarkers;
    if ((po_File->m_ucUnknown2C & 4) == 4 && po_Edi->m_pvData)
        po_Flow = new CMemSrcFlow(po_Edi->m_pvData, po_Edi->m_uiSize);
    else
    {
        unsigned int uiPos = po_Edi->m_uiDataPos;

        if (!(po_File->m_ucUnknown2C & 1))
            uiPos += po_File->m_uiUnknown14;
        po_Flow = new CUnknownFile1(po_File->m_oUnknown20.c_str(), uiPos, po_Edi->m_uiSize);
    }

    const WAVEFORMATEX *p_stFormat = po_Edi->m_p_stFormat;
    sUnknownWav0        st_Format(sUnknownWav0::ms_iUnknown1, (unsigned char)p_stFormat->nChannels, p_stFormat->nSamplesPerSec, (unsigned char)p_stFormat->wBitsPerSample, p_stFormat->wBitsPerSample / 8 * p_stFormat->nChannels);
    CBaseSource       *po_Source = NULL;

    if (po_Edi->m_p_stFormat->wFormatTag == sUnknownWav0::ms_iUnknown1)
    {
        unsigned int uiNbSamples = po_Edi->m_uiSize / st_Format.m_uwNbBlockBytes;

        po_Source = new CUnknownSmp5(st_Format, po_Flow, uiNbSamples, 0);
    }
    else if (po_Edi->m_p_stFormat->wFormatTag == sUnknownWav0::ms_iUnknown2)
    {
        unsigned int uiNbSamples = po_Edi->m_p_stMpegInfo->m_uiNbSamples;
        unsigned int uiSize = po_Edi->m_p_stMpegInfo->m_uiOffset;

        po_Source = new CUnknownSmp6(st_Format, po_Flow, uiNbSamples, uiSize, -1);
    }
    else if (po_Edi->m_p_stFormat->wFormatTag == sUnknownWav0::ms_iUnknown6)
    {
        unsigned int uiNbSamples = po_Edi->m_p_stMpegInfo->m_uiNbSamples;
        unsigned int uiSkip = po_Edi->m_p_stMpegInfo->m_uiOffset;

        po_Source = new CUnknownSmp7(st_Format, po_Flow, uiNbSamples, 0, uiSkip);
    }
    m_poSource = new CUnknownSmp12(st_Format, DAT_005b9c14 * st_Format.m_uiFrequency / 1000, po_Source);
}

usnd::CPCStreamWavResObj::~CPCStreamWavResObj()
{
    m_oMutex.f_vEnter();
    if (m_uiChannel)
        m_poSample->fv_vCloseChannel(m_uiChannel);
    m_uiChannel = 0;
    for (tdoTimers::iterator o_It = m_oTimers.begin(); o_It != m_oTimers.end(); o_It++)
        delete *o_It;
    m_oTimers.clear();
    if (m_poEndTarget)
        m_poEndTarget->fv_vRelease();
    while (m_poFirstWait)
    {
        m_poFirstWait->m_poTarget->fv_vRelease();
        FUN_00413680(m_poFirstWait);
    }
    if (m_poSample)
        delete m_poSample;
    if (m_poAhead)
        delete m_poAhead;
    if (m_poMarkerSource)
        delete m_poMarkerSource;
    if (m_poSource)
        delete m_poSource;
    m_poSample = NULL;
    m_oMutex.f_vLeave();
}

void usnd::CPCStreamWavResObj::FUN_00412af0(unsigned int uiTime)
{
    DAT_005b9c18 = uiTime;
}

void usnd::CPCStreamWavResObj::FUN_00412b00(unsigned int uiTime)
{
    DAT_005b9c14 = uiTime;
}

void usnd::CPCStreamWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CUnknownMutexUser o_User(m_oMutex);
    unsigned char ucFlags = 0;
    tdoMarkers::iterator o_It;
    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    switch (uiCmd)
    {
    case 1:
    {
        if (m_poEndTarget)
        {
            m_poEndTarget->fv_vRelease();
            m_poEndTarget = NULL;
        }
        for (tdoTimers::iterator o_It = m_oTimers.begin(); o_It != m_oTimers.end(); o_It++)
            (*o_It)->f_vKill();
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
    case 2:
    {
        for (tdoTimers::iterator o_It = m_oTimers.begin(); o_It != m_oTimers.end(); o_It++)
        {
            if ((*o_It)->f_bIsSet())
                (*o_It)->f_vPause();
        }
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
    case 3:
    {
        for (tdoTimers::iterator o_It = m_oTimers.begin(); o_It != m_oTimers.end(); o_It++)
        {
            if ((*o_It)->f_bIsSet())
                (*o_It)->f_vResume();
        }
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
    case 1000:
    case 1001:
        break;
    case 1002:
        (*(CPCStreamWavResObj **)pv_Param)->FUN_00413100(this);
        m_poSample = NULL;
        m_uiChannel = 0;
        m_poMarkerSource = NULL;
        m_poAhead = NULL;
        break;
    case 1003:
        if (m_poEndTarget)
            m_poEndTarget->fv_vRelease();
        m_poEndTarget = *(CNotifTarget **)pv_Param;
        break;
    case 1004:
        if (m_poMarkers)
        {
            o_It = m_poMarkers->begin();

            sstring *po_Name = *(sstring **)pv_Param;

            while (o_It != m_poMarkers->end() && !(*o_It).second.FUN_00413000(*po_Name))
                o_It++;
            if (o_It != m_poMarkers->end())
            {
                FUN_00413760();
                FUN_004135a0((*o_It).first);
            }
        }
        break;
    case 1005:
        FUN_00413760();
        FUN_004135a0(0);
        break;
    case 1012:
        ucFlags |= 1;
    case 1008:
    {
        tdstWaitMarkerName *p_stWait = (tdstWaitMarkerName *)pv_Param;
        CNotifTarget       *po_Target = p_stWait->m_poTarget;

        if (po_Target)
        {
            sstring *po_Name = p_stWait->m_poName;

            if (m_poMarkers)
            {
                for (o_It = m_poMarkers->begin(); o_It != m_poMarkers->end(); o_It++)
                {
                    tdoMarkers::V &ro_Marker = *o_It;

                    if (!strncmp(ro_Marker.second.c_str(), po_Name->c_str(), po_Name->length()))
                        FUN_00413630(ro_Marker.first, po_Target, &ro_Marker.second, ucFlags);
                }
            }
            po_Target->fv_vRelease();
        }
        if (m_poMarkerSource)
            FUN_004135d0(m_poMarkerSource->f_uiGetCurPos());
        break;
    }
    case 1011:
        ucFlags |= 1;
    case 1007:
    {
        ucFlags |= 2;

        CNotifTarget *po_Target = *(CNotifTarget **)pv_Param;

        if (po_Target)
        {
            int iPos = m_poMarkerSource ? m_poMarkerSource->f_uiGetCurPos() : m_uiPos;

            if (m_poMarkers)
            {
                o_It = m_poMarkers->upper_bound(iPos);

                if (o_It != m_poMarkers->end())
                {
                    tdoMarkers::V &ro_Marker = *o_It;

                    FUN_00413630(ro_Marker.first, po_Target, &ro_Marker.second, ucFlags);
                }
            }
            po_Target->fv_vRelease();
        }
        if (m_poMarkerSource)
            FUN_004135d0(m_poMarkerSource->f_uiGetCurPos());
        break;
    }
    case 1010:
        ucFlags |= 1;
    case 1006:
    {
        tdstWaitMarkerName *p_stWait = (tdstWaitMarkerName *)pv_Param;

        ucFlags |= 2;

        CNotifTarget *po_Target = p_stWait->m_poTarget;

        if (po_Target)
        {
            sstring *po_Name = p_stWait->m_poName;
            int iPos = m_poMarkerSource ? m_poMarkerSource->f_uiGetCurPos() : m_uiPos;

            if (m_poMarkers)
            {
                o_It = m_poMarkers->upper_bound(iPos);

                for (; o_It != m_poMarkers->end() && strncmp((*o_It).second.c_str(), po_Name->c_str(), po_Name->length()); o_It++)
                    ;
                if (o_It != m_poMarkers->end())
                {
                    tdoMarkers::V &ro_Marker = *o_It;

                    FUN_00413630(ro_Marker.first, po_Target, &ro_Marker.second, ucFlags);
                }
            }
            po_Target->fv_vRelease();
        }
        if (m_poMarkerSource)
            FUN_004135d0(m_poMarkerSource->f_uiGetCurPos());
        break;
    }
    case 1013:
        ucFlags |= 1;
    case 1009:
    {
        CNotifTarget *po_Target = *(CNotifTarget **)pv_Param;

        if (po_Target)
        {
            if (m_poMarkers)
            {
                for (o_It = m_poMarkers->begin(); o_It != m_poMarkers->end(); ++o_It)
                {
                    tdoMarkers::V &ro_Marker = *o_It;

                    FUN_00413630(ro_Marker.first, po_Target, &ro_Marker.second, ucFlags);
                }
            }
            po_Target->fv_vRelease();
        }
        if (m_poMarkerSource)
            FUN_004135d0(m_poMarkerSource->f_uiGetCurPos());
        break;
    }
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
}

bool usnd::sstring::FUN_00413000(const sstring &roString) const
{
    if (m_pcData == ms_szEmpty)
        return roString.m_pcData == ms_szEmpty;
    if (roString.m_pcData == ms_szEmpty)
        return false;
    return strcmp(m_pcData, roString.m_pcData) == 0;
}

void usnd::CPCStreamWavResObj::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    CUnknownMutexUser o_User(m_oMutex);

    if (pv_Param)
        f_vNotifyTargets();
    else
    {
    unsigned int uiPos = m_poMarkerSource->f_uiGetCurPos();

    if (m_poEndTarget)
        m_poEndTarget->fv_vNotify(this, NULL);

    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (m_poMarkerSource && uiPos == m_poMarkerSource->f_uiGetCurPos() && (ro_ResData.m_ucUnknown3C & 1))
        FUN_004135a0(0);
    }
}

void usnd::CPCStreamWavResObj::FUN_00413100(CPCStreamWavResObj *po_Other)
{
    m_poSample = po_Other->m_poSample;
    m_uiChannel = po_Other->m_uiChannel;
    m_o2DParams = po_Other->m_o2DParams;
    m_poMarkerSource = po_Other->m_poMarkerSource;
    m_poAhead = po_Other->m_poAhead;
    m_poMarkerSource->f_vConnect(m_poSource);
    m_poMarkerSource->f_vSetCurPos(m_uiPos);
    FUN_004135d0(m_uiPos);
    m_poMarkerSource->f_vSetEndNotif(this, NULL);
}

void usnd::CPCStreamWavResObj::fv_vPlay(void)
{
    CUnknownMutexUser o_User(m_oMutex);

    m_poSample = new CUnknownWav15(m_poSource->f_roGetFormat(), DAT_005b9c18);
    m_poAhead = new CUnknownSmp11(m_poSource->f_roGetFormat(), m_poSource->f_roGetFormat().m_uiFrequency * DAT_005b9c14 / 1000);
    m_poMarkerSource = new CSimpleTriggerBox;
    m_poMarkerSource->f_vSetEndNotif(this, NULL);
    m_poMarkerSource->f_vSetCurPos(m_uiPos);
    FUN_004135d0(m_uiPos);
    m_poMarkerSource->f_vConnect(m_poSource);
    m_poAhead->f_vConnect(m_poMarkerSource);
    m_poSample->f_vConnect(m_poAhead);
    m_uiChannel = m_poSample->fv_uiOpenChannel();
    fv_vSetVol(m_o2DParams.m_fVol);

    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (ro_ResData.m_ucUnknown3C & 0x10)
        m_poSample->fv_vSetPan(m_o2DParams.m_fPan, m_uiChannel);
    m_poAhead->m_poBuffer->FUN_00419fc0();
    m_poSample->fv_bPlay(m_uiChannel);
}

bool usnd::CPCStreamWavResObj::fv_bIsPlaying(void)
{
    CUnknownMutexUser o_User(m_oMutex);
    bool              bPlaying = false;

    if (m_uiChannel)
        bPlaying = m_poSample->fv_bIsPlaying(m_uiChannel);
    if (!bPlaying)
    {
        tdoTimers::iterator o_End = m_oTimers.end();

        for (tdoTimers::iterator o_It = m_oTimers.begin(); o_It != o_End && !bPlaying; ++o_It)
        {
            if ((*o_It)->f_bIsSet())
                bPlaying = true;
        }
    }
    return bPlaying;
}

void usnd::CPCStreamWavResObj::f_vNotifyTargets(void)
{
    int            iPos = m_uiPos;
    sUnknownWav17 *po_First;
    sUnknownWav17 *po_Last;
    sUnknownWav17 *po_Wait;

    if (m_poMarkerSource)
        iPos = m_poMarkerSource->f_uiGetCurPos();
    po_First = f_pGetNextNotif(iPos);
    if (po_First && po_First->m_iPos > iPos)
        po_First = NULL;
    po_Last = po_First;
    if (po_Last)
    {
        while (po_Last->m_poNext && po_Last->m_poNext->m_iPos == iPos)
            po_Last = po_Last->m_poNext;
        if (po_First->m_poPrev)
            po_First->m_poPrev->m_poNext = po_Last->m_poNext;
        else
            m_poFirstWait = po_Last->m_poNext;
        if (po_Last->m_poNext)
            po_Last->m_poNext->m_poPrev = po_First->m_poPrev;
        po_Last->m_poNext = NULL;
        po_First->m_poPrev = NULL;
    }
    for (po_Wait = po_First; po_Wait; po_Wait = po_Wait->m_poNext)
    {
        if (!(po_Wait->m_ucFlags & 1))
        {
            po_Wait->m_poTarget->fv_vNotify(this, &po_Wait->m_poName);
            if (po_Wait->m_ucFlags & 2)
                po_Wait->m_poTarget->fv_vRelease();
        }
        else if (m_poMarkerSource)
        {
            CTimer *po_Timer = NULL;
            tdoTimers::iterator o_It = m_oTimers.begin();
            while (o_It != m_oTimers.end() && (*o_It)->f_bIsSet())
                o_It++;
            if (o_It != m_oTimers.end())
                po_Timer = *o_It;
            else
            {
                po_Timer = new CTimer;
                m_oTimers.insert(po_Timer);
            }
            unsigned int uiNbSamples = m_poMarkerSource->f_uiGetPulledSamples();
            unsigned int uiDelay = (uiNbSamples + m_poAhead->f_uiUnknownNbSamples()) * 1000;

            uiDelay = uiDelay / m_poSource->f_roGetFormat().m_uiFrequency + DAT_005b9c18;

            if (!(po_Wait->m_ucFlags & 2))
                po_Wait->m_poTarget->fv_vAddRef();
            po_Timer->f_bSet(uiDelay, 1, po_Wait->m_poTarget, &po_Wait->m_poName, false);
        }
    }
    while (po_First)
    {
        po_Wait = po_First;
        po_First = po_First->m_poNext;
        if (po_Wait->m_ucFlags & 2)
            delete po_Wait;
        else
            f_vInsertNotif(po_Wait);
    }
    if (m_poMarkerSource)
        FUN_004135d0(m_poMarkerSource->f_uiGetCurPos() + 1);
}

void usnd::CPCStreamWavResObj::FUN_004135a0(unsigned int uiPos)
{
    if (m_poMarkerSource)
        m_poMarkerSource->f_vSetCurPos(uiPos);
    m_uiPos = uiPos;
    m_poSource->fv_uiSetPos(uiPos);
    f_vNotifyTargets();
}

void usnd::CPCStreamWavResObj::FUN_004135d0(int iPos)
{
    sUnknownWav17 *po_Wait = f_pGetNextNotif(iPos);

    if (po_Wait)
        m_poMarkerSource->f_vSetNotifPos(po_Wait->m_iPos, this, (void *)1);
    else
        m_poMarkerSource->f_vSetNotifPos(0xFFFFFFFF, NULL, (void *)1);
}

void usnd::CPCStreamWavResObj::FUN_00413630(int iPos, CNotifTarget *po_Target, sstring *po_Name, unsigned char ucFlags)
{
    sUnknownWav17 *po_Wait = new sUnknownWav17(iPos, po_Target, po_Name, ucFlags);

    po_Target->fv_vAddRef();
    f_vInsertNotif(po_Wait);
}

void usnd::CPCStreamWavResObj::FUN_00413680(sUnknownWav17 *po_Wait)
{
    if (po_Wait->m_poNext)
        po_Wait->m_poNext->m_poPrev = po_Wait->m_poPrev;
    if (po_Wait->m_poPrev)
        po_Wait->m_poPrev->m_poNext = po_Wait->m_poNext;
    if (po_Wait == m_poFirstWait)
        m_poFirstWait = m_poFirstWait->m_poNext;
    delete po_Wait;
}

sUnknownWav17 *usnd::CPCStreamWavResObj::f_pGetNextNotif(int iPos)
{
    sUnknownWav17 *po_Wait = m_poFirstWait;

    while (po_Wait && po_Wait->m_iPos < iPos)
        po_Wait = po_Wait->m_poNext;
    return po_Wait;
}

void usnd::CPCStreamWavResObj::f_vInsertNotif(sUnknownWav17 *po_Wait)
{
    if (!m_poFirstWait)
    {
        m_poFirstWait = po_Wait;
        po_Wait->m_poNext = NULL;
        po_Wait->m_poPrev = NULL;
    }
    else if (po_Wait->m_iPos < m_poFirstWait->m_iPos)
    {
        m_poFirstWait->m_poPrev = po_Wait;
        po_Wait->m_poNext = m_poFirstWait;
        po_Wait->m_poPrev = NULL;
        m_poFirstWait = po_Wait;
    }
    else
    {
        sUnknownWav17 *po_Before = m_poFirstWait;

        while (po_Before->m_poNext && po_Before->m_poNext->m_iPos <= po_Wait->m_iPos)
            po_Before = po_Before->m_poNext;
        po_Wait->m_poNext = po_Before->m_poNext;
        po_Before->m_poNext = po_Wait;
        po_Wait->m_poPrev = po_Before;
        if (po_Wait->m_poNext)
            po_Wait->m_poNext->m_poPrev = po_Wait;
    }
}

void usnd::CPCStreamWavResObj::FUN_00413760(void)
{
    sUnknownWav17 *po_Wait = m_poFirstWait;

    while (po_Wait)
    {
        if (po_Wait->m_ucFlags & 2)
        {
            sUnknownWav17 *po_Old = po_Wait;

            po_Wait = po_Wait->m_poNext;
            FUN_00413680(po_Old);
        }
        else
            po_Wait = po_Wait->m_poNext;
    }
}
