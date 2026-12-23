#ifndef __AI_AIBASE_WPWAYPT_H__
#define __AI_AIBASE_WPWAYPT_H__

#include "MTH/MTH3d.h"
#include "acp_base.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

struct WP_tdstWayPoint_ {
    struct MTH3D_tdstVector_ m_stVertex;
    float m_xRadius;
    struct HIE_tdstSuperObject_* m_hSuperObject;
};

extern float g_DistanceWaypointMax;
extern float g_DistanceWaypointMin;

void WPG_fn_vSetAllocMode(void);
ACP_tdxBool WP_fnb_WayPoint_IsDynamic(struct WP_tdstWayPoint_* _hWayPoint);
void WP_fnv_WayPoint_ComputeLocation(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _p_stVertex);
void WP_fnv_WayPoint_GetVertex(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _pstVector);
void WP_fnv_WayPoint_SetRadius(struct WP_tdstWayPoint_* _hWayPoint, float _xNewRadius);
void WP_fnv_WayPoint_SetVertex(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _pstNewVector);
float WP_fnx_WayPoint_GetRadius(struct WP_tdstWayPoint_* _hWayPoint);
void fn_vSetDistanceWaypointMax(float xDistWP);
void fn_vSetDistanceWaypointMin(float xDistWP);
float fn_xGetDistanceWaypointMax(void);
float fn_xGetDistanceWaypointMin(void);

#endif
