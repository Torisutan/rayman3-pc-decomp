#ifndef __AI_AIGAME_PROCMORF_H__
#define __AI_AIGAME_PROCMORF_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

extern unsigned char g_ucAIModuleId;

ACP_tdxIndex MOR_fn_xPrepareMorph(struct HIE_tdstSuperObject_* _hActorSuperObject, ACP_tdxIndex _xStartIndexInObjectTable, short* _axEndIndexInObjectTable, unsigned char _ucNbTarget, int _iNbMillisecond, float* _axStart, float* _axEnd, unsigned char _ucMorphType, short _xChannelIndex);
struct tdstNodeInterpret_* fn_p_stIsMorphing(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stMorphing(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMorphingMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stPrepareMorph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stPrepareMorphMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stStopMorph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);

#endif
