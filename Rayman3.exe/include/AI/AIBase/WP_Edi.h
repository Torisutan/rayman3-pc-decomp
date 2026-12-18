#ifndef __AI_AIBASE_WP_EDI_H__
#define __AI_AIBASE_WP_EDI_H__

#include "acp_base.h"

struct MTH3D_tdstVector_;
struct WP_tdstWayPoint_;

ACP_tdxBool WP_fnb_WayPoint_IsDynamic(struct WP_tdstWayPoint_* _hWayPoint);
void WP_fnv_WayPoint_ComputeLocation(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _p_stVertex);
void WP_fnv_WayPoint_GetVertex(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _pstVector);
void WP_fnv_WayPoint_SetRadius(struct WP_tdstWayPoint_* _hWayPoint, float _xNewRadius);
void WP_fnv_WayPoint_SetVertex(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _pstNewVector);
float WP_fnx_WayPoint_GetRadius(struct WP_tdstWayPoint_* _hWayPoint);

#endif
