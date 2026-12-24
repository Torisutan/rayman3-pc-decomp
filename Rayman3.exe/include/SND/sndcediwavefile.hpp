#ifndef SND_SNDCEDIWAVEFILE_HPP
#define SND_SNDCEDIWAVEFILE_HPP

#include <windows.h>
#include <mmreg.h>
#include "SND/sndflow.hpp"
#include "SND/sstring.hpp"

namespace usnd
{

class CUnknownEdi0
{
public:
    SND_M_UsndNewDelete
    CUnknownEdi0(void);
    virtual ~CUnknownEdi0();
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad) = 0;
    virtual bool fv_bRead(const sstring &ro_Name, bool bLoad) = 0;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow) = 0;
    unsigned int m_uiDataPos;
    unsigned int m_uiSize;
    int          m_iNbCues;
};

struct tdstMpegInfo
{
    unsigned int m_uiOffset;
    unsigned int m_uiNbSamples;
};

class CEdiWaveFile : public CUnknownEdi0
{
public:

    struct sCuePoint
    {
        unsigned int m_uiId;
        unsigned int m_uiPosition;
        unsigned int m_uiChunk;
        unsigned int m_uiChunkStart;
        unsigned int m_uiBlockStart;
        unsigned int m_uiSampleOffset;
    };

    struct sCueText
    {
        unsigned int   m_uiCueId;
        unsigned int   m_uiNbSamples;
        unsigned int   m_uiPurpose;
        unsigned short m_uwCountry;
        unsigned short m_uwLanguage;
        unsigned short m_uwDialect;
        unsigned short m_uwCodePage;
    };
    class CCueDescriptor
    {
    public:
        CCueDescriptor(void);
        ~CCueDescriptor();
        void *operator new[](size_t ui_Size) { return usnd_malloc(ui_Size); }
        void operator delete[](void *pv_Ptr) { usnd_free(pv_Ptr); }
        sstring   m_strName;
        sCuePoint m_stPoint;
        sCueText *m_p_stText;
    };
    CEdiWaveFile(void);
    virtual ~CEdiWaveFile();
    virtual bool fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad);
    virtual bool fv_bRead(const sstring &ro_Name, bool bLoad);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual bool fv_bUnknown10(CSrcFlow &ro_Flow) = 0;
    virtual void fv_vUnknown14(void) = 0;
    void f_vReinit(void);
    unsigned int f_uiReadPaddingBytes(CSrcFlow &ro_Flow);
    void f_vWriteMarkerInfo(CDestFlow &ro_Flow);
    unsigned int f_uiGetMarkerInfoSize(bool bWithCues);
    unsigned int    m_uiFormatSize;
    void           *m_pvData;
    smultimap<unsigned int, sstring, less<unsigned int> > m_oMarkers;
    CCueDescriptor *m_poCues;
    tdstMpegInfo   *m_p_stMpegInfo;
    WAVEFORMATEX   *m_p_stFormat;
};
}

#endif
