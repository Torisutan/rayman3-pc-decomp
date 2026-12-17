#ifndef __AI_AIBASE_WPWAYPT_H__
#define __AI_AIBASE_WPWAYPT_H__

extern float g_DistanceWaypointMax;
extern float g_DistanceWaypointMin;

void WPG_fn_vSetAllocMode(void);
void fn_vSetDistanceWaypointMax(float xDistWP);
void fn_vSetDistanceWaypointMin(float xDistWP);
float fn_xGetDistanceWaypointMax(void);
float fn_xGetDistanceWaypointMin(void);

#endif
