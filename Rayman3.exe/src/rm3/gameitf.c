#include "AI.h"
#include "GEO.h"
#include "RM3.h"

#define g_hWnd (&g_hWnd_storage)
typedef long	HINSTANCE;
extern HINSTANCE GAM_PC_g_hInstance;
typedef void *	HANDLE;
HANDLE g_hWnd_storage = (HANDLE)-1;

short fn_hGetGLDDevice(unsigned long _ulValue)
{
    return g_h_AllCm_MainDisplayDevice;
}

void fn_vInitSoundStruct(unsigned long *p_aContext)
{
    p_aContext[0] = (unsigned long)(GAM_PC_g_hInstance);
    p_aContext[1] = (unsigned long)(*g_hWnd);
    p_aContext[2] = 0;
}
