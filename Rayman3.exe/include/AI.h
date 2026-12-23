#ifndef __AI_H__
#define __AI_H__

#include "AI/AIBase/AI_Proto.h"
#include "AI/AIBase/AI_Struc.h"
#include "AI/AIBase/ActConst.h"
#include "AI/AIBase/VarType.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIBase/ActTable.h"
#include "AI/AIBase/Action.h"
#include "AI/AIGame/EnumVar.h"
#include "AI/AIBase/Array.h"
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
#include "AI/AIBase/WP_Edi.h"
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
#include "AI/AIGame/ConvAct.h"
#include "AI/AIGame/ConvCond.h"
#include "AI/AIGame/ConvFild.h"
#include "AI/AIGame/ConvFunc.h"
#include "AI/AIGame/ConvKey.h"
#include "AI/AIGame/ConvOper.h"
#include "AI/AIGame/ConvProc.h"
#include "AI/AIGame/ConvVar.h"
#include "AI/AIGame/Fields.h"
#include "AI/AIGame/Function.h"
#include "AI/AIGame/Keyword.h"
#include "AI/AIGame/LNK_Proc.h"
#include "AI/AIGame/Operator.h"
#include "AI/AIGame/Procedur.h"
#include "AI/AIGame/procMorf.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

enum {
    DNM_ObsType_Nothing = 0,
    DNM_ObsType_Scenery = 1,
    DNM_ObsType_Mobile = 2,
    DNM_ObsType_DoubleEdge = 4,
    DNM_ObsType_MobileWall = 9,
    DNM_Dummy_For_Align = 2147483647,
} ;

typedef struct { int x, y, z; } IV3;

struct _Bigint {
    struct _Bigint* _next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
};

struct __sbuf {
    int _base;
    int _size;
};

struct __sFILE {
    int _p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct __sbuf _bf;
    int _lbfsize;
    int _cookie;
    int (*_read)(void*, char*, int);
    int (*_write)(void*, char*, int);
    long (*_seek)(void*, long, int);
    int (*_close)(void*);
    struct __sbuf _ub;
    int _up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct __sbuf _lb;
    int _blksize;
    int _offset;
    struct _reent* _data;
};

struct _atexit {
    struct _atexit* _next;
    int _ind;
    int _fns[32];
};

struct _glue {
    struct _glue* _next;
    int _niobs;
    struct __sFILE* _iobs;
};

struct _reent {
    int _errno;
    struct __sFILE* _stdin;
    struct __sFILE* _stdout;
    struct __sFILE* _stderr;
    int _inc;
    char _emergency[25];
    int _current_category;
    int _current_locale;
    int __sdidinit;
    void (*__cleanup)(struct _reent*);
    struct _Bigint* _result;
    int _result_k;
    struct _Bigint* _p5s;
    struct _Bigint** _freelist;
    int _cvtlen;
    int _cvtbuf;
    union {
         int _reent;
         int _unused;
    } _new;
    struct _atexit* _atexit;
    struct _atexit _atexit0;
    void (**_sig_func)(int);
    struct _glue __sglue;
    struct __sFILE __sf[3];
};

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

#define R3_AI_H

extern int COLANTIBUG_hHandleOfCharacter;
extern float TEXT_gaf_FloatParameters[10];
extern int TEXT_gai_IntParameters[10];
extern char TEXT_gc_ViewportFixed;
extern char g_CreditsPath[256];
extern int g_CreditsVariables;
extern float g_DistanceActMax;
extern float g_DistanceActMin;
extern unsigned int g_MaxLinePerChapter;
extern int g_bReInitAllDynamicActors;
extern int g_hCharacterMaskedForResearch;
extern int g_iNewImpulseTribe;
extern int g_ppCreditsCurrentChapter;
extern int g_szDummy;
extern char g_szDummyDate[12];
extern char g_szDummyScore[6];
extern unsigned int g_ulTypeMode;
extern float xLinkPosThr;
extern float MEC_g_xBaseCoeff;
extern float MEC_g_xWalkCoeff;

void fn_vGetFieldTypeComport(void);
void fn_vGetFieldTypeVector(void);
struct tdstNodeInterpret_* fn_p_stBezierBt3WP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stInterpolationBt3WP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
