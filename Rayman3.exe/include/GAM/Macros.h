#ifndef __GAM_MACROS_H__
#define __GAM_MACROS_H__

#define M_GetEngineObject(h) ((h)->ulTypeOfLinkedObject != 2 ? (struct tdstEngineObject_*)0 : (h)->hLinkedObject.p_stCharacter)

#endif
