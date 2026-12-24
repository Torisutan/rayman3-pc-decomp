#include <string.h>
#include "GLI.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/DispMode.h"

BOOL                     DAT_0063be48;
BOOL                     DAT_0063be4c;
GLI_tdstDeviceCaps       DAT_007e5aa0;
extern IDirect3D8       *GLI_g_p_stD3D;
extern unsigned long     DAT_007edd60;

void FUN_00470b60(unsigned long ulMask, BOOL bSet);
BOOL FUN_00491510(D3DCAPS8 *p_stCaps);
BOOL FUN_00499fe0(D3DCAPS8 *p_stCaps);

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
    GLI_g_p_stD3D->lpVtbl->GetDeviceCaps(GLI_g_p_stD3D, DAT_007edd60, D3DDEVTYPE_HAL, &stCaps);
    DAT_007e5aa0.ulMaxStreams = stCaps.MaxStreams;
    if (stCaps.TextureCaps & D3DPTEXTURECAPS_PERSPECTIVE)
        DAT_007e5aa0.ulTextureFlags |= 4;
    if (!FUN_00491510(&stCaps))
        FUN_00470b60(2, FALSE);
    if (!FUN_00496a90(&stCaps))
        FUN_00470b60(1, FALSE);
    FUN_00499fe0(&stCaps);
    return 0;
}
