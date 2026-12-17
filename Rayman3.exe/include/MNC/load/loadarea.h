#ifndef __MNC_LOAD_LOADAREA_H__
#define __MNC_LOAD_LOADAREA_H__

typedef void* (*MNC_tfnAllocator_)(unsigned int);

extern char* g_a_pcAreaBasePointers[250];
extern char* g_a_pcEndOfArea[250];

unsigned char MNC_fn_bGetPointerInfo(void* _pvAddress, int* _piAreaId, int* _piOffset);
char* MNC_fn_pcLoadArea(char* _szAreaName, unsigned int _u32AreaId);
char* MNC_fn_pcLoadAreaWithAllocator(char* _szAreaName, unsigned int _u32AreaId, MNC_tfnAllocator_ _pfnAllocator);
void MNC_fn_pcUnLoadArea(unsigned int _u32AreaId);
void* MNC_fn_pvDefaultAllocator(unsigned int u32Size);
unsigned int MNC_fn_ulGetAreaChecksum(void);
void MNC_fn_vDefaultDeallocator(void* pvPointer);
void MNC_fn_vUnLoadAreaWithDeallocator(unsigned int _u32AreaId, void (*_fn_vDeallocator)(void*));

#endif
