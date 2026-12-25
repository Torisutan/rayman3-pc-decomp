#ifndef __GAM_STRUCTUR_STDOBJST_H__
#define __GAM_STRUCTUR_STDOBJST_H__

typedef long tdObjectType;
enum tdeObjectinitInit_
{
	OI_WhenPlayerGoOutOfActionZone = 0,
	OI_Always,
	OI_WhenPlayerIsDead,
	OI_WhenMapJustLoaded,
	OI_WhenSavedGameJustLoaded,
	OI_NeverBackWhenTaken,
	OI_NumberOfObjectInit,
	OI_WhenGeneratorIsDesactivated
};
#define C_AlwaysObjectType  0x00010000
#define C_InvalidObjectType -1

#endif
