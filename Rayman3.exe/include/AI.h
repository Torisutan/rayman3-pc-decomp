#ifndef __AI_H__
#define __AI_H__

#include "AI/AIBase/AIMacros.h"
#include "AI/AIBase/AI_Erm.h"
#include "AI/AIBase/AI_Proto.h"
#include "AI/AIBase/AI_Struc.h"
#include "AI/AIBase/ActConst.h"
#include "AI/AIBase/Action.h"
#include "AI/AIBase/VarType.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIGame/EnumVar.h"
#include "AI/AIBase/Array.h"
#include "AI/AIBase/CFast.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIBase/EnumType.h"
#include "AI/AIGame/EnumFild.h"
#include "AI/AIBase/Getset.h"
#include "AI/AIBase/Intell.h"
#include "AI/AIBase/List.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
#include "AI/AIGame/EnumFunc.h"
#include "AI/AIGame/EnumKey.h"
#include "AI/AIGame/EnumOper.h"
#include "AI/AIGame/EnumProc.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WPWayPt.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "AI/AIGame/AICommonTools.h"
#include "AI/AIGame/AITools.h"
#include "AI/AIGame/ActMain.h"
#include "AI/AIGame/AiCondSound.h"
#include "AI/AIGame/AiFuncSound.h"
#include "AI/AIGame/AiProcSound.h"
#include "AI/AIGame/CAM_Act.h"
#include "AI/AIGame/CAM_Base.h"
#include "AI/AIGame/CAM_Cond.h"
#include "AI/AIGame/CAM_Fnct.h"
#include "AI/AIGame/CAM_Proc.h"
#include "AI/AIGame/CAM_Shooter.h"
#include "AI/AIGame/CAM_Tool.h"
#include "AI/AIGame/CAM_Vis.h"
#include "AI/AIGame/Cond.h"
#include "AI/AIGame/Cond1.h"
#include "AI/AIGame/ConvAct.h"
#include "AI/AIGame/ConvCond.h"
#include "AI/AIGame/ConvCst.h"
#include "AI/AIGame/ConvFild.h"
#include "AI/AIGame/ConvFunc.h"
#include "AI/AIGame/ConvKey.h"
#include "AI/AIGame/ConvOper.h"
#include "AI/AIGame/ConvProc.h"
#include "AI/AIGame/ConvVar.h"
#include "AI/AIGame/Fields.h"
#include "AI/AIGame/FuncRay2.h"
#include "AI/AIGame/Functio1.h"
#include "AI/AIGame/Function.h"
#include "AI/AIGame/Keyword.h"
#include "AI/AIGame/LNK_Proc.h"
#include "AI/AIGame/Operator.h"
#include "AI/AIGame/ProcOptim.h"
#include "AI/AIGame/ProcRay2.h"
#include "AI/AIGame/Procedu1.h"
#include "AI/AIGame/Procedur.h"
#include "AI/AIGame/procMorf.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

typedef struct { int x, y, z; } IV3;

#define R3_AI_H

extern char g_CreditsPath[256];
extern int g_CreditsVariables[5];
extern int g_MaxLinePerChapter;
extern int g_bReInitAllDynamicActors;
extern char** g_ppCreditsCurrentChapter;
extern int g_szDummy;
extern char g_szDummyDate[12];
extern char g_szDummyScore[6];
extern float xLinkPosThr;

void fn_vGetFieldTypeComport(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vGetFieldTypeVector(struct tdstGetSetParam_* p_stGetSetParam);
struct tdstNodeInterpret_* fn_p_stBezierBt3WP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stInterpolationBt3WP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
