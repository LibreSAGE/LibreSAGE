/*
** Stand-in for the SafeDisc API header (Macrovision), which EA could not release.
** CDAPFN_* only mark functions for the copy-protection wrapper; without SafeDisc
** they have no effect.
*/
#ifndef DOCKERBUILD_CDAPFN_H
#define DOCKERBUILD_CDAPFN_H

#define CDAPFN_OVERHEAD_L5 0
#define CDAPFN_CONSTRAINT_NONE 0

/* Used at file scope followed by ';' - expand to a harmless declaration. */
#define CDAPFN_DECLARE_GLOBAL(name, overhead, constraint) extern int CdaPfnUnused_##name
#define CDAPFN_ENDMARK(name) ((void)0)

#endif
