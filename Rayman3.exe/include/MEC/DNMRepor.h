#ifndef __MEC_DNMREPOR_H__
#define __MEC_DNMREPOR_H__

struct MTH3D_tdstVector_;

void MTH_fn_vVectorPlaneProjection(struct MTH3D_tdstVector_* _p_stResult, struct MTH3D_tdstVector_* _p_stSource, struct MTH3D_tdstVector_* _p_stPlaneNorm, struct MTH3D_tdstVector_* _p_stProjDirection);

#define DNM_M_ReportStateTranslate(_p_stReport)		(DNM_M_ulReportSetPrevSurfaceState(_p_stReport,DNM_M_ulReportGetSurfaceState(_p_stReport)))
#define DNM_M_p_stReportGetCharacter(_p_stReport) (&(_p_stReport)->m_stCharacter)
#define DNM_M_p_stReportGetGround(_p_stReport) (&(_p_stReport)->m_stGround)
#define DNM_M_ulReportAddSurfaceState(_p_stReport,_ulValue) (DNM_M_ulReportGetSurfaceState(_p_stReport) |= (_ulValue))
#define DNM_M_ulReportGetPrevSurfaceState(_p_stReport) ((_p_stReport)->m_ulPrevSurfaceState)
#define DNM_M_ulReportGetSurfaceState(_p_stReport) ((_p_stReport)->m_ulCurrSurfaceState)
#define DNM_M_ulReportSetPrevSurfaceState(_p_stReport,_ulValue) (DNM_M_ulReportGetPrevSurfaceState(_p_stReport) = _ulValue)

#endif
