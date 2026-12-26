#ifndef __MEC_DNMREPOR_H__
#define __MEC_DNMREPOR_H__

#include "MEC/DNMMth.h"
#include "MEC/DNMObsta.h"

struct DNM_stMecReport {
    unsigned int m_ulCurrSurfaceState;
    struct DNM_stMecObstacle m_stObstacle;
    struct DNM_stMecObstacle m_stGround;
    struct DNM_stMecObstacle m_stWall;
    struct DNM_stMecObstacle m_stCharacter;
    struct DNM_stMecObstacle m_stWater;
    struct DNM_stMecObstacle m_stCeil;
};

struct DNM_stReport {
    unsigned int m_ulPrevSurfaceState;
    unsigned int m_ulCurrSurfaceState;
    struct DNM_stObstacle m_stObstacle;
    struct DNM_stObstacle m_stGround;
    struct DNM_stObstacle m_stWall;
    struct DNM_stObstacle m_stCharacter;
    struct DNM_stObstacle m_stWater;
    struct DNM_stObstacle m_stCeil;
    struct MTH_stMove m_stAbsolutePrevSpeed;
    struct MTH_stMove m_stAbsoluteCurrSpeed;
    struct MTH_stMove m_stAbsolutePrevPosition;
    struct MTH_stMove m_stAbsoluteCurrPosition;
    char m_cBitField;
};

extern struct DNM_stMecReport g_stReport;

struct DNM_stReport* DNM_p_stReportDefaultInit(struct DNM_stReport* _p_stReport);

#define DNM_C_ReportCollision					0x00000001
#define DNM_C_ReportWall						0x00000002
#define DNM_M_MecReportSetCeil(_p_stReport,_p_stObstacle) DNM_M_MecObstacleCopyClone(DNM_M_p_stReportGetCeil(_p_stReport),_p_stObstacle)
#define DNM_M_MecReportSetCharacter(_p_stReport,_p_stObstacle) DNM_M_MecObstacleCopyClone(DNM_M_p_stReportGetCharacter(_p_stReport),_p_stObstacle)
#define DNM_M_MecReportSetGround(_p_stReport,_p_stObstacle) DNM_M_MecObstacleCopyClone(&(_p_stReport)->m_stGround,_p_stObstacle)
#define DNM_M_MecReportSetObstacle(_p_stReport,_p_stObstacle) DNM_M_MecObstacleCopyClone(&(_p_stReport)->m_stObstacle,_p_stObstacle)
#define DNM_M_MecReportSetWall(_p_stReport,_p_stObstacle) DNM_M_MecObstacleCopyClone(DNM_M_p_stReportGetWall(_p_stReport),_p_stObstacle)
#define DNM_M_MecReportSetWater(_p_stReport,_p_stObstacle) DNM_M_MecObstacleCopyClone(DNM_M_p_stReportGetWater(_p_stReport),_p_stObstacle)
#define DNM_M_ReportSetAbsoluteCurrPosition(_p_stReport,_p_stMove) MTH_M_MoveCopyClone(DNM_M_p_stReportGetAbsoluteCurrPosition(_p_stReport),_p_stMove)
#define DNM_M_ReportSetAbsoluteCurrSpeed(_p_stReport,_p_stMove) MTH_M_MoveCopyClone(DNM_M_p_stReportGetAbsoluteCurrSpeed(_p_stReport),_p_stMove)
#define DNM_M_ReportStateTranslate(_p_stReport)		(DNM_M_ulReportSetPrevSurfaceState(_p_stReport,DNM_M_ulReportGetSurfaceState(_p_stReport)))
#define DNM_M_bReportCollision(_p_stReport)					( _p_stReport->m_cBitField & DNM_C_ReportCollision ? TRUE : FALSE )
#define DNM_M_bReportSetCollisionFlagToFalse(_p_stReport)	( _p_stReport->m_cBitField &= ~DNM_C_ReportCollision )
#define DNM_M_bReportSetCollisionFlagToTrue(_p_stReport)	( _p_stReport->m_cBitField |= DNM_C_ReportCollision )
#define DNM_M_bReportSetWallFlagToFalse(_p_stReport)		( _p_stReport->m_cBitField &= ~DNM_C_ReportWall )
#define DNM_M_bReportSetWallFlagToTrue(_p_stReport)			( _p_stReport->m_cBitField |= DNM_C_ReportWall )
#define DNM_M_p_stReportGetAbsoluteCurrPosition(_p_stReport) (&(_p_stReport)->m_stAbsoluteCurrPosition)
#define DNM_M_p_stReportGetAbsoluteCurrSpeed(_p_stReport) (&(_p_stReport)->m_stAbsoluteCurrSpeed)
#define DNM_M_p_stReportGetCeil(_p_stReport) (&(_p_stReport)->m_stCeil)
#define DNM_M_p_stReportGetCharacter(_p_stReport) (&(_p_stReport)->m_stCharacter)
#define DNM_M_p_stReportGetGround(_p_stReport) (&(_p_stReport)->m_stGround)
#define DNM_M_p_stReportGetLastMove(__p_stReport)				(MTH_M_p_stMoveGetLinear(&__p_stReport->m_stAbsolutePrevSpeed))
#define DNM_M_p_stReportGetLastTgtMove(__p_stReport)			(MTH_M_p_stMoveGetLinear(&__p_stReport->m_stAbsolutePrevPosition))
#define DNM_M_p_stReportGetObstacle(_p_stReport) (&(_p_stReport)->m_stObstacle)
#define DNM_M_p_stReportGetWall(_p_stReport) (&(_p_stReport)->m_stWall)
#define DNM_M_p_stReportGetWater(_p_stReport) (&(_p_stReport)->m_stWater)
#define DNM_M_ulReportAddSurfaceState(_p_stReport,_ulValue) (DNM_M_ulReportGetSurfaceState(_p_stReport) |= (_ulValue))
#define DNM_M_ulReportGetPrevSurfaceState(_p_stReport) ((_p_stReport)->m_ulPrevSurfaceState)
#define DNM_M_ulReportGetSurfaceState(_p_stReport) ((_p_stReport)->m_ulCurrSurfaceState)
#define DNM_M_ulReportSetPrevSurfaceState(_p_stReport,_ulValue) (DNM_M_ulReportGetPrevSurfaceState(_p_stReport) = _ulValue)
#define DNM_M_ulReportSetSurfaceState(_p_stReport,_ulValue) (DNM_M_ulReportGetSurfaceState(_p_stReport) = _ulValue)
#define DNM_M_vReportSetLastMove(__p_stReport, __p_stMove)		MTH_M_MoveSetLinear(&__p_stReport->m_stAbsolutePrevSpeed, __p_stMove)
#define DNM_M_vReportSetLastTgtMove(__p_stReport, __p_stMove)	MTH_M_MoveSetLinear(&__p_stReport->m_stAbsolutePrevPosition, __p_stMove)

#endif
