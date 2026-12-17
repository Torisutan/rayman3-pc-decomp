#ifndef __HMU_SCR_HMU_MEM_H__
#define __HMU_SCR_HMU_MEM_H__

extern void* HMU_g_p_vSndDirectSoundAlloc[1000];
extern unsigned int HMU_g_ulLastSndDirectAlloc;

void* HMU_fn_pvSndMalloc(unsigned int u32Size);
void HMU_fn_vFree(void** p_vPointer, unsigned char bTempMalloc);
void HMU_fn_vSndFree(void** p_vPointer);

#endif
