#include "SND/sndcediwavefile.hpp"
#include <stdio.h>

using namespace usnd;

#define SND_C_RiffId    0x46464952
#define SND_C_WaveId    0x45564157
#define SND_C_FormatId  0x20746D66
#define SND_C_DataId    0x61746164
#define SND_C_DataPosId 0x78746164
#define SND_C_MpegId    0x33706D75
#define SND_C_CueId     0x20657563
#define SND_C_ListId    0x5453494C
#define SND_C_AdtlId    0x6C746461
#define SND_C_LabelId   0x6C62616C
#define SND_C_TextId    0x7478746C

struct sRiff
{
    unsigned int m_uiId;
    unsigned int m_uiSize;
    unsigned int m_uiType;
};

struct sChunk
{
    unsigned int m_uiId;
    unsigned int m_uiSize;
};

static char gs_a1024_cName[1024];

usnd::CEdiWaveFile::CCueDescriptor::CCueDescriptor(void) : m_p_stText(NULL)
{
}

usnd::CEdiWaveFile::CCueDescriptor::~CCueDescriptor()
{
    if (m_p_stText)
        delete m_p_stText;
}

usnd::CEdiWaveFile::CEdiWaveFile(void) : m_uiFormatSize(0), m_pvData(NULL), m_poCues(NULL), m_p_stMpegInfo(NULL), m_p_stFormat(NULL)
{
}

usnd::CEdiWaveFile::~CEdiWaveFile()
{
    if (m_p_stFormat)
    {
        usnd_free(m_p_stFormat);
        m_p_stFormat = NULL;
        m_uiFormatSize = 0;
    }
    if (m_p_stMpegInfo)
    {
        usnd_free(m_p_stMpegInfo);
        m_p_stMpegInfo = NULL;
    }
    if (m_poCues)
    {
        delete[] m_poCues;
        m_poCues = NULL;
    }
    m_oMarkers.clear();
}

bool usnd::CEdiWaveFile::fv_bRead(const sstring &ro_Name, bool bLoad)
{
    CStdFileSrcFlow o_Flow;

    if (!o_Flow.f_bOpen(ro_Name.c_str()))
    {
        char a2048_cMessage[2048];

        sprintf(a2048_cMessage, "Error in CWaveFile f_vRead() : %s can't be opened", ro_Name.c_str());
        return false;
    }
    if (!fv_bReadFromFlow(o_Flow, bLoad))
    {
        char a2048_cMessage[2048];

        sprintf(a2048_cMessage, "Error in CWaveFile f_vRead() : %s can't be read from", ro_Name.c_str());
        return false;
    }
    return true;
}

unsigned int usnd::CEdiWaveFile::f_uiReadPaddingBytes(CSrcFlow &ro_Flow)
{
    unsigned int uiRest = ro_Flow.fv_uiGetPos() & 1;

    if (!uiRest)
        return 0;

    unsigned int uiSize = 2 - uiRest;

    ro_Flow.fv_uiSetPos(uiSize, CFlow::E_Current);
    return uiSize;
}

void usnd::CEdiWaveFile::f_vReinit(void)
{
    if (m_p_stFormat)
    {
        usnd_free(m_p_stFormat);
        m_p_stFormat = NULL;
        m_uiFormatSize = 0;
    }
    if (m_p_stMpegInfo)
    {
        usnd_free(m_p_stMpegInfo);
        m_p_stMpegInfo = NULL;
    }
    if (m_poCues)
    {
        delete[] m_poCues;
        m_poCues = NULL;
    }
    m_oMarkers.clear();
    fv_vUnloadWaveData();
}

