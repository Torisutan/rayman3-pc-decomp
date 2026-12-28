#include "AI.h"
#include "MTH.h"
#include "COL.h"
#include "GAM.h"
#include "IPT.h"

float g_DistanceWaypointMin = 0.0f;
float g_DistanceWaypointMax = 0.0f;

float WP_fnx_WayPoint_GetRadius(struct WP_tdstWayPoint_* _hWayPoint)
{
    return _hWayPoint->m_xRadius;
}

void WPG_fn_vSetAllocMode(void)
{
    GAM_fn_vPushAllocMode(2);
}

void fn_vSetDistanceWaypointMin(float xDistWP)
{
    g_DistanceWaypointMin = xDistWP;
}

void fn_vSetDistanceWaypointMax(float xDistWP)
{
    g_DistanceWaypointMax = xDistWP;
}

float fn_xGetDistanceWaypointMin(void)
{
    return g_DistanceWaypointMin;
}

float fn_xGetDistanceWaypointMax(void)
{
    return g_DistanceWaypointMax;
}

void WP_fnv_WayPoint_GetVertex(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _pstVector)
{
    *_pstVector = _hWayPoint->m_stVertex;
}

void WP_fnv_WayPoint_SetVertex(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _pstNewVector)
{
    _hWayPoint->m_stVertex = *_pstNewVector;
}

void WP_fnv_WayPoint_SetRadius(struct WP_tdstWayPoint_* _hWayPoint, float _xNewRadius)
{
    _hWayPoint->m_xRadius = _xNewRadius;
}

ACP_tdxBool WP_fnb_WayPoint_IsDynamic(struct WP_tdstWayPoint_* _hWayPoint)
{
    return _hWayPoint->m_hSuperObject != NULL;
}

void WP_fnv_WayPoint_ComputeLocation(struct WP_tdstWayPoint_* _hWayPoint, struct MTH3D_tdstVector_* _p_stVertex)
{
    struct MTH3D_tdstVector_ stWPVertex;

    if (_hWayPoint->m_hSuperObject)
    {
        stWPVertex = _hWayPoint->m_stVertex;
        MAT_fn_vApplyOnVertex(_p_stVertex, _hWayPoint->m_hSuperObject->hGlobalMatrix, &stWPVertex);
    }
    else
        *_p_stVertex = _hWayPoint->m_stVertex;
}
