#ifndef __MOR_SPECIF_MORPH_H__
#define __MOR_SPECIF_MORPH_H__

#include "acp_base.h"
#include "HDL.h"
#include "MTH/MTH3d.h"

struct GEO_tdstGeometricObject_;
struct GEO_tdstVisualSet_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;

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

struct tdstObjectsTableElement_ {
    struct MTH3D_tdstVector_* p_stCustomZoom;
    struct PO_tdstPhysicalObject_* h_Target;
    unsigned int uwChannelNumber;
    unsigned short wTypeOfTarget;
    unsigned char ucPhoneme;
    unsigned char ucIntensity;
    unsigned char ucExpression;
};

void GLI_vSetObjectDeformed(struct GEO_tdstGeometricObject_* pObj);
void GEO_fn_vMorphAddInMainLoop(void);
int GLI_fn_vInitGeometricObjectFromArray(struct GEO_tdstGeometricObject_* pObj, int a, int b);
extern int GLI_lGetVisualSetNumbertOfLOD(struct GEO_tdstVisualSet_* p_stVisualSet);
extern struct GEO_tdstVisualSet_* GLI_p_stCreateTMPVisualSet(int lNbLOD);
ACP_tdxBool MOR_fn_bIsChannelMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);
unsigned char MOR_fn_bIsCharacterMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject);
ACP_tdxBool MOR_fn_bRemoveMorphedObjectFromHierarchy(struct HIE_tdstSuperObject_* hSuperObject, struct PO_tdstPhysicalObject_* p_stPhysicalObjectToRemove, struct PO_tdstPhysicalObject_* p_stPhysicalObjectToPut);
struct PO_tdstPhysicalObject_* MOR_fn_hGetMorphedObject(ACP_tdxIndex _xIndex);
void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex);
void MOR_fn_vMorphTo(struct MOR_stMorphStruct_* mp);
void MOR_fn_vMorphTo2(struct MOR_stMorphStruct_* mp);
void MOR_fn_vRemoveAllMorphedObjects(void);
void MOR_fn_vRemoveMorph2(struct HIE_tdstSuperObject_* hSuperObject);
void MOR_fn_vTerminateMorphsForThisFrame(void);
ACP_tdxHandleOfObject MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_* hObject1);
short MOR_fn_xGetMorphTaskIndex(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xChannelIndex);
ACP_tdxIndex MOR_fn_xMorphing(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, short* _xEndIndexInObjectTable, unsigned char _ucNbTargets, float* _xRatio, short _xChannelIndex, unsigned char _ucMorphType);
short MOR_fn_xMorphing2(struct HIE_tdstSuperObject_* _hActorSuperObject, short _xStartIndexInObjectTable, short* _xEndIndexInObjectTable, unsigned char _ucNbTargets, float* _xRatio, short _xChannelIndex, unsigned char _ucMorphType);
ACP_tdxIndex MOR_fn_xStopMorph(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);
void fn_vLastDeinitMorphTaskList(void);

#endif
