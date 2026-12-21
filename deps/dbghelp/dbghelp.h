/*
** dbghelp.h comes from the Platform SDK, which VC6 does not ship. The debug library
** (debug_stack.cpp) only uses the StackWalk/Sym* types and loads dbghelp.dll at
** run time; VC6's imagehlp.h declares all of them.
*/
#ifndef DOCKERBUILD_DBGHELP_H
#define DOCKERBUILD_DBGHELP_H
#include <imagehlp.h>
#endif
