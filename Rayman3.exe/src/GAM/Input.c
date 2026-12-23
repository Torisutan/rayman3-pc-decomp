#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "PLD.h"

#include "TMR.h"

void fn_vLastDesinitEngine(void)
{
    GAM_fn_vSetEngineInFixMode();

    FUN_0044f570();

    IPT_fn_vDesinitInput();

    FUN_004fa610();
    FUN_00552fb0();
    SND_fn_iDesInitSound();

    fn_vLastDesinitFamilyStructure();

    FUN_0044e900();

    FUN_00449710();
}

void fnIncDeltaTime(void)
{
	struct _stTimerCount stRealTimeCountTmp;
	unsigned long ulDeltaTime;

		TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle,&stRealTimeCountTmp);

		if ( stRealTimeCountTmp.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
		{
			ulDeltaTime = stRealTimeCountTmp.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
		}
		else
		{
			if ( stRealTimeCountTmp.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
				ulDeltaTime = stRealTimeCountTmp.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
			else
			{
				ulDeltaTime = stRealTimeCountTmp.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
			}
		}

		if ( g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart >= ulDeltaTime )
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart -= ulDeltaTime;
		else
		{
				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart -= ulDeltaTime;

				g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart--;
		}
}

void fn_vEngineReadInput(void)
{

    if (g_stEngineStructure.eInputMode == 0)
    {
        IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        fn_vAnalyse3DOSSpecialInputActions();
    }
}
