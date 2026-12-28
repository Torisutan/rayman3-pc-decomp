#ifndef __GLI_SPECIF_PC_DRAWBUF_H__
#define __GLI_SPECIF_PC_DRAWBUF_H__

#include "GLI/Specif/d3d8.h"
#include "HDL.h"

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

struct GEO_tdstGeometricObject_;

extern ACP_tdxHandleOfObject *DAT_005f5e74;
extern long DAT_005f5e78;
extern void **DAT_005f5e7c;
extern unsigned char *DAT_005f5e8c;
extern char *DAT_007eeee0;
extern long DAT_007eeeec;
extern ACP_tdxHandleOfObject *DAT_007efbbc;
extern void *DAT_007e7d70[2];
extern IDirect3DVertexBuffer8 *DAT_007e7d78[2];
extern IDirect3DVertexBuffer8 *GLI_g_a2_p_stVertexBuffers[][2];
extern char GLI_g_cCurrentVertexBuffers;
extern long GLI_g_lNbVertexBuffers;
extern float DAT_007eb220[512];
extern unsigned char DAT_007d7c58;

long FUN_00488f80(ACP_tdxHandleOfObject hObject, short xElement);
long FUN_00488210(ACP_tdxHandleOfObject hObject, void* p_vUnknown1, void* p_vUnknown2, void* p_vUnknown3);
long FUN_004891c0(ACP_tdxHandleOfObject hObject, void *hRLI);
void GLI_DRV_vFreeVertexBuffersForElementsInObject(ACP_tdxHandleOfObject hObject, long lDrawMask);
void GLI_vApplyChangesToObjectVertices(ACP_tdxHandleOfObject hObject, unsigned char bWithShadow);
void FUN_00489b50(struct GEO_tdstGeometricObject_ *p_stObj);
void FUN_00489e80(IDirect3DVertexBuffer8 *p_stVertexBuffer);

#endif
