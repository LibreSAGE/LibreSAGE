// (c) 2005 Electronic Arts Inc.

#include "_Apt.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"
#include "MainInline.h"

AptTarget *gpTarget = NULL;

AptTarget::AptTarget(const AptInitParmsT *aptInitParms)
{
    mpPool   = new AptAnimationTarget(aptInitParms);
    mpLoader = new AptLoader();
    mpLinker = new AptLinker();
}

AptTarget::~AptTarget()
{
    Shutdown();
}

void AptTarget::Shutdown()
{
    bool bPrevState = gAptActionInterpreter.bShutDown;
    gAptActionInterpreter.bShutDown = true;

    if(mpPool != NULL)
    {
        mpPool->PreDestroy();       // Do this before deleting the mpLoader and mpLinker, then delete the mpPool after
        mpPool->CleanRemList();
    }

    AptUpdateZombieVector(true) ;

    delete mpLoader;
    mpLoader = NULL;
    delete mpLinker;
    mpLinker = NULL;
    delete mpPool;
    mpPool = NULL;

    gAptActionInterpreter.bShutDown = bPrevState;
}
