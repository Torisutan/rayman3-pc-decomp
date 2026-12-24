#ifndef __AI_AIGAME_LNK_PROC_H__
#define __AI_AIGAME_LNK_PROC_H__

#include "MTH/MTH3d.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

enum LinkDisplayMode_ {
    DM_Launch = 0,
    DM_CheckCollision = 1,
    DM_Unlaunch = 2,
    DM_Destroying = 3,
};

enum LinkNetEventType_ {
    LNE_CreateCP = 100,
    LNE_SetCPNormal = 101,
    LNE_SetCPSpeed = 102,
    LNE_DeleteCP = 103,
    LNE_MoveCP = 104,
    LNE_SetEnergy = 105,
    LNE_Kill = 106,
    LNE_CPsStatus = 107,
};

enum LinkState_ {
    LS_Launch = 0,
    LS_CheckCollision = 1,
    LS_Unlaunch = 2,
    LS_Destroying = 3,
    LS_Sleep = 4,
};

typedef struct {
    unsigned int xX;
    unsigned int xY;
    unsigned int xZ;
} tdstRawVector;

extern struct MTH3D_tdstVector_ g_stCollideParameterPoint;
extern struct MTH3D_tdstVector_ g_stCollideParameterVector;
extern unsigned int g_ulCollideTimeCounter;
extern unsigned int g_ulMode;
extern struct HIE_tdstSuperObject_* g_hSuperObjectHit;
extern volatile int agoType;
extern float agoXParam;
extern int bSendData;
extern int bSendStatus;
extern unsigned short ui_BCPindexRead;
extern unsigned short ui_BCPindexWrite;
extern struct MTH3D_tdstVector_ vNullVector;

void fn_vComputeCollideResult(struct HIE_tdstSuperObject_* hSender);
void FUN_004e7090(struct LinkActorType_* p_link, enum LinkState_ eState, int bSend);
struct tdstNodeInterpret_* LNK_fn_SetFlagStraight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_SetLaunchSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_SetSendDataRate(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_SetSendStatusPeriod(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_SetUnlaunch(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_p_DoBehaviour(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* LNK_fn_p_FollowLinkDirection(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* LNK_fn_p_GetCutPoint(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* LNK_fn_p_GetNoCutPoints(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* LNK_fn_p_Init(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* LNK_fn_p_InitAll(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_p_Kill(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* LNK_fn_p_SetAgo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_p_SetGaugeSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* LNK_fn_p_SetLag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
float floorf(float);
int fn_CheckDeletedCutPoint(struct LinkActorType_* p_link, int k);
void fn_CheckNewCutPoint(struct LinkActorType_* p_link, unsigned short k);
void fn_CollisionRayCastLnKProc(struct LinkActorType_* p_link, struct MTH3D_tdstVector_* p_vPoint, struct MTH3D_tdstVector_* p_vDirection, unsigned long ulMode);
int fn_CrunchLink(struct LinkActorType_* p_link);
void fn_DeleteCutPoint(struct LinkActorType_* p_link, unsigned char uiStart, unsigned char uiEnd);
int fn_DeleteLoops(struct LinkActorType_* p_link);
void fn_DisplayLink(struct LinkActorType_* p_link, enum LinkDisplayMode_ displayMode);
void fn_InsertCutPoint(struct LinkActorType_* p_link, struct MTH3D_tdstVector_* p_vPosition, struct MTH3D_tdstVector_* p_vNormal, struct MTH3D_tdstVector_* p_vSpeed, int uc_index);
unsigned char fn_Launch(struct LinkActorType_* p_link);
void fn_Mechanics(struct LinkActorType_* p_link);
void fn_MoveCutPoint(struct LinkActorType_* p_link, unsigned short k);
void fn_NetReceiveEvents(struct LinkActorType_* p_link);
void fn_NetSendEvent(struct LinkActorType_* p_link, enum LinkNetEventType_ LNEvent, unsigned char iV, struct MTH3D_tdstVector_* vV, float fV);
void fn_StateConstructor(struct LinkActorType_* p_link);
void fn_StateDestructor(struct LinkActorType_* p_link);
struct HIE_tdstSuperObject_* fn_p_Fisher2Fish(struct HIE_tdstSuperObject_* p_Fisher);
struct IntersectionPoint_* fn_stSegmentDistance(struct LinkActorType_* p_link, unsigned short k, unsigned short i);

#endif
