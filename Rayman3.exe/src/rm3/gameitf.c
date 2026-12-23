#include "AI.h"
#include "GEO.h"
#include "RM3.h"

typedef void *	HANDLE;
HANDLE DAT_0077d4c8;

#define g_hWnd (&g_hWnd_storage)
typedef long	HINSTANCE;
extern HINSTANCE GAM_PC_g_hInstance;
HANDLE g_hWnd_storage = (HANDLE)-1;

short fn_hGetGLDDevice(unsigned long _ulValue)
{
    return g_h_AllCm_MainDisplayDevice;
}

HANDLE FUN_00401280(void)
{
    return DAT_0077d4c8;
}

void fn_vInitSoundStruct(unsigned long *p_aContext)
{
    p_aContext[0] = (unsigned long)(GAM_PC_g_hInstance);
    p_aContext[1] = (unsigned long)(*g_hWnd);
    p_aContext[2] = 0;
}
