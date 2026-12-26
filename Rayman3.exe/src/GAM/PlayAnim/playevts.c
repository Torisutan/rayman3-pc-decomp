#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "HMU.h"
#include "PLD.h"
#include "TMP.h"

void fn_vPlayEvent(struct tdstEvent_* p_stEvent, unsigned char ucMode, struct HIE_tdstSuperObject_* p_stSuperObject);
unsigned char GAM_fn_ucGetTypeOfEvent(struct tdstEvent_* _p_stEvent);
void *GAM_fn_p_xGetEventOfEvent(struct tdstEvent_ *_p_stEvent);
unsigned char GAM_fn_ucGetFirstCallOfEvent(struct tdstEvent_* _p_stEvent);
unsigned char GAM_fn_ucGetPeriodOfEvent(struct tdstEvent_ *_p_stEvent);
unsigned char FUN_0046e400(struct tdstEvent_ *_p_stEvent);
unsigned int GAM_fn_ulGetBinaryEventIdOfEvent(struct tdstEvent_* _p_stEvent);

static __inline
void fn_v3dDataFreeEventActivation(struct tdst3dData_* h_3dData)
{
	if (h_3dData->d_ucEventActivation)
	{
		TMP_M_Free(h_3dData->d_ucEventActivation);
		h_3dData->d_ucEventActivation = NULL;
	}
}

unsigned int GAM_fn_ulGetBinaryEventIdOfEvent(struct tdstEvent_* _p_stEvent);
void fn_vInitAllEvents(struct HIE_tdstSuperObject_ *p_stSuperObject, unsigned short uwFirstFrame)
{
    struct tdst3dData_ *h_3dData;
    struct tdstState_ *h_State;
    struct tdstAnim3d_ *p_stAnim;
    struct tdstEvent_ *p_stEvent;
    unsigned char i;
    unsigned char bBTLevel = 0;
    unsigned char ucMemoryType = 0;

    if (PLD_fn_bIsInFix(p_stSuperObject->ulTypeOfLinkedObject != 2 ? NULL : p_stSuperObject->hLinkedObject.p_stCharacter) && !GAM_fn_bIsEngineInFixMode())
    {
        ucMemoryType = HMU_fn_ucGetActualNormalMemoryBlockUsed();
        HMU_fn_vSetMemoriesInFixMode();
        bBTLevel = 1;
    }

    h_3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    h_State  = fn_h3dDataGetCurrentState(h_3dData);
    if (h_State == NULL) return;
    p_stAnim = fn_p_stGetAnimInState(h_State);

    p_stEvent = fn_p_GetEventsAddress(p_stAnim, uwFirstFrame, fn_h3dDataGetCurrentObjectsTable(h_3dData));

    if (p_stEvent != NULL)
    {

        fn_v3dDataAllocateEventActivation(h_3dData, p_stAnim->ucNumberOfEvents);

        if (uwFirstFrame)
        {

            for (i = 0; (i < p_stAnim->ucNumberOfEvents) && (p_stEvent[i].uwFrameNumber < uwFirstFrame); i++);

            fn_v3dDataSetNextEvent(h_3dData, i);
        }

        else
        {
            if (fn_scGetSpeedInState(h_State) > 0)
                fn_v3dDataSetNextEvent(h_3dData, 0);
            else
                fn_v3dDataSetNextEvent(h_3dData, (unsigned char)(p_stAnim->ucNumberOfEvents - 1));
        }

        for (i = 0; i < p_stAnim->ucNumberOfEvents; i++, p_stEvent++)
            fn_v3dDataSetEventActivationByIndex(h_3dData, i, GAM_fn_ucGetFirstCallOfEvent(p_stEvent));
    }
    if (bBTLevel)
    {
        if (ucMemoryType == HMU_fn_ucGetLevelNormalMemoryBlock())
            HMU_fn_vSetMemoriesInLevelMode();
        else if (fn_lGetTransitionBloc() != 1)
            HMU_fn_vSetMemoriesInTransition1Mode();
        else
            HMU_fn_vSetMemoriesInTransition2Mode();
    }
}

