#include <string.h>
#include "GLI.h"
#include "GLI/Specif/d3d8.h"
#include "ENG.h"
#include "GLI/Specif/Init_Gli.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_HeatFx.h"
#include "GLI/Specif/PC_WaterEffect.h"

BOOL                     DAT_0063be48;
BOOL                     DAT_0063be4c;
struct tdstGliCaps_      GLI_g_stCaps;
extern IDirect3D8       *GLI_g_p_stD3D;
extern unsigned long     GLI_g_ulAdapter;

BOOL FUN_00496a90(D3DCAPS8 *p_stCaps)
{
    if (!DAT_0063be4c)
    {
        DAT_0063be48 = p_stCaps->TextureOpCaps & D3DTEXOPCAPS_DISABLE;
        DAT_0063be4c = TRUE;
    }
    return DAT_0063be48;
}

long FUN_00496ac0(void)
{
    D3DCAPS8 stCaps;

    memset(&stCaps, 0, sizeof(D3DCAPS8));
    GLI_g_p_stD3D->lpVtbl->GetDeviceCaps(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, &stCaps);
    GLI_g_stCaps.ulMaxStreams = stCaps.MaxStreams;
    if (stCaps.TextureCaps & D3DPTEXTURECAPS_PERSPECTIVE)
        GLI_g_stCaps.ulTextureCaps |= 4;
    if (!FUN_00491510(&stCaps))
        FUN_00470b60(2, FALSE);
    if (!FUN_00496a90(&stCaps))
        FUN_00470b60(1, FALSE);
    FUN_00499fe0(&stCaps);
    return 0;
}
