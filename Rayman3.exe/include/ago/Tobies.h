#ifndef __AGO_TOBIES_H__
#define __AGO_TOBIES_H__

struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

struct _Toby_ {
    unsigned int NbAllocatedSegments;
    unsigned int NbActualSegments;
    float fTransparency;
    struct _Toby_Part_* pSegments;
};

struct _TobyContainer_ {
    struct _Toby_ pTobies[5];
};

struct _Toby_Part_ {
    float pStart[4];
    float pEnd[4];
};

extern float AGO2_g_pfCosTable[512];
extern struct GLI_tdstMaterial_* AGO_g_TobyMaterial;
extern struct _TobyContainer_* Toby_g_Container;
extern unsigned char bIsInitAllDone;

void AGO2_vReInit(void);
void Toby_AddSegment(unsigned int IDNumber, struct MTH3D_tdstVector_* pPos1, struct MTH3D_tdstVector_* pPos2);
void Toby_Allocate(unsigned int IDNumber, unsigned int NumberOfSegments);
void Toby_Destroy(unsigned int IDNumber);
void Toby_SetMaterial(void* unused, struct GLI_tdstMaterial_* hVisualMaterial);
void Toby_SetTransparency(unsigned int IDNumber, float fAlphaValue);

#endif
