#ifndef __AGO_AGO2_MEM_H__
#define __AGO_AGO2_MEM_H__

struct MTH3D_tdstVector_;

struct AGO2_MEM_FreeZone_ {

    union {
        int pStart;
        char cStart;
    };
    int pEnd;
    unsigned int Size;
};

struct AGO2_MEM_HandleDescriptors_ {
    unsigned int Handle;
    unsigned int Size;
    int Pointer;
    unsigned int Shrinked;
};

extern unsigned int g_AGO2_MEM_CurrentHandle;
extern struct AGO2_MEM_FreeZone_ g_AGO2_MEM_FreeZones[1000];
extern struct AGO2_MEM_HandleDescriptors_ g_AGO2_MEM_HandleDescriptors[5000];
extern unsigned int g_AGO2_MEM_NbOfAllocatedBlocs;
extern unsigned int g_AGO2_MEM_NumberOfFreeZones;

void AGO2_MEM_FreeFromHandle(unsigned int Handle);
char* AGO2_MEM_GetPointerFromHandle(unsigned int Handle);
void AGO2_MEM_Init(void);
void AGO2_MEM_Shrink(void);
void AGO_GetMainCharacterPosition(struct MTH3D_tdstVector_* pPos);

#endif
