#ifndef __GLI_SPECIF_PC_DEVICE_H__
#define __GLI_SPECIF_PC_DEVICE_H__

#include "GLI/Specif/d3d8.h"
#include "HDL.h"

extern HWND GLI_g_hWindow;
extern IDirect3D8 *GLI_g_p_stD3D;
extern unsigned long GLI_g_ulAdapter;
extern unsigned long GLI_g_ulVertexShader;
extern unsigned char DAT_0063be50;
extern unsigned char DAT_007edd65;

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern char DAT_005bf694[];

void FUN_0046f6f0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);
void FUN_0046fd60(void);
void FUN_0046fe20(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor);
void FUN_0046fec0(long lParam1, long lParam2, long lParam3, long lParam4);
void FUN_0046fed0(void);
unsigned long FUN_004701c0(ACP_tdxHandleOfObject hObject);
void FUN_00470350(void);
void FUN_00470410(void);
void FUN_004704e0(char *p_szMode);
void FUN_00470570(char *p_szIdentifier);
void FUN_00470630(unsigned char ucValue);
void FUN_00470640(unsigned char ucValue);
void FUN_00470650(unsigned long ulAdapter);
void FUN_00470660(unsigned char ucValue);
unsigned char FUN_00470670(void);
BOOL FUN_004709b0(char *p_szName);
void FUN_00470ad0(void);
void FUN_00470ae0(void);
void GLI_vEnd2DSpritesWithUVs(void);
void FUN_00470b30(HRESULT hr);

#endif
