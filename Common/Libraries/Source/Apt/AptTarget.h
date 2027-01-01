// (c) 2005 Electronic Arts Inc.

#ifndef _Apt_AptTarget_h
#define _Apt_AptTarget_h

#include "_Apt.h"

// What belongs to the running animations: the display list with its input and timers, and the files.
class AptTarget
{
public:
    APT_NEW_DELETE_OPERATORS

    AptTarget(const AptInitParmsT *aptInitParms);
    ~AptTarget();

    void Shutdown();

    APT_INLINE AptAnimationTarget *GetAnimationTarget()
    {
        return mpPool;
    }

    APT_INLINE AptLoader *GetLoader()
    {
        return mpLoader;
    }

    APT_INLINE AptLinker *GetLinker()
    {
        return mpLinker;
    }

private:
    // don't copy
    AptTarget(const AptTarget&);
    AptTarget& operator=(const AptTarget&);

    AptAnimationTarget  *mpPool;
    AptLoader           *mpLoader;
    AptLinker           *mpLinker;
};

#endif
