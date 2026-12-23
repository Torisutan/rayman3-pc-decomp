#ifndef __SCT_SECTEXT_H__
#define __SCT_SECTEXT_H__

#include "SCT/Sector.h"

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

#endif
