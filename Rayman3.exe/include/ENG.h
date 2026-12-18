#ifndef __ENG_H__
#define __ENG_H__

struct _sceDmaTag {
    unsigned short qwc;
    unsigned char mark;
    unsigned char id;
    struct _sceDmaTag* next;
    unsigned int p[2];
};

struct _stCriticalSection {
    int Sid;
    int OwnerThreadId;
    int ReentrancyCount;
};

struct tagGLArrayInfo {
    int size;
    unsigned int type;
    int stride;
    int pointer;
};

struct tagGLlistdatas {
    struct tagGLlistdatas* pNext;
    int apData[3];
};

struct tagListNodeSingle {
    unsigned int nIndex;
    struct tagListData* pData;
};

struct tagGLlistpool {
    unsigned int nFreeIndex;
    struct tagListNodeSingle aSingleIndex[64];
    struct tagListNode* pFirstNode;
    struct tagListNode* pLastNode;
};

struct tagGLtexblock {
    unsigned int nTexID : 10;
    int nStart : 11;
    int nLength : 11;
};

struct tagGLtexindex {
    unsigned int nTexID : 10;
    int nStart : 11;
};

struct tagGLtexname {
    unsigned char bAllocated;
    unsigned char bResident;
    float fPrioritize;
    unsigned int eDimension;
    int iTexBlock;
    struct tag_GLtexture* pTex1D;
    struct tag_GLtexture* pTex2D;
    struct tag_GLtexture* pTexCube;
};

struct tagListNode {
    struct tagListNode* pNext;
    unsigned int nIndex;
    int iSize;
    int apData[1];
};

struct tag_GLlight {
    float vAmbient[4];
    float vDiffuse[4];
    float vSpecular[4];
    float vPosition[4];
    float vDirection[4];
    float fSpotExponent;
    float fSpotCutoff;
    float fCosCutoff;
    float fConstantAttenuation;
    float fLinearAttenuation;
    float fQuadraticAttenuation;
};

struct tag_GLmaterial {
    float vAmbient[4];
    float vDiffuse[4];
    float vSpecular[4];
    float vEmission[4];
    float fShininess;
    float fAmbientIndex;
    float fDiffuseIndex;
    float fSpecularIndex;
};

struct tag_GLtexture {
    float vTexBorderColor[4];
    unsigned int eDimension;
    unsigned int eTexFilterMin;
    unsigned int eTexFilterMag;
    unsigned int eTexWrapS;
    unsigned int eTexWrapT;
    int Image[7];
    int iClutOffset;
    int iClutSize;
    int clut;
    unsigned char bClutUserMaintain;
};

struct tag_GLtexture_image {
    unsigned int target;
    int inputComponents;
    int width;
    int height;
    unsigned int format;
    int pixels;
    int pixelsAux;
    int cbPixels;
    int cbPixelsAux;
    unsigned char pixelsChanged;
    unsigned char bConverted;
    unsigned char bUserMaintain;
    unsigned int uiSpan;
};

struct tag_GLtexture_set {
    float vTexEnvColor[4];
    unsigned int eTexEnvMode;
    unsigned int nTexGenBits;
    unsigned short nTexGenModeS;
    unsigned short nTexGenModeT;
    unsigned short nTexGenModeR;
    unsigned short nTexGenModeQ;
    float vTexGenCoeffS[4];
    float vTexGenCoeffT[4];
    float vTexGenCoeffR[4];
    float vTexGenCoeffQ[4];
};

struct tagstVIFCode {
    unsigned short IMMEDIATE;
    unsigned char NUM;
    unsigned char CMD;
};

struct tdstGliCaps_ {
    unsigned int ulSize;
    unsigned int ulDriverCaps;
    unsigned int ulTextureCaps;
    unsigned int ulSurfaceCaps;
    unsigned int ulMemoryCaps;
    unsigned int ulTextureMaxSize;
    unsigned int ulTotalTextureMemory;
    unsigned int ulTotalVideoMemory;
    unsigned int ulTotalAGPMemory;
    unsigned int ulTexturePerChannelMemory[4];
    unsigned char ucPrimarySurfacePixelFormat;
    float fRefreshRate;
};

#define R3_ENG_H

#endif
