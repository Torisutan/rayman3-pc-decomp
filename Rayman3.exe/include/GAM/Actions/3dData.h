#ifndef __GAM_ACTIONS_3DDATA_H__
#define __GAM_ACTIONS_3DDATA_H__

#include "AI/AIGame/ConvFild.h"
#include "GAM/Macros.h"
#include "HMU/Scr/HMU_Public.h"
#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"
#include "SCT/Sector.h"
#include "TMP/Tmp_Ext.h"

struct CINE_tdstCine_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdst3dData_;
struct tdstEngineObject_;

extern float g_fGlobalAccelerationFactorForAnims;

unsigned char CINE_fn_bIsCinePlaying(struct CINE_tdstCine_* hCine);
ACP_tdxBool fn_b3dDataCanComputeBrain(struct HIE_tdstSuperObject_* _hCharacter);
int fn_b3dDataGetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, struct MAT_tdstTransformation_* _p_stPosition);
int fn_bSubAnimRunning(struct HIE_tdstSuperObject_* _hCharacter);
int fn_bTestCustomBitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned int ulBitNumber);
int fn_bTestSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);
int fn_bTestSubAnimNearEnd(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);
struct tdst3dData_* fn_h_3dDataRealAlloc(void);
unsigned int fn_ul3dDataSizeOf(void);
void fn_v3dDataAlloc(struct tdstEngineObject_ *p_stObject);
void fn_v3dDataCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_v3dDataDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_v3dDataFactorFrameRate(struct tdst3dData_* _h3dData, unsigned int _ulFactor100);
void fn_v3dDataFree(struct tdstEngineObject_* p_stObject);
void fn_v3dDataInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_v3dDataInitValueSAI(struct tdst3dData_* h_3dData);
void fn_v3dDataSetBrainComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetFrameRate(struct tdst3dData_* h_3dData, unsigned char ucFrameRate);
void fn_v3dDataSetGlobalAccelerationFactor(float fFactor);
void fn_v3dDataSetLightComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, int _bSet, struct MAT_tdstTransformation_* _p_stPosition);
void fn_v3dDataUpdateBrainCounter(struct HIE_tdstSuperObject_* _hCharacter);
void fn_vAddSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned char bStop, unsigned int ulLoop, unsigned char bMerge, float xFrame);
void fn_vAllocArrayOfElts3d(struct tdst3dData_* h_3dData, unsigned short _wNumberOfElts3d);
void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData);
void fn_vRemoveAllSubAnimations(struct HIE_tdstSuperObject_* _hCharacter);
void fn_vRemoveSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);
void fn_vSetCustombitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned int ulBitNumber, int bValue);
void fn_vStopSubAnimationAtEnd(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);

typedef struct tdst3dData_ *MS_tdxHandleTo3dData;
#define LME_INVALID	65535
#define M_3dData_SAIFlags	(SAI_tdeFlags)(SAI_eInitWhenPlayerDead|SAI_eInitWhenReinitTheMap|SAI_eInitWhenMapLoaded )

static __inline
struct tdstAChannel_* fn_h3dDataGetChannelSOList(struct tdst3dData_* h_3dData)
{
	return (h_3dData->hArrayOfChannels);
}

static __inline
struct tdstObjectsTablesList_* fn_h3dDataGetCurrentObjectsTable(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_CurrentObjectsTable);
}

static __inline
struct tdstState_* fn_h3dDataGetCurrentState(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_CurrentState);
}

static __inline
struct tdstFamilyList_* fn_h3dDataGetFamily(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_Family);
}

static __inline
struct tdstAChannel_* fn_h3dDataGetFirstActiveChannel(struct tdst3dData_* h_3dData)
{
	return h_3dData->hFirstActiveChannel;
}

INLINE
struct tdstState_* fn_h3dDataGetInitialState(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_InitialState);
}

