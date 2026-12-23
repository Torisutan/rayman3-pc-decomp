#ifndef __GAM_STRUCTUR_ENGMODE_H__
#define __GAM_STRUCTUR_ENGMODE_H__

#define C_NumberOfCounter 16
#define M_xGetUsefulDeltaTimeInSeconds(stTimer)\
	(MTH_M_xDiv(MTH_M_xLongToReal(stTimer.ulUsefulDeltaTime),\
				MTH_M_xLongToReal(1000)))

#endif
