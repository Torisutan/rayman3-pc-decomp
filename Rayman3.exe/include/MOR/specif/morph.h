#ifndef __MOR_SPECIF_MORPH_H__
#define __MOR_SPECIF_MORPH_H__

#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;

typedef struct { float x, y, z, w; } MOR_tdstUnalignedVector4;

struct MOR_stMorphObject_ {
    struct GEO_tdstGeometricObject_* hBaseObject;
    unsigned int ulNbVectors;
    struct MOR_stMorphVector_* d_stMorphVector;
};

struct MOR_stMorphVector_ {
    short xVertexIndex;
    struct MTH3D_tdstVector_ stDeformationVector;
};

void GLI_vSetObjectDeformed(struct GEO_tdstGeometricObject_* pObj);
void GEO_fn_vMorphAddInMainLoop(void);
int GLI_fn_vInitGeometricObjectFromArray(struct GEO_tdstGeometricObject_* pObj, int a, int b);
unsigned char MOR_fn_bIsCharacterMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject);
void MOR_fn_vMorphTo(struct MOR_stMorphStruct_* mp);
void MOR_fn_vMorphTo2(struct MOR_stMorphStruct_* mp);
void MOR_fn_vRemoveMorph2(struct HIE_tdstSuperObject_* hSuperObject);
void MOR_fn_vTerminateMorphsForThisFrame(void);
short MOR_fn_xGetMorphTaskIndex(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xChannelIndex);
short MOR_fn_xMorphing2(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xStartIndexInObjectTable, short* _xEndIndexInObjectTable, unsigned char _ucNbTargets, float* _xRatio, short _xChannelIndex, unsigned char _ucMorphType);
void fn_vLastDeinitMorphTaskList(void);

#endif
