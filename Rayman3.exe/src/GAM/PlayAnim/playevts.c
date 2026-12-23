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

unsigned char GAM_fn_ucGetPeriodOfEvent(struct tdstEvent_ *_p_stEvent);

unsigned char GAM_fn_ucGetPeriodOfEvent(struct tdstEvent_ *_p_stEvent);
typedef struct tdst3dData_* MS_tdxHandleTo3dData;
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
unsigned char fn_uc3dDataGetEventActivationByIndex(struct tdst3dData_* h_3dData,unsigned long ulIndex)
{
	return(h_3dData->d_ucEventActivation[ulIndex]);
}

static __inline
unsigned short fn_uw3dDataGetCurrentFrame(struct tdst3dData_* h_3dData)
{
	return((unsigned short)h_3dData->xCurrentFrame);
}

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
