#ifndef __IPO_SPECIF_IPO_H__
#define __IPO_SPECIF_IPO_H__

struct HIE_tdstSuperObject_;
struct IPO_tdstInstanciatedPhysicalObject_;

extern int INO_gs_a_bIsForceFeedBack[2];

int IPO_fn_hGetRadiosity(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject);
struct HIE_tdstSuperObject_* fn_hGetPortalCamera(struct IPO_tdstInstanciatedPhysicalObject_* hIPO);
void fn_vUpdateIsFfbTable(unsigned char _ucJoyNb);
extern int scePadInfoMode(int, int, int, int);

#endif
