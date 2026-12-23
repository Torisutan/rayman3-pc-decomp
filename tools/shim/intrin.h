/* Minimal <intrin.h> shim for the VC5-SP3 byte-match build. VC5 predates the
 * compiler-intrinsic header, so a handful of reimpl TUs (cpu_timer.c / timer_sub2.c /
 * SNA.c / SNA_reloc.c) fail to compile under cc.sh. This declares the intrinsics they
 * use as ordinary externs so the TU COMPILES — the few functions that actually use an
 * intrinsic won't byte-match under VC5 (it emits a call, not the inline op), but every
 * other function in those TUs becomes measurable. On the VC5 INCLUDE path only
 * (tools/vc5match/cc.sh); does NOT affect the shadow/standalone (modern-MSVC) builds. */
#ifndef _VC5MATCH_INTRIN_H
#define _VC5MATCH_INTRIN_H

unsigned __int64 __rdtsc(void);
void             __cpuid(int a_iCpuInfo[4], int iFunctionId);
void *           _AddressOfReturnAddress(void);

#endif /* _VC5MATCH_INTRIN_H */
