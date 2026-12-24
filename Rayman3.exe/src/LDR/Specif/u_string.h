#ifndef __LDR_SPECIF_U_STRING_H__
#define __LDR_SPECIF_U_STRING_H__

#include <stddef.h>
#include <string.h>
#include <stdlib.h>

void* memmove(void*, const void*, size_t);
int rand(void);
char* strcpy(char*, const char*);
char* strncat(char*, const char*, unsigned int);
char* strncpy(char*, const char*, size_t);
int strcmp(const char* s1, const char* s2);

#endif
