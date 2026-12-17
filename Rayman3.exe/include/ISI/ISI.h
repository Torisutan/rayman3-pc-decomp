#ifndef __ISI_ISI_H__
#define __ISI_ISI_H__

struct ISI_tdstColor_ {
    short xRed;
    short xGreen;
    short xBlue;
    short xAlpha;
};

struct ISI_tdstISI_ {
    short xNbISILOD;
    struct ISI_tdstISILOD_* d_stISILOD;
};

extern struct ISI_tdstColor_* g_p_stRawRLIsForThisObject;

unsigned char IPT_fn_ucGetFirstValidJoystick(void);
struct ISI_tdstColor_* ISI_fn_dGetVertexRLI(void* _hISI);
struct ISI_tdstColor_* ISI_fn_dGetVertexRLILOD(void* _hISI, short _xNumISILOD);
int ISI_fn_dGetVertexRLILODLightMapU(void* _hISI, short _xNumISILOD);
void ISI_fn_vFreeISI(void* _hISI);
short ISI_fn_xGetNbVertexRLILOD(void* _hISI, short _xNumISILOD);

#endif
