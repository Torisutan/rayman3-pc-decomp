#include <stddef.h>
void          *GLI_PC_g_hOverlaySemaphore = NULL;
unsigned short VIG_g_hGLDDevice = 0;
unsigned short VIG_g_hGLDViewport = 0;

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle)
{
    VIG_g_hGLDDevice   = p_uArg1;
    VIG_g_hGLDViewport = p_uArg2;
    GLI_PC_g_hOverlaySemaphore = h_pGdiHandle;
}