static __inline
struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* fn_h3dDataGetMorphChannelList(struct tdst3dData_* h_3dData)
{
	return(h_3dData->hMorphChannelList);
}

INLINE
struct MAT_tdstTransformation_* fn_p_st3dDataGetAbsoluteMatrix(struct tdst3dData_* _h_3dData)
{
	return((_h_3dData->p_stGLIObjectAbsoluteMatrix));
}

static __inline
struct tdstFrame3d_ *fn_p_st3dDataGetCurrentFrame(struct tdst3dData_* h_3dData)
{
	return(&h_3dData->stFrame3d);
}

static __inline
struct MAT_tdstTransformation_ *fn_p_st3dDataGetMatrixInit(struct tdst3dData_* h_3dData)
{
	return(struct MAT_tdstTransformation_ *)SAI_fn_p_vGetTableValuePointerOf((void*)&h_3dData->stGLIObjectMatrix,M_3dData_SAIFlags);
}

static __inline
struct MTH3D_tdstVector_	*fn_p_st3dDataGetSHWDeformationVectorFromSO(struct HIE_tdstSuperObject_* _hSO)
{
	return &(M_GetMSHandle(_hSO,3dData)->stSHWDeformationVector);
}

static __inline
MTH_tdxReal	*fn_p_x3dDataGetSHWHeightFromSO(struct HIE_tdstSuperObject_* _hSO)
{
	return &(M_GetMSHandle(_hSO,3dData)->xSHWHeight);
}

static __inline
unsigned char fn_uc3dDataGetBrainComputationFrequency(struct tdst3dData_* h_3dData)
{
	return(unsigned char)(h_3dData ? h_3dData->ucBrainComputationFrequency : 1);
}

static __inline
unsigned char fn_uc3dDataGetEventActivationByIndex(struct tdst3dData_* h_3dData,unsigned long ulIndex)
{
	return(h_3dData->d_ucEventActivation[ulIndex]);
}

static __inline
unsigned char fn_uc3dDataGetLightComputationFrequency(struct tdst3dData_* h_3dData)
{
	return(unsigned char)(h_3dData ? h_3dData->ucLightComputationFrequency : 1);
}

static __inline
unsigned char fn_uc3dDataGetNextEvent(struct tdst3dData_* h_3dData)
{
	return(h_3dData->ucNextEvent);
}

static __inline
unsigned short fn_uw3dDataGetCurrentFrame(struct tdst3dData_* h_3dData)
{
	return((unsigned short)h_3dData->xCurrentFrame);
}

static __inline
void fn_v3dDataAddEventActivationByIndex(struct tdst3dData_* h_3dData,unsigned long ulIndex,char _cValue)
{
	h_3dData->d_ucEventActivation[ulIndex] = (unsigned char)((long)(h_3dData->d_ucEventActivation[ulIndex])+(long)_cValue);
}

static __inline
void fn_v3dDataAddNextEvent(struct tdst3dData_* h_3dData,char _cNextEvent)
{
	h_3dData->ucNextEvent = (unsigned char)((long)(h_3dData->ucNextEvent)+(long)_cNextEvent);
}

static __inline
void fn_v3dDataAllocateEventActivation(struct tdst3dData_* h_3dData,unsigned long ulNumber)
{
	h_3dData->d_ucEventActivation = ( unsigned char * )TMP_M_p_Malloc(sizeof( unsigned char ) * ulNumber );
}

static __inline
void fn_v3dDataSetChannelSOList(MS_tdxHandleTo3dData h_3dData, struct tdstAChannel_* hArray)
{
	h_3dData->hArrayOfChannels = hArray;
}

static __inline
void fn_v3dDataSetEventActivationByIndex(struct tdst3dData_* h_3dData,unsigned long ulIndex,unsigned char ucValue)
{
	h_3dData->d_ucEventActivation[ulIndex] = ucValue;
}

static __inline
void fn_v3dDataSetFirstActiveChannel(MS_tdxHandleTo3dData h_3dData, struct tdstAChannel_* hFirstActiveChannel)
{
	h_3dData->hFirstActiveChannel = hFirstActiveChannel;
}

