#ifndef __GLI_SPECIF_PC_DRAWBUF_H__
#define __GLI_SPECIF_PC_DRAWBUF_H__

#include "GLI/Specif/d3d8.h"

typedef struct GLI_tdstElementBuffers_ {
    unsigned long ulUnknown00;
    unsigned long ulUnknown04;
    IDirect3DVertexBuffer8* p_stVertexBuffer;
    void* p_vUnknown0C;
    IDirect3DVertexBuffer8* a5_p_stUVBuffer[5];
    unsigned long ulNbPoints;
    unsigned long ulVertexSize;
    unsigned long ulFVF;
    IDirect3DIndexBuffer8* p_stIndexBuffer;
    unsigned long ulFirstVertex;
    unsigned long ulFirstPoint;
    long lUnknown3C;
    short a_xIndex[1];
} GLI_tdstElementBuffers;

#endif
