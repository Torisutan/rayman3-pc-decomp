#ifndef __MOR_H__
#define __MOR_H__

#include "MOR/specif/dupobjmp.h"
#include "MOR/specif/morph.h"

#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;
struct PO_tdstPhysicalObject_;

typedef struct { float x, y, z, w; } MOR_tdstUnalignedVector4;

#define R3_MOR_H

ACP_tdxIndex MOR_fn_xPrepareMorph(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, short* _axEndIndexInObjectTable, unsigned char _ucNbTarget, int _iNbMillisecond, float* _axStart, float* _axEnd, unsigned char _ucMorphType, short _xChannelIndex);
void MOR_fn_vDeleteGeometricObject(struct GEO_tdstGeometricObject_** p_hObj);
void MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_* _pPhysicalObject);
ACP_tdxBool MOR_fn_bIsChannelMorphed(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);
ACP_tdxBool MOR_fn_bRemoveMorphedObjectFromHierarchy(struct HIE_tdstSuperObject_* hSuperObject, struct PO_tdstPhysicalObject_* p_stPhysicalObjectToRemove, struct PO_tdstPhysicalObject_* p_stPhysicalObjectToPut);
struct PO_tdstPhysicalObject_* MOR_fn_hGetMorphedObject(ACP_tdxIndex _xIndex);
void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex);
void MOR_fn_vRemoveAllMorphedObjects(void);
ACP_tdxHandleOfObject MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_* hObject1);
ACP_tdxIndex MOR_fn_xMorphing(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, short* _xEndIndexInObjectTable, unsigned char _ucNbTargets, float* _xRatio, short _xChannelIndex, unsigned char _ucMorphType);
ACP_tdxIndex MOR_fn_xStopMorph(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xChannelIndex);

#endif
