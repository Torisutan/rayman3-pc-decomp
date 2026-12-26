#ifndef __GAM_ACTIONS_MSWAY_H__
#define __GAM_ACTIONS_MSWAY_H__

struct WP_tdstGraph_;
struct WP_tdstWayPoint_;
struct tdstEngineObject_;

struct tdstMSWay_ {
    struct WP_tdstGraph_* m_hPath;
    int m_lIndex;
    char m_bIsCircular;
};

struct WP_tdstWayPoint_* MSWay_fn_hGetWayPointOfPath(struct tdstMSWay_* hWay, int iIndex);
int MSWay_fn_lChangeCapsForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex, unsigned int ulNewCaps, int lValue);
int MSWay_fn_lChangeWeightForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex, int lWeight);
int MSWay_fn_lGetCurrentIndexInPath(struct tdstMSWay_* hWay);
int MSWay_fn_lGetFirstIndexInPath(struct tdstMSWay_* hWay);
int MSWay_fn_lGetLastIndexInPath(struct tdstMSWay_* hWay);
int MSWay_fn_lGetNumberWayPointInPath(struct tdstMSWay_* hWay);
int MSWay_fn_lGetWeightForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex);
int MSWay_fn_lIncrementCurrentIndexInPath(struct tdstMSWay_* hWay, int iStep);
int MSWay_fn_lLookForWPInMSWay(struct tdstMSWay_* _hWay, struct WP_tdstWayPoint_* _hWayPoint);
int MSWay_fn_lSetCurrentIndexInPath(struct tdstMSWay_* hWay, int _lIndex);
unsigned int MSWay_fn_ulGetCapsForNextWayPointOfPath(struct tdstMSWay_* hWay, int iIndex);
void MSWay_fn_vDesinitPath(struct tdstMSWay_* hWay);
void MSWay_fn_vSetPath(struct tdstMSWay_* hWay, struct WP_tdstGraph_* hPath, char _bIsCircular);
void fn_vMSWayAlloc(struct tdstEngineObject_* p_stObject);
void fn_vMSWayCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vMSWayDesinit(struct tdstEngineObject_* p_stObject);
void fn_vMSWayFree(struct tdstEngineObject_* p_stObject);
void fn_vMSWayInit(struct tdstEngineObject_* p_stObject);
unsigned int fn_ulMSWaySizeOf(void);

void MSWay_fn_vInitPath(struct tdstMSWay_* hWay);
typedef struct tdstMSWay_ *MS_tdxHandleToMSWay;
#define MSWAY_M_hGetMSWayFromEngineObject(_EngineObject)\
 ((_EngineObject)->h_MSWay)
#define MSWAY_M_hInvalidMsWayHandle ((struct tdstMSWay_*)NULL)

#endif