void fn_vDesInitAllEvents(struct HIE_tdstSuperObject_ *p_stSuperObject,struct tdstState_* hNextState,BOOL bStopEvents)
{
	struct tdst3dData_ *h_3dData;
	struct tdstState_ *h_State;
	struct tdstAnim3d_ * p_stAnim;
	struct tdstEvent_ * p_stEvent;
	int i,j;
	unsigned short uwFrameNumber;

	h_3dData = M_GetMSHandle( p_stSuperObject, 3dData );
	h_State  = fn_h3dDataGetCurrentState(h_3dData);
	if ( h_State == NULL )
		return;
	p_stAnim = fn_p_stGetAnimInState(h_State);
	if ((p_stAnim)&&(p_stAnim->ucNumberOfEvents!=0))
	{
		uwFrameNumber=h_3dData->xCurrentFrame;
		if ( uwFrameNumber >= p_stAnim -> uwNumberOfFrames )
			uwFrameNumber = ( unsigned short ) ( p_stAnim -> uwNumberOfFrames - 1 );

		p_stEvent=	fn_p_GetEventsAddress( p_stAnim,uwFrameNumber,fn_h3dDataGetCurrentObjectsTable(h_3dData) );

		if ( p_stEvent != NULL )
		{
			if ( bStopEvents )
			{
				struct tdstAnim3d_ * p_stNextAnim = NULL;
				struct tdstEvent_ * p_stNextEvent = NULL;
				struct tdstEvent_ * p_stNextEvent2;

				if (hNextState)
				{
					p_stNextAnim = fn_p_stGetAnimInState(hNextState);
					if ((p_stNextAnim)&&(p_stNextAnim->ucNumberOfEvents!=0))
					{
						p_stNextEvent = fn_p_GetEventsAddress(p_stNextAnim,0,fn_h3dDataGetCurrentObjectsTable(h_3dData));
						if(p_stNextEvent!=NULL)
						{
							p_stNextEvent2 = p_stNextEvent;

							p_stEvent = fn_p_GetEventsAddress(p_stAnim,uwFrameNumber,fn_h3dDataGetCurrentObjectsTable(h_3dData));

							for (i = 0; i < p_stAnim->ucNumberOfEvents;i++,p_stEvent++)
							{
								int bNeverPlayFound = FALSE;
								if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == C_ucNeverPlay )
								{

									p_stNextEvent=p_stNextEvent2;
									for (j = 0;j < p_stNextAnim->ucNumberOfEvents;j++,p_stNextEvent++)
									{

										if (GAM_fn_ucGetFirstCallOfEvent(p_stNextEvent) == C_ucNeverPlay)
										{

											if (GAM_fn_p_xGetEventOfEvent(p_stEvent) == GAM_fn_p_xGetEventOfEvent(p_stNextEvent))
											{
												bNeverPlayFound = TRUE;
												break;
											}
										}

										else
											break;
									}

									if (!bNeverPlayFound)
										fn_vPlayEvent(p_stEvent,C_ucStopEvent,p_stSuperObject);
								}

								else
									break;
							}
						}
						else
						{

							p_stEvent = fn_p_GetEventsAddress(p_stAnim,0,fn_h3dDataGetCurrentObjectsTable(h_3dData));

							for (i = 0; i < p_stAnim->ucNumberOfEvents;i++,p_stEvent++)
							{
								if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == C_ucNeverPlay )
									fn_vPlayEvent(p_stEvent,C_ucStopEvent,p_stSuperObject);
							}
						}
					}
					else
					{

						p_stEvent = fn_p_GetEventsAddress(p_stAnim,0,fn_h3dDataGetCurrentObjectsTable(h_3dData));

						for (i = 0; i < p_stAnim->ucNumberOfEvents;i++,p_stEvent++)
						{
							if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == C_ucNeverPlay )
								fn_vPlayEvent(p_stEvent,C_ucStopEvent,p_stSuperObject);
						}
					}
				}
			}
		}
	}
	fn_v3dDataSetNextEvent(h_3dData,0);

	fn_v3dDataFreeEventActivation(h_3dData);
}

