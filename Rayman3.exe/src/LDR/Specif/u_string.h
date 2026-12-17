#ifndef __LDR_SPECIF_U_STRING_H__
#define __LDR_SPECIF_U_STRING_H__

#include <stddef.h>
#include <string.h>
#include <stdlib.h>

void* memmove(void*, const void*, size_t);
int rand(void);
char* strncat(char*, const char*, size_t);
char* strncpy(char*, const char*, size_t);
extern char* strcpy(char*, const char*);
int strcmp(const char* s1, const char* s2);

#endif
