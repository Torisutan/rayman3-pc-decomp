#ifndef SND_SNDSAMPLEDATA_HPP
#define SND_SNDSAMPLEDATA_HPP

#include "SND/maplay.hpp"
#include "SND/sndflow.hpp"

namespace usnd
{

struct sUnknownWav0
{
    sUnknownWav0(void) : m_iUnknown0(0), m_uiNbChannels(0), m_uiFrequency(0), m_ucNbBits(0), m_uwNbBlockBytes(0) {}
    sUnknownWav0(int iFormat, unsigned char ucNbChannels, unsigned int uiFrequency, unsigned char ucNbBits, unsigned short uwNbBlockBytes)
        : m_iUnknown0(iFormat), m_uiNbChannels(ucNbChannels), m_uiFrequency(uiFrequency), m_ucNbBits(ucNbBits), m_uwNbBlockBytes(uwNbBlockBytes) {}
    static const int ms_iUnknown1;
    int            m_iUnknown0;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

struct sUnknownSmp0
{
    void                   *m_pvData;
    unsigned int            m_uiNbSamples;
    unsigned int f_uiGet(void) { return m_uiNbSamples; }
    sUnknownSmp0(void) {}
    sUnknownSmp0(void *pv_Data, const sUnknownWav0 &ro_Format, unsigned int uiNbSamples)
        : m_pvData(pv_Data), m_uiNbSamples(uiNbSamples), m_p_stFormat(&ro_Format) {}
    const sUnknownWav0 *m_p_stFormat;
};

class CUnknownSmp0
{
public:
    virtual void fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End) = 0;
};

class CUnknownSmp1
{
public:
    void f_vConnect(CUnknownSmp0 *po_Source) { fv_vUnknown0(po_Source, 0, 0); }
    virtual void fv_vUnknown0(CUnknownSmp0 *po_Source, unsigned int uiUnknown, int iUnknown) = 0;
};

class CUnknownSmp3 : public CUnknownSmp0, public CUnknownSmp1
{
public:
    CUnknownSmp3(const sUnknownWav0 &ro_Format, unsigned int uiNbSamples, unsigned int uiNbBlocks);
    ~CUnknownSmp3();
    virtual void fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vUnknown0(CUnknownSmp0 *po_Source, unsigned int uiUnknown, int iUnknown);
    void FUN_0042bdc0(sUnknownSmp0 &ro_Data, unsigned int uiSize);
    bool FUN_0042be40(void);
    unsigned int      m_uiUnknown8;
    unsigned int      m_uiNbSamples;
    unsigned int      m_uiNbBlocks;
    unsigned char    *m_p_ucBuffer;
    unsigned char    *m_p_ucEnd;
    unsigned char    *m_p_ucRead;
    unsigned char    *m_p_ucWrite;
    unsigned int      m_uiNbBytes;
    bool              m_bEnd;
    sUnknownWav0  m_oFormat;
    CUnknownSmp0 *m_poSource;
};

class CUnknownMpeg0
{
public:
    virtual ~CUnknownMpeg0() {}
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize) = 0;
};

class CUnknownMpeg1 : public CUnknownMpeg0
{
public:
    SND_M_UsndNewDelete
    CUnknownMpeg1(CSrcFlow *po_Flow);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize);
    CSrcFlow *m_poFlow;
};

class CUnknownMpeg2
{
public:
    SND_M_UsndNewDelete
    CUnknownMpeg2(void);
    ~CUnknownMpeg2();
    bool FUN_00433450(CUnknownMpeg0 *po_Reader, unsigned int uiUnknown);
    unsigned int FUN_004335d0(void *pv_Data, unsigned int uiNbChannels);
    void FUN_00433a40(void);
    bool              m_bOpen;
    int               m_iUnknown4;
    Crc16 *m_poCrc;
    SynthesisFilter *m_poFilter1;
    SynthesisFilter *m_poFilter2;
    Obuffer *m_poBuffer;
    LayerIII_Decoder *m_poLayer3;
    e_mode               m_iMode;
    unsigned int      m_uiLayer;
    Ibitstream *m_poStream;
    Header *m_poHeader;
    e_channels               m_iChannels;
    bool              m_bEnd;
    MPEG_Args  m_oArgs;
    MPEG_Args *m_poArgs;
};

class CUnknownMpeg3 : public CUnknownSmp0
{
public:
    SND_M_UsndNewDelete
    CUnknownMpeg3(CSrcFlow *po_Flow, const sUnknownWav0 &ro_Format, unsigned int uiNbSamples);
    virtual ~CUnknownMpeg3();
    virtual void fv_vGetData(sUnknownSmp0 &ro_Data, unsigned int uiUnknown, int *pi_End);
    CUnknownMpeg2 *m_poDecoder;
    CUnknownMpeg1 *m_poReader;
    unsigned int      m_uiNbSamples;
    unsigned int      m_uiPos;
};

void FUN_00433320(short *p_wDest, const float *p_fSource, unsigned int uiNb);
void FUN_00433390(short *p_wDest, const float *p_fSource, unsigned int uiNb);
}

inline bool Ibitstream::read(void *pv_Data, unsigned int uiSize, unsigned int *p_uiNbRead)
{
    if (!m_poReader)
        return false;
    *p_uiNbRead = m_poReader->fv_uiRead(pv_Data, uiSize);
    return *p_uiNbRead == uiSize;
}

#endif