unsigned char GAM_fn_ucGetPeriodOfEvent(struct tdstEvent_ *_p_stEvent);
void fn_vPlayEventsSinceLastOneNoLoop( struct HIE_tdstSuperObject_ *p_stSuperObject )
{
	struct tdst3dData_* h_3dData;
	struct tdstState_* h_State;
	struct tdstAnim3d_ * p_stAnim;
	struct tdstEvent_ * p_stEvent;

	h_3dData = M_GetMSHandle( p_stSuperObject, 3dData );
	h_State  = fn_h3dDataGetCurrentState(h_3dData);
	if ( h_State == NULL ) return;
	p_stAnim = fn_p_stGetAnimInState(h_State);

	p_stEvent=	fn_p_GetEventsAddress( p_stAnim, fn_uw3dDataGetCurrentFrame(h_3dData),fn_h3dDataGetCurrentObjectsTable(h_3dData) );

	if ( p_stEvent != NULL )
	{
		if ( fn_scGetSpeedInState(h_State) > 0 )
		{

			while ( fn_uc3dDataGetNextEvent(h_3dData) !=p_stAnim->ucNumberOfEvents && p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ].uwFrameNumber <= fn_uw3dDataGetCurrentFrame(h_3dData))
			{

				if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData)) == 0 )
				{

					fn_vPlayEvent( &p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ], C_ucNormal ,p_stSuperObject);

					fn_v3dDataSetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ])));
				}
				else
				{

					if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData)) != C_ucNeverPlay )
						fn_v3dDataAddEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),-1);
				}

				fn_v3dDataAddNextEvent(h_3dData,1);
			}
		}

		else
		{

			while ( fn_uc3dDataGetNextEvent(h_3dData) != 255 && p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ].uwFrameNumber >= fn_uw3dDataGetCurrentFrame(h_3dData))
			{

				if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData)) == 0 )
				{
					fn_vPlayEvent( &p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ], C_ucReverse ,p_stSuperObject);
					fn_v3dDataSetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[ fn_uc3dDataGetNextEvent(h_3dData) ])));
				}
				else
				{

					if ( fn_uc3dDataGetEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData) ) != C_ucNeverPlay )
						fn_v3dDataAddEventActivationByIndex(h_3dData,fn_uc3dDataGetNextEvent(h_3dData),-1);
				}
				fn_v3dDataAddNextEvent(h_3dData,-1);

			}
		}
	}
}

void fn_vPlayLastEventsBeforeRestart(struct HIE_tdstSuperObject_ *p_stSuperObject)
{
    struct tdst3dData_ * h_3dData;
    struct tdstState_ * h_State;
    struct tdstAnim3d_ *p_stAnim;
    struct tdstEvent_ *p_stEvent;
    char i;

    h_3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    h_State = fn_h3dDataGetCurrentState(h_3dData);
    if (h_State == NULL)
        return;
    p_stAnim = fn_p_stGetAnimInState(h_State);
    p_stEvent = fn_p_GetEventsAddress(p_stAnim, fn_uw3dDataGetCurrentFrame(h_3dData) - 1, fn_h3dDataGetCurrentObjectsTable(h_3dData));

    if (p_stEvent != NULL)
    {
        if (fn_scGetSpeedInState(h_State) > 0)
        {
            for (i = fn_uc3dDataGetNextEvent(h_3dData); i < p_stAnim->ucNumberOfEvents; i++)
            {
                if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) == 0)
                {
                    fn_vPlayEvent(&p_stEvent[i], 0, p_stSuperObject);
                    fn_v3dDataSetEventActivationByIndex(h_3dData, i, GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[i])));
                }
                else
                {
                    if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) != 0xFF)
                        fn_v3dDataAddEventActivationByIndex(h_3dData, i, -1);
                }
            }
            fn_v3dDataSetNextEvent(h_3dData, 0);
        }
        else
        {
            if (fn_uc3dDataGetNextEvent(h_3dData) != 255)
            {
                for (i = fn_uc3dDataGetNextEvent(h_3dData); i >= 0; i--)
                {
                    if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) == 0)
                    {
                        fn_vPlayEvent(&p_stEvent[i], 1, p_stSuperObject);
                        fn_v3dDataSetEventActivationByIndex(h_3dData, i, GAM_fn_ucGetPeriodOfEvent(&(p_stEvent[i])));
                    }
                    else
                    {
                        if (fn_uc3dDataGetEventActivationByIndex(h_3dData, i) != 0xFF)
                            fn_v3dDataAddEventActivationByIndex(h_3dData, i, -1);
                    }
                }
            }
            fn_v3dDataSetNextEvent(h_3dData, (unsigned char)(p_stAnim->ucNumberOfEvents - 1));
        }
    }
}

