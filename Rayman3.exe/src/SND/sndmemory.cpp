#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SND/smap.hpp"

extern "C" void *HMU_fn_pvSndMalloc(unsigned long ulSize);
extern "C" void HMU_fn_vSndFree(void **p_pvPtr);
extern "C" void *FUN_0049b2a0(void *pvPtr, unsigned int uiSize);

void FUN_0040df30(const char *czMessage, const char *czFile, int iLine)
{
    char cz_Title[512];

    sprintf(cz_Title, "Error detected in file %s at line %d\r\n", czFile, iLine);
    MessageBox(NULL, cz_Title, czMessage, MB_OKCANCEL);
}

extern "C" void *usnd_memcpy(void *pv_Dest, const void *pv_Src, unsigned int uiSize)
{
    return memcpy(pv_Dest, pv_Src, uiSize);
}

extern "C" void *usnd_memset(void *pv_Dest, int iValue, unsigned int uiSize)
{
    return memset(pv_Dest, iValue & 0xFF, uiSize);
}

extern "C" int usnd_memcmp(const void *pv_A, const void *pv_B, unsigned int uiSize)
{
    return memcmp(pv_A, pv_B, uiSize);
}

extern "C" void *FUN_0040e000(void *pv_Dest, const void *pv_Src, unsigned int uiSize)
{
    return memmove(pv_Dest, pv_Src, uiSize);
}

extern "C" void *usnd_malloc(unsigned int uiSize)
{
    return HMU_fn_pvSndMalloc(uiSize);
}

extern "C" void usnd_free(void *pvPtr)
{
    HMU_fn_vSndFree(&pvPtr);
}

extern "C" void *FUN_0040e030(void *pvPtr, unsigned int uiSize)
{
    return FUN_0049b2a0(pvPtr, uiSize);
}
