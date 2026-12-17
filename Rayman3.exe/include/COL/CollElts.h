#ifndef __COL_COLLELTS_H__
#define __COL_COLLELTS_H__

struct COL_tdstCollideObject_;
struct GMT_tdstGameMaterial_;

struct GMT_tdstGameMaterial_* COL_hGetGameMaterialOfIndexedAlignedBox(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfAlignedBox);
struct GMT_tdstGameMaterial_* COL_hGetGameMaterialOfIndexedSphere(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfSphere);
short COL_lGetAlignedBoxNbBoxes(struct COL_tdstCollideObject_* hObject, short hElement);
short COL_lGetIndexedSphereNbSpheres(struct COL_tdstCollideObject_* _hObject, short hElement);
void COL_vCreateElementAlignedBoxes(struct COL_tdstCollideObject_* hObject, short* p_hElement, short xNbAlignedBoxes);
void COL_vCreateElementSpheres(struct COL_tdstCollideObject_* hObject, short* p_hElement, short xNbSpheres);
void COL_vGetGameMaterialOfIndexedTriangles(struct COL_tdstCollideObject_* hObject, short hElement, struct GMT_tdstGameMaterial_** p_hMaterial);
void COL_vGetMinMaxPointOfIndexedAlignedBox(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfAlignedBox, short* p_xMinPoint, short* p_xMaxPoint);
void COL_vSetRadiusOfIndexedSphere(struct COL_tdstCollideObject_* hObject, short hElement, short xNumberOfSphere, float xRadius);

#endif