void fn_vPlayEvent(struct tdstEvent_* p_stEvent, unsigned char ucMode, struct HIE_tdstSuperObject_* p_stSuperObject)
{
	union _SND_tduRefEvt SoundEvt;

	switch( GAM_fn_ucGetTypeOfEvent(p_stEvent) )
	{
	case C_ucSOUND_EVENT :
		{
			int lChannel, lType, lSemaphore;

			if (p_stEvent->uwIsLocalized)
			{
				lChannel = (int)fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(p_stSuperObject,3dData)),p_stEvent->uwChannelNumber);
				if (!lChannel)
					lChannel = -1;
			}
			else
				lChannel = -1;
			SoundEvt.Id=GAM_fn_p_xGetEventOfEvent(p_stEvent);
			switch( FUN_0046e400(p_stEvent) )
			{
			case 1 :
				lType = g_lSoundObjectTypeAmbiance;
				break;
			case 2 :
				lType = g_lSoundObjectTypeVoice;
				break;
			case 3 :
				lType = g_lSoundObjectTypeMusic;
				break;
			case 4 :
				lType = g_lSoundObjectTypeMenu;
				break;
			default :
				lType = g_lSoundObjectTypeAnim;
				break;
			}
			lSemaphore = GAM_fn_ulGetBinaryEventIdOfEvent(p_stEvent);
			if (lSemaphore != -3)
				lType = g_lSoundObjectTypeVoice;
			if (!g_DEMO_AutoPlay)
				SND_fn_s32SendRequestSemaphoreSound(lSemaphore,(int)p_stSuperObject,lChannel,lType,SoundEvt,0,NULL);
		}
		break;
	case C_ucGENERATE_EVENT :
		{
			struct tdst3dData_* h3dData = M_GetMSHandle(p_stSuperObject,3dData);

			if (h3dData->h_CurrentCineActor && h3dData->h_CurrentCineActor->pCine)
				h3dData->h_CurrentCineActor->pCine->lGenerateEvent = GAM_fn_p_xGetEventOfEvent(p_stEvent);
		}
		break;
	case C_ucGENERIC_EVENT :
		{
			int lEvent;
			unsigned char ucTypeOfEvent;
			struct HIE_tdstSuperObject_ *hSupObjTakenObject;

			lEvent=GAM_fn_p_xGetEventOfEvent(p_stEvent);
			ucTypeOfEvent=(unsigned char)(lEvent&0xff);

			if ( (ucTypeOfEvent >= C_ucEvent_User0) && (ucTypeOfEvent <= C_ucEvent_User7) )
			{

				hSupObjTakenObject = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(p_stSuperObject,3dData)),p_stEvent->uwChannelNumber);
				if ( hSupObjTakenObject )
				{
					unsigned int ulCustomBits = fn_ulStandardGameGetCustomBitsSO(p_stSuperObject);

					if(!(ulCustomBits & GAM_C_CustBitNeedModuleMatrices))
					{
						fn_vStandardGameSetCustomBitsSO(p_stSuperObject,ulCustomBits|GAM_C_CustBitNeedModuleMatrices);
						PLA_fn_vRefreshGlobalMatrixUnderCharacter(p_stSuperObject);
						fn_vStandardGameSetCustomBitsSO(p_stSuperObject,ulCustomBits);
					}

					fn_v3dDataSetUserEventFlag
						(
						M_GetMSHandle(p_stSuperObject,3dData),
						(unsigned char) (ucTypeOfEvent - C_ucEvent_User0),
						TRUE,
						HIE_fn_hGetSuperObjectGlobalMatrix(hSupObjTakenObject)
						);
				}
			}
		}
		break;
	default :
		break;
	}
}

unsigned short fn_uwGetNbEngineFrameSinceLastMechEvent(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    return p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->uwNbEngineFrameSinceLastMechEvent;
}

unsigned char GAM_fn_ucGetTypeOfEvent(struct tdstEvent_* _p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucTypeOfEvent;
}

void *GAM_fn_p_xGetEventOfEvent(struct tdstEvent_ *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->p_xEvent;
}

unsigned char GAM_fn_ucGetFirstCallOfEvent(struct tdstEvent_* _p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucFirstCall;
}

unsigned char GAM_fn_ucGetPeriodOfEvent(struct tdstEvent_ *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucPeriod;
}

unsigned char FUN_0046e400(struct tdstEvent_ *_p_stEvent)
{
    return _p_stEvent->p_stfEventInTBL->ucPriority;
}

unsigned int GAM_fn_ulGetBinaryEventIdOfEvent(struct tdstEvent_* _p_stEvent)
{
	return _p_stEvent->p_stfEventInTBL->u32SemaphoreId;
}

