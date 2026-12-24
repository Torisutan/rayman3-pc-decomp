#ifndef __SCT_SECTEXT_H__
#define __SCT_SECTEXT_H__

#include "SCT/Sector.h"

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct SECT_tdstListOfDNMLights_;
struct SECT_tdstListOfSOCharacters_;
struct SECT_tdstSector_;

void SCT_fn_vSendSectorWhereIAmToViewport(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);
void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector);
void SCT_fn_vInitMaterialForGoThrough(void);
void SCT_fn_vInitMirrorFlagForAllSectors(struct HIE_tdstSuperObject_* _hStaticRoot);
void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, short _hDevice, short _hViewport, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);
void SCT_fn_vTestChangeSectorWithHistory(void* _pUnused, struct MTH3D_tdstVector_* _p_stAfterAbsolutePosition, struct HIE_tdstSuperObject_** _p_hSectorSOWhereIWas);
int SECT_fn_bIsInBorderBox(struct MTH3D_tdstVector_* _p_stPosition, struct SECT_tdstSector_* _hSector);
ACP_tdxBool SECT_fn_bIsThisSectorVirtual(struct HIE_tdstSuperObject_* _hSprObjSector);
struct SECT_tdstListOfDNMLights_* SECT_fn_hCreateElementLstDNMLights(void);
struct HIE_tdstSuperObject_* SECT_fn_hResearchInWhatSectorIAm(struct HIE_tdstSuperObject_* SECT_hFatherSector, struct MTH3D_tdstVector_* p_stAbsolutePosition);
struct MTH3D_tdstVector_* SECT_fn_p_stGetMaxPointInBorder(struct SECT_tdstSector_* _hSector);
struct MTH3D_tdstVector_* SECT_fn_p_stGetMinPointInBorder(struct SECT_tdstSector_* _hSector);
void SECT_fn_vGetMaxPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMaxPoint);
void SECT_fn_vIsolateCharListNode(struct SECT_tdstListOfSOCharacters_* hNode);
void SECT_fn_vSetCharacterPointerInCharacterList(struct SECT_tdstListOfSOCharacters_* hCharacterElement, struct HIE_tdstSuperObject_* hSectorSuperObject);
void SECT_fn_vSetHandleOfLightsInDNMLightsList(struct SECT_tdstListOfDNMLights_* hDNMLightsElement, GLI_tdxHandleToLight hDNMLights);
char fn_cGetSectorCameraType(struct HIE_tdstSuperObject_* _hSprObjSector);
float fn_xGetSectorZFar(struct HIE_tdstSuperObject_* _hSprObjSector);
void SECT_fn_vGetMinPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMinPoint);

#define SCT_M_ForEachSoundEventNodeInSoundEventList(_hSector,_hSoundEventList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInSoundEventList(_hSector), \
	(_hSoundEventList)=SCT_fn_hGetFirstSoundEventNodeInSoundEventList(_hSector);		\
	_i>0; 									\
	_i--,(_hSoundEventList)=SCT_fn_hGetNextSoundEventNodeInSoundEventList(_hSoundEventList)			\
)
#define SECT_M_ForEachActivityNodeInActivityInteractionList(_hSector,_hActList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInActivityInteractionList(_hSector), \
	(_hActList)=SECT_fn_hGetFirstActivityNodeInActivityList(_hSector);		\
	_i>0; 									\
	_i--,(_hActList)=SECT_fn_hGetNextActivityNodeInActivityList(_hActList)			\
)
#define SECT_M_ForEachCharListInSector(_hSector,_hCharList,_i) \
for														\
(														\
	_i=0,(_hCharList)=SECT_fn_hGetFirstCharListInSector(_hSector);		\
	_hCharList;									\
	_i++,_hCharList=SECT_fn_hGetNextCharListInSector(_hCharList)			\
)
#define SECT_M_ForEachCollisionNodeInCollisionInteractionList(_hSector,_hCollList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInCollisionList(_hSector), \
	(_hCollList)=SECT_fn_hGetFirstCollisionNodeInCollisionList(_hSector);		\
	_i>0; 									\
	_i--,(_hCollList)=SECT_fn_hGetNextCollisionNodeInCollisionList(_hCollList)			\
)
#define SECT_M_ForEachSoundNodeInSoundInteractionList(_hSector,_hSoundList,_i) \
for														\
(														\
	_i=SECT_fn_iGetNumberOfNodesInSoundInteractionList(_hSector), \
	(_hSoundList)=SECT_fn_hGetFirstSoundNodeInSoundList(_hSector);		\
	_i>0; 									\
	_i--,(_hSoundList)=SECT_fn_hGetNextSoundNodeInSoundList(_hSoundList)			\
)

static
__inline int SECT_fn_iGetNumberOfNodesInActivityInteractionList(struct HIE_tdstSuperObject_ *hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSectorsInActivityInteraction);
}

static
__inline int SECT_fn_iGetNumberOfNodesInCollisionList(struct HIE_tdstSuperObject_* hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSectorsInCollisionInteraction);
}

static
__inline int SECT_fn_iGetNumberOfNodesInSoundEventList(struct HIE_tdstSuperObject_* hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSoundEvent);
}

static
__inline int SECT_fn_iGetNumberOfNodesInSoundInteractionList(struct HIE_tdstSuperObject_ *hSector)
{
	return LST2_M_StaticGetNumberOfElements(&((struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hSector))->stListOfSectorsInSoundInteraction);
}

#endif
