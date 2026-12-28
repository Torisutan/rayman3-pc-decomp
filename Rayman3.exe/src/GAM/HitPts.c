#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"

struct tdst3DOSLinkTable_ {
    char cNotEmpty;
};

struct tdst3DOSLinkTable_ g_st3DOSLinkTable;

char g_cIsLevelOk;
char g_cChooseLevel;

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

void fn_vAddHitPoints(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
 if (fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame)+_ucValue<=fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame))
  fn_vStandardGameSetHitPoints(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPoints(_p_stObject->h_StandardGame)+_ucValue));
 else
  fn_vStandardGameSetHitPoints(_p_stObject->h_StandardGame,fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame));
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

void fn_vAddHitPointsMax(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
 if (fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)+_ucValue<=fn_ucStandardGameGetHitPointsMaxMax(_p_stObject->h_StandardGame))
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)+_ucValue));
 else
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,fn_ucStandardGameGetHitPointsMaxMax(_p_stObject->h_StandardGame));
}

unsigned char fn_ucSubHitPointsMax(struct tdstEngineObject_ *_p_stObject,unsigned char _ucValue)
{
 if ((long)fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)-(long)_ucValue>0)
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,(unsigned char)(fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame)-_ucValue));
 else
 {
  fn_vStandardGameSetHitPointsMax(_p_stObject->h_StandardGame,0);
 }
 fn_vAddHitPoints(_p_stObject,0);
 return(fn_ucStandardGameGetHitPointsMax(_p_stObject->h_StandardGame));
}