static __inline void fn_v3dDataSetFirstStateOfAction(struct tdst3dData_ *h_3dData, struct tdstState_ *h_FirstStateOfAction)
{
	h_3dData->h_FirstStateOfAction = h_FirstStateOfAction;
}

static __inline void fn_v3dDataSetFlagModifState(struct tdst3dData_ *h_3dData, unsigned char ucFlagModifState)
{
	h_3dData->ucFlagModifState = ucFlagModifState;
}

static __inline void fn_v3dDataSetForcedFrame(struct tdst3dData_ *h_3dData, float xForcedFrame)
{
	h_3dData->xForcedFrame = xForcedFrame;
}

static __inline void fn_v3dDataSetLastFrame(struct tdst3dData_ *h_3dData, float xValue)
{
	h_3dData->xLastFrame = xValue;
}

static __inline
void fn_v3dDataSetMatrix(struct tdst3dData_* h_3dData, struct MAT_tdstTransformation_* _hMatrix)
{
	h_3dData->stGLIObjectMatrix = *_hMatrix;
}

static __inline void fn_v3dDataSetNbEngineFrameSinceLastMechEvent(struct tdst3dData_ *h_3dData, unsigned short uwValue)
{
	h_3dData->uwNbEngineFrameSinceLastMechEvent = uwValue;
}

static __inline
void fn_v3dDataSetNextEvent(struct tdst3dData_* h_3dData,unsigned char ucNextEvent)
{
	h_3dData->ucNextEvent = ucNextEvent;
}

static __inline
void fn_v3dDataSetShadowScaleX(struct tdst3dData_* _h3dData, float _xScaleX)
{
	_h3dData->xShadowScaleX=_xScaleX;
}

static __inline
void fn_v3dDataSetShadowScaleY(struct tdst3dData_* _h3dData, float _xScaleY)
{
	_h3dData->xShadowScaleY=_xScaleY;
}

static __inline
void fn_v3dDataSetSizeOfArrayOfElts3d(struct tdst3dData_* h_3dData,unsigned short _wSize)
{
	h_3dData->wSizeOfArrayOfElts3d = _wSize;
}

static __inline
void fn_v3dDataSetStartTime(MS_tdxHandleTo3dData h_3dData,unsigned long ulValue)
{
	h_3dData->ulStartTime=ulValue;
}

static __inline void fn_v3dDataSetStateInLastFrame(struct tdst3dData_ *h_3dData, struct tdstState_ *h_StateInLastFrame)
{
	h_3dData->h_StateInLastFrame = h_StateInLastFrame;
}

static __inline void fn_v3dDataSetTimeDelay(struct tdst3dData_ *h_3dData, unsigned long ulValue)
{
	h_3dData->ulTimeDelay = ulValue;
}

static __inline
void fn_v3dDataSetTimePreviousFrame(MS_tdxHandleTo3dData h_3dData,unsigned long ulValue)
{
	h_3dData->ulTimePreviousFrame=ulValue;
}

static __inline void fn_v3dDataSetWantedState(struct tdst3dData_ *h_3dData, struct tdstState_ *h_WantedState)
{
	h_3dData->h_WantedState = h_WantedState;
}

static __inline
float fn_x3dDataGetCurrentFrame(struct tdst3dData_* h_3dData)
{
	return(h_3dData->xCurrentFrame);
}

static __inline
float fn_x3dDataGetLastFrame(struct tdst3dData_* h_3dData)
{
	return(h_3dData->xLastFrame);
}

static __inline
float fn_x3dDataGetShadowScaleX(struct tdst3dData_* _h3dData)
{
	return _h3dData->xShadowScaleX;
}

static __inline
float fn_x3dDataGetShadowScaleY(struct tdst3dData_* _h3dData)
{
	return _h3dData->xShadowScaleY;
}

#endif
