#ifndef __MEC_MECCOL_H__
#define __MEC_MECCOL_H__

#include "acp_base.h"
#include "MEC/MECTools.h"

struct DNM_stDynamics;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct DNM_stMecReport {
    unsigned int m_ulCurrSurfaceState;
    struct DNM_stMecObstacle m_stObstacle;
    struct DNM_stMecObstacle m_stGround;
    struct DNM_stMecObstacle m_stWall;
    struct DNM_stMecObstacle m_stCharacter;
    struct DNM_stMecObstacle m_stWater;
    struct DNM_stMecObstacle m_stCeil;
};

#define MTH_DOT3_TO(_result, _ax, _ay, _az, _bx, _by, _bz) \
    _result = _ax * _bx + _ay * _by + _az * _bz;

extern float xEps;
extern struct DNM_stMecReport g_stReport;
extern unsigned char MEC_bSoftActorCollision;

ACP_tdxBool MEC_fn_vComputeAdjustVector(struct MTH3D_tdstVector_* p_stAdjustVector, struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle, int lObstacleMin);
void MEC_fn_vCrashAnalysis(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle);
void MEC_fn_vEdgeAnalysis(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stMecObstacle* p_stGround);
void MEC_fn_vFillCollisionReport(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vReportCollideActor(struct HIE_tdstSuperObject_* hCollideSupObj, struct DNM_stMecObstacle* p_stCollideObstacle);
void MEC_fn_vReportCollision(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, int lNbObstacle, struct DNM_stMecObstacle* a_stObstacle, int lObstacle);

#endif
