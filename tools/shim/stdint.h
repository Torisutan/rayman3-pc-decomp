/* Minimal C99 <stdint.h> shim for the VC5-SP3 byte-match build (VC5 predates C99 and ships no
 * stdint.h). Maps the fixed-width types the project headers use onto VC5 native types. On the
 * VC5 INCLUDE path AHEAD of the toolchain headers (tools/vc5match/cc.sh). Does not affect the
 * shadow/standalone (modern-MSVC) builds. */
#ifndef _VC5MATCH_STDINT_H
#define _VC5MATCH_STDINT_H

typedef signed char        int8_t;
typedef unsigned char      uint8_t;
typedef short              int16_t;
typedef unsigned short     uint16_t;
typedef int                int32_t;
typedef unsigned int       uint32_t;
typedef __int64            int64_t;
typedef unsigned __int64   uint64_t;

typedef int                intptr_t;
typedef unsigned int       uintptr_t;

#endif /* _VC5MATCH_STDINT_H */
