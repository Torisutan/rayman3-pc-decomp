#include "GLI.h"
#include "TEX.H"

#include <stddef.h>
#include "GLI/Specif/PC_DllInterface.h"

void GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucCurrentChannel);

void FUN_00470ed0(struct GLI_tdstTexture_ *p_stTexture)
{
    GLI_BIG_GLOBALS->p_stUnknown_5A58C = p_stTexture;
}

void GLI_vSignalCurrentMemoryChannel(unsigned char ucChannel)
{
    GLI_TEX_vSignalCurrentMemoryChannel(ucChannel);
}

void __cdecl GLI_fn_vDrawMirror(int bDetected)
{
    GLI_BIG_GLOBALS->lAMirrorIsDetected = (bDetected != 0) ? 3 : 0;
}

void FUN_00470f20(void)
{
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
}