bool usnd::CEdiWaveFile::fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad)
{
    sRiff st_Riff;
    sChunk st_Chunk;
    unsigned int uiNbRead;

    f_vReinit();
    m_oMarkers.clear();
    ro_Flow.fv_uiRead(&st_Riff, sizeof(st_Riff), 1);
    if (st_Riff.m_uiId != SND_C_RiffId)
        return false;
    if (st_Riff.m_uiType != SND_C_WaveId)
        return false;

    unsigned int uiPos = 4;

    while (uiPos < st_Riff.m_uiSize)
    {
        usnd_memset(&st_Chunk, 0, sizeof(st_Chunk));
        uiNbRead = ro_Flow.fv_uiRead(&st_Chunk, 1, sizeof(st_Chunk));
        if (!uiNbRead)
            break;
        uiPos += uiNbRead;
        switch (st_Chunk.m_uiId)
        {
        case SND_C_FormatId:
            m_uiFormatSize = st_Chunk.m_uiSize;
            m_p_stFormat = (WAVEFORMATEX *)usnd_malloc(st_Chunk.m_uiSize);
            ro_Flow.fv_uiRead(m_p_stFormat, m_uiFormatSize, 1);
            uiPos += st_Chunk.m_uiSize;
            uiPos += f_uiReadPaddingBytes(ro_Flow);
            break;
        case SND_C_CueId:
            uiNbRead = ro_Flow.fv_uiRead(&m_iNbCues, 1, sizeof(m_iNbCues));
            uiPos += uiNbRead;
            m_poCues = new CCueDescriptor[m_iNbCues];
            {
                for (int i = 0; i < m_iNbCues; i++)
                {
                    uiNbRead = ro_Flow.fv_uiRead(&m_poCues[i].m_stPoint, 1, sizeof(sCuePoint));
                    uiPos += uiNbRead;
                }
            }
            break;
        case SND_C_MpegId:
            m_p_stMpegInfo = (tdstMpegInfo *)usnd_malloc(st_Chunk.m_uiSize);
            ro_Flow.fv_uiRead(m_p_stMpegInfo, st_Chunk.m_uiSize, 1);
            uiPos += st_Chunk.m_uiSize;
            break;
        case SND_C_ListId:
        {
            unsigned int uiType;

            uiNbRead = ro_Flow.fv_uiRead(&uiType, 1, sizeof(uiType));
            uiPos += uiNbRead;
            break;
        }
        case SND_C_DataId:
            m_uiSize = st_Chunk.m_uiSize;
            m_uiDataPos = uiPos + 8;
            ro_Flow.fv_uiSetPos(st_Chunk.m_uiSize, CFlow::E_Current);
            uiPos += st_Chunk.m_uiSize;
            uiPos += f_uiReadPaddingBytes(ro_Flow);
            break;
        case SND_C_DataPosId:
            uiNbRead = ro_Flow.fv_uiRead(&m_uiSize, 1, sizeof(m_uiSize));
            uiPos += uiNbRead;
            uiNbRead = ro_Flow.fv_uiRead(&m_uiDataPos, 1, sizeof(m_uiDataPos));
            uiPos += uiNbRead;
            break;
        case SND_C_TextId:
        {
            sCueText *p_stText = new sCueText;

            uiNbRead = ro_Flow.fv_uiRead(p_stText, 1, sizeof(sCueText));
            uiPos += uiNbRead;
            if (p_stText->m_uiCueId <= (unsigned int)m_iNbCues)
                m_poCues[p_stText->m_uiCueId - 1].m_p_stText = p_stText;
            else
                delete p_stText;
            break;
        }
        case SND_C_LabelId:
        {
            unsigned int uiCueId;

            uiNbRead = ro_Flow.fv_uiRead(&uiCueId, 1, sizeof(uiCueId));
            uiPos += uiNbRead;
            if (uiCueId <= (unsigned int)m_iNbCues)
            {
                CCueDescriptor &ro_Cue = m_poCues[uiCueId - 1];

                if (st_Chunk.m_uiSize & 1)
                    st_Chunk.m_uiSize++;
                uiNbRead = ro_Flow.fv_uiRead(gs_a1024_cName, 1, st_Chunk.m_uiSize - 4);
                uiPos += uiNbRead;

                char *pcChar = gs_a1024_cName;

                for (int i = st_Chunk.m_uiSize - 4; i > 0; i--, pcChar++)
                {
                    if (*pcChar == (char)0xA0)
                        *pcChar = ' ';
                }
                ro_Cue.m_strName = gs_a1024_cName;
            }
            else
                ro_Flow.fv_uiSetPos(st_Chunk.m_uiSize - 4, CFlow::E_Current);
            break;
        }
        default:
            ro_Flow.fv_uiSetPos(st_Chunk.m_uiSize, CFlow::E_Current);
            uiPos += st_Chunk.m_uiSize;
            uiPos += f_uiReadPaddingBytes(ro_Flow);
            break;
        }
    }

    unsigned int uiNbSamples = m_uiSize / (m_p_stFormat->wBitsPerSample / 8 * m_p_stFormat->nChannels);

    if (m_p_stFormat->wFormatTag != WAVE_FORMAT_PCM)
        uiNbSamples = m_p_stMpegInfo->m_uiNbSamples;
    for (unsigned int uiCue = 0; uiCue < (unsigned int)m_iNbCues; uiCue++)
    {
        CCueDescriptor &ro_Cue = m_poCues[uiCue];

        if (ro_Cue.m_stPoint.m_uiSampleOffset <= uiNbSamples)
            m_oMarkers.insert(smultimap<unsigned int, sstring, less<unsigned int> >::V(ro_Cue.m_stPoint.m_uiSampleOffset, ro_Cue.m_strName));
    }
    return true;
}

