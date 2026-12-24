#ifndef __GLI_INIT_GLI_H__
#define __GLI_INIT_GLI_H__

void GLI_vSignalCurrentMemoryChannel(unsigned char ucCurrentChannel);

void GLI_xInitGli(void);
void GLI_vCloseGli(void);
long GLI_xIsGliInit(void);

#endif
