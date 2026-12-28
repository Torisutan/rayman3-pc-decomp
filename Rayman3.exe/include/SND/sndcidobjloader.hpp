#ifndef SND_SNDCIDOBJLOADER_HPP
#define SND_SNDCIDOBJLOADER_HPP

#include "SND/slist.hpp"
#include "SND/sndresdata.hpp"
#include "SND/sndcclassinfo.hpp"

namespace usnd
{

class CUnknownRef0
{
public:
    CUnknownRef0(void);
    CUnknownRef0(const CUnknownRef0 &ro_Refs);
    ~CUnknownRef0();
    void FUN_00419000(void);
    void f_vReadFromFlow(CSrcFlow &ro_Flow);
    struct sUnknownRef1
    {
        unsigned int m_uiUnknown0;
        unsigned int m_uiNbIds;
        unsigned int m_uiFirstId;
    };
    unsigned int  m_uiNbCommonIds;
    unsigned int  m_uiNbGroups;
    sUnknownRef1 *m_d_stGroups;
    CUUID        *m_d_oIds;
};

class CIdObjInfo
{
public:
    CIdObjInfo(void);
    CIdObjInfo(const CIdObjInfo &ro_Info);
    const char *f_czGetFilename(void) const { return m_strFileName.c_str(); }
    const char *f_czGetClassName(void) const { return m_strClassName.c_str(); }
    void f_vSetFileName(const char *cz_FileName) { m_strFileName = cz_FileName; }
    void f_vReadFromFlow(CSrcFlow &ro_Flow);
    static unsigned int ms_uiLoadedVersion;
    CUUID        m_oId;
    unsigned int m_uiOffset;
    bool         m_bPreload;
    bool         m_bUnknownD;
    unsigned int m_uiSize;
    CUnknownRef0 m_oRefs;
    sstring      m_strClassName;
    sstring      m_strFileName;
};

template <class T, int I_NodeSize> class CIndexAllocator
{
public:
    class CAllocBlock
    {
    public:
        SND_M_UsndNewDelete
        CAllocBlock(unsigned int uiNbNodes, CAllocBlock *po_Next) : m_poNextBlock(po_Next), m_uiBufferSize(uiNbNodes * I_NodeSize)
        {
            m_pcBuffer = (char *)salloc::allocate(m_uiBufferSize);
            m_pcBufferPos = m_pcBuffer;
        }
        char *_Charalloc(unsigned int uiSize)
        {
            char *pc_Mem = m_pcBufferPos;

            m_pcBufferPos += uiSize;
            return pc_Mem;
        }
        ~CAllocBlock()
        {
            salloc::deallocate(m_pcBuffer, m_uiBufferSize);
            if (m_poNextBlock != NULL)
                delete m_poNextBlock;
        }
        CAllocBlock *m_poNextBlock;
        unsigned int m_uiBufferSize;
        char        *m_pcBuffer;
        char        *m_pcBufferPos;
    };

    CIndexAllocator(void) : m_poAllocBlocks(NULL), m_uiNbAllocs(0) {}
    CIndexAllocator(const CIndexAllocator<T, I_NodeSize> &ro_Alloc) : m_poAllocBlocks(NULL), m_uiNbAllocs(0) {}
    ~CIndexAllocator() { f_vClearAllBlocks(); }
    void *_Charalloc(unsigned int uiSize)
    {
        char *pc_Node;

        if (m_uiNbAllocs == 0)
            pc_Node = m_cRootNodeBuffer;
        else
        {
            pc_Node = m_poAllocBlocks->_Charalloc(uiSize);
        }
        m_uiNbAllocs++;
        return pc_Node;
    }
    void deallocate(void *pvPtr, unsigned int uiCount) { m_uiNbAllocs--; }
    void f_vSetNewBlock(unsigned int uiNbNodes)
    {
        m_poAllocBlocks = new CAllocBlock(uiNbNodes, m_poAllocBlocks);
    }
    void f_vClearAllBlocks(void)
    {
        if (m_poAllocBlocks != NULL)
            delete m_poAllocBlocks;
        m_poAllocBlocks = NULL;
    }
    CAllocBlock *m_poAllocBlocks;
    char         m_cRootNodeBuffer[I_NodeSize];
    unsigned int m_uiNbAllocs;
};

typedef smap<CUUID, CIdObjInfo, less<CUUID>, CIndexAllocator<CIdObjInfo, 68> > CIdObjIndex;
typedef smap<CUUID, CIdObj *, less<CUUID>, sallocator<CIdObj *> > CIdObjCache;

class CIdObjLoader
{
public:
    CIdObjLoader(void);
    ~CIdObjLoader();
    virtual CIdObj *f_poLoadIdObj(const CUUID &ro_Id);
    virtual bool f_bLoadBank(const char *cz_FileName);
    void f_vPreloadObjects(CUUID *d_oIds, unsigned int ui_Count);
    CIdObjInfo *f_poUnknownGetInfo(const CUUID &ro_Id);
    void f_vClearIndex(void);
    void fv_FlushCache(void);
    CIdObjIndex m_oIndex;
    CSrcFlow   *m_poFlow;
    CIdObjCache m_oIdObjsCache;
};

extern CIdObjLoader DAT_005d0818;
}

#endif