void usnd::CEdiWaveFile::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    sRiff st_Riff;
    sChunk st_Chunk;

    st_Riff.m_uiId = SND_C_RiffId;
    st_Riff.m_uiSize = m_uiFormatSize + 12;
    if (m_p_stMpegInfo)
        st_Riff.m_uiSize += 16;
    if (m_pvData)
        st_Riff.m_uiSize += m_uiSize + 8;
    else
        st_Riff.m_uiSize += 12;
    st_Riff.m_uiSize += f_uiGetMarkerInfoSize(true);
    if (st_Riff.m_uiSize & 1)
        st_Riff.m_uiSize++;
    st_Riff.m_uiType = SND_C_WaveId;
    ro_Flow.fv_uiWrite(&st_Riff, sizeof(st_Riff), 1);
    st_Chunk.m_uiId = SND_C_FormatId;
    st_Chunk.m_uiSize = m_uiFormatSize;
    ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
    ro_Flow.fv_uiWrite(m_p_stFormat, m_uiFormatSize, 1);
    if (m_pvData)
    {
        st_Chunk.m_uiId = SND_C_DataId;
        st_Chunk.m_uiSize = m_uiSize;
        ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
        ro_Flow.fv_uiWrite(m_pvData, m_uiSize, 1);
        if (st_Chunk.m_uiSize & 1)
            ro_Flow.fv_uiWrite(&st_Chunk, 1, 1);
    }
    else
    {
        st_Chunk.m_uiId = SND_C_DataPosId;
        st_Chunk.m_uiSize = 8;
        ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
        ro_Flow.fv_uiWrite(&m_uiSize, sizeof(m_uiSize), 1);
        ro_Flow.fv_uiWrite(&m_uiDataPos, sizeof(m_uiDataPos), 1);
    }
    if (m_p_stMpegInfo)
    {
        st_Chunk.m_uiId = SND_C_MpegId;
        st_Chunk.m_uiSize = sizeof(tdstMpegInfo);
        ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
        ro_Flow.fv_uiWrite(m_p_stMpegInfo, st_Chunk.m_uiSize, 1);
    }
    if (m_poCues)
        f_vWriteMarkerInfo(ro_Flow);
}

void usnd::CEdiWaveFile::f_vWriteMarkerInfo(CDestFlow &ro_Flow)
{
    if (m_poCues)
    {
        sChunk st_Chunk;
        unsigned int uiCue;

        st_Chunk.m_uiId = SND_C_CueId;
        st_Chunk.m_uiSize = m_iNbCues * sizeof(sCuePoint) + sizeof(m_iNbCues);
        ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
        ro_Flow.fv_uiWrite(&m_iNbCues, sizeof(m_iNbCues), 1);
        for (uiCue = 0; uiCue < (unsigned int)m_iNbCues; uiCue++)
            ro_Flow.fv_uiWrite(&m_poCues[uiCue].m_stPoint, sizeof(sCuePoint), 1);
        st_Chunk.m_uiSize = f_uiGetMarkerInfoSize(false);
        st_Chunk.m_uiId = SND_C_ListId;
        ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
        st_Chunk.m_uiId = SND_C_AdtlId;
        ro_Flow.fv_uiWrite(&st_Chunk.m_uiId, sizeof(st_Chunk.m_uiId), 1);
        for (uiCue = 0; uiCue < (unsigned int)m_iNbCues; uiCue++)
        {
            CCueDescriptor &ro_Cue = m_poCues[uiCue];

            if (ro_Cue.m_p_stText)
            {
                st_Chunk.m_uiSize = sizeof(sCueText);
                st_Chunk.m_uiId = SND_C_TextId;
                ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
                ro_Flow.fv_uiWrite(ro_Cue.m_p_stText, sizeof(sCueText), 1);
            }
        }
        for (uiCue = 0; uiCue < (unsigned int)m_iNbCues; uiCue++)
        {
            CCueDescriptor &ro_Cue = m_poCues[uiCue];

            st_Chunk.m_uiSize = ro_Cue.m_strName.length() + 5;
            st_Chunk.m_uiId = SND_C_LabelId;
            ro_Flow.fv_uiWrite(&st_Chunk, sizeof(st_Chunk), 1);
            st_Chunk.m_uiId = uiCue + 1;
            ro_Flow.fv_uiWrite(&st_Chunk.m_uiId, sizeof(st_Chunk.m_uiId), 1);
            ro_Flow.fv_uiWrite(ro_Cue.m_strName.c_str(), ro_Cue.m_strName.length() + 1, 1);
            if (st_Chunk.m_uiSize & 1)
                ro_Flow.fv_uiWrite(&st_Chunk, 1, 1);
        }
    }
}

unsigned int usnd::CEdiWaveFile::f_uiGetMarkerInfoSize(bool bWithCues)
{
    if (!m_poCues)
        return 0;

    unsigned int uiSize = 0;
    unsigned int uiCue;

    if (bWithCues)
        uiSize = m_iNbCues * sizeof(sCuePoint) + 20;
    uiSize += 4;
    for (uiCue = 0; uiCue < (unsigned int)m_iNbCues; uiCue++)
    {
        if (m_poCues[uiCue].m_p_stText)
            uiSize += sizeof(sChunk) + sizeof(sCueText);
    }
    for (uiCue = 0; uiCue < (unsigned int)m_iNbCues; uiCue++)
    {
        uiSize += 12;
        uiSize += m_poCues[uiCue].m_strName.length() + 1;
        if (uiSize & 1)
            uiSize++;
    }
    return uiSize;
}
