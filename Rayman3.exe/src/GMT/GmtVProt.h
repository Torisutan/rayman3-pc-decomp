#ifndef __GMT_GMTVPROT_H__
#define __GMT_GMTVPROT_H__

struct GMT_tdstGameMaterial_;

struct GMT_tdstGameMaterial_* GMT_fn_hCreateFor3DOS(void);
void GMT_fn_vCopyFor3DOS(struct GMT_tdstGameMaterial_* hDst, struct GMT_tdstGameMaterial_* hSrc);
void GMT_fn_vDestroyFor3DOS(struct GMT_tdstGameMaterial_* hGameMat);

#endif