void fn_vInitAllSubEvents(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse)
{
    struct tdstEvent_* p_stEvent;
    unsigned char i;
    unsigned char bBTLevel;
    unsigned char ucMemoryType;
    unsigned char lNbEvents;

    bBTLevel = 0;
    ucMemoryType = 0;
    if (fn_bIsInFix(_hCharacter->ulTypeOfLinkedObject != 2 ? NULL : _hCharacter->hLinkedObject.p_stCharacter) && !GAM_fn_bIsEngineInFixMode())
    {
        ucMemoryType = HMU_fn_ucGetActualNormalMemoryBlockUsed();
        HMU_fn_vSetMemoriesInFixMode();
        bBTLevel = 1;
    }
    p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
    if (p_stEvent)
    {
        lNbEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        hNewSubAnimInUse->d_ucEventActivation = (unsigned char*)HMU_fn_p_vMalloc(lNbEvents, 1);
        hNewSubAnimInUse->ucNextEvent = 0;
        for (i = 0; i < lNbEvents; i++, p_stEvent++)
            hNewSubAnimInUse->d_ucEventActivation[i] = GAM_fn_ucGetFirstCallOfEvent(p_stEvent);
    }
    else
    {
        hNewSubAnimInUse->d_ucEventActivation = NULL;
        hNewSubAnimInUse->ucNextEvent = 0;
    }
    if (bBTLevel)
    {
        if (ucMemoryType == HMU_fn_ucGetLevelNormalMemoryBlock())
            HMU_fn_vSetMemoriesInLevelMode();
        else if (fn_lGetTransitionBloc() != 1)
            HMU_fn_vSetMemoriesInTransition1Mode();
        else
            HMU_fn_vSetMemoriesInTransition2Mode();
    }
}

void fn_vDesInitAllSubEvents(struct HIE_tdstSuperObject_ *_hCharacter, struct tdstSubAnimInUse_ *hNewSubAnimInUse)
{
    struct tdstEvent_ *p_stEvent;
    unsigned char ucNumberOfEvents;
    unsigned char i;

    if (hNewSubAnimInUse->d_ucEventActivation)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
        for (i = 0; i < ucNumberOfEvents; i++, p_stEvent++)
        {
            if (GAM_fn_ucGetFirstCallOfEvent(p_stEvent) == 0xFF)
                fn_vPlayEvent(p_stEvent, 2, _hCharacter);
        }
        HMU_fn_vFree((void **)&hNewSubAnimInUse->d_ucEventActivation, 1);
        hNewSubAnimInUse->d_ucEventActivation = 0;
        hNewSubAnimInUse->ucNextEvent = 0;
    }
}

void fn_vPlaySubEventsSinceLastOneNoLoop(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse)
{
    struct tdstEvent_* p_stEvent;
    unsigned char ucNumberOfEvents;

    p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
    if (p_stEvent != NULL)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        while ((unsigned char)hNewSubAnimInUse->ucNextEvent != ucNumberOfEvents &&
               (float)(unsigned int)p_stEvent[hNewSubAnimInUse->ucNextEvent].uwFrameNumber <= hNewSubAnimInUse->xFrameNumber)
        {
            if (hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] == 0)
            {
                fn_vPlayEvent(&p_stEvent[hNewSubAnimInUse->ucNextEvent], 0, _hCharacter);
                hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] = GAM_fn_ucGetPeriodOfEvent(&p_stEvent[hNewSubAnimInUse->ucNextEvent]);
            }
            else if (hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] != 0xFF)
            {
                hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] = hNewSubAnimInUse->d_ucEventActivation[hNewSubAnimInUse->ucNextEvent] - 1;
            }
            hNewSubAnimInUse->ucNextEvent = (signed char)(hNewSubAnimInUse->ucNextEvent + 1);
        }
    }
}

void fn_vPlayLastSubEventsBeforeRestart(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse)
{
    struct tdstEvent_* p_stEvent;
    unsigned char ucNumberOfEvents;
    unsigned char i;

    p_stEvent = fn_p_GetEventsAddress(hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim, 0, 0);
    if (p_stEvent != NULL)
    {
        ucNumberOfEvents = hNewSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucNumberOfEvents;
        for (i = hNewSubAnimInUse->ucNextEvent; i < ucNumberOfEvents; i++)
        {
            if (hNewSubAnimInUse->d_ucEventActivation[i] == 0)
            {
                fn_vPlayEvent(&p_stEvent[i], 0, _hCharacter);
                hNewSubAnimInUse->d_ucEventActivation[i] = GAM_fn_ucGetPeriodOfEvent(&p_stEvent[i]);
            }
            else if (hNewSubAnimInUse->d_ucEventActivation[i] != 0xFF)
            {
                hNewSubAnimInUse->d_ucEventActivation[i] = hNewSubAnimInUse->d_ucEventActivation[i] - 1;
            }
        }
        hNewSubAnimInUse->ucNextEvent = 0;
    }
}
