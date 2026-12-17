#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"

struct tdst3DOSLinkTable_ {
    char cNotEmpty;
};

struct tdst3DOSLinkTable_ g_st3DOSLinkTable;

void fn_vSetHitPointsInit(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue)
{
    _p_stObject->h_StandardGame->ucSaveHitPoints = _ucValue;
}

void fn_vSetHitPoints(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue)
{
    _p_stObject->h_StandardGame->ucHitPoints = _ucValue;
}

void fn_vSetHitPointsToMaxValue(struct tdstEngineObject_* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPoints = _p_stObject->h_StandardGame->ucHitPointsMax;
}

unsigned char fn_ucSubHitPoints(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue)
{
    int value = _p_stObject->h_StandardGame->ucHitPoints - _ucValue;
    if (value > 0)
        _p_stObject->h_StandardGame->ucHitPoints = (signed char)_p_stObject->h_StandardGame->ucHitPoints - _ucValue;
    else
        _p_stObject->h_StandardGame->ucHitPoints = 0;
    return _p_stObject->h_StandardGame->ucHitPoints;
}

unsigned char fn_ucGetHitPointsMax(struct tdstEngineObject_* _p_stObject)
{
    return _p_stObject->h_StandardGame->ucHitPointsMax;
}

void fn_vSetHitPointsMax(struct tdstEngineObject_* _p_stObject, unsigned char _ucValue)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _ucValue;
}

void fn_vSetHitPointsMaxToMaxValue(struct tdstEngineObject_* _p_stObject)
{
    _p_stObject->h_StandardGame->ucHitPointsMax = _p_stObject->h_StandardGame->ucHitPointsMaxMax;
}
