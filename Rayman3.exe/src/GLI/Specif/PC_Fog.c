#include "GLI.h"

void __cdecl GLI_vFogOff(void)
{

    GLI_BIG_GLOBALS->p_stLastComputedFog = 0;

    GLI_BIG_GLOBALS->p_stActiveFog = 0;

    GLI_BIG_GLOBALS->xFogIsOn = 0;
}
